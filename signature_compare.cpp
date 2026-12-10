// Signature comparison driver for the museum-theft distance experiment.
#include "input.hpp"
#include "greedy_sort.hpp"
#include "greedy_heap.hpp"
#include "loot_route.hpp"
#include "knapsack.hpp"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

static string joined(const vector<int>& values) {
    ostringstream out;
    for (size_t i = 0; i < values.size(); ++i) {
        if (i) out << '|';
        out << values[i];
    }
    return out.str();
}

static double itemDistance(const LootPosition& position) {
    return hypot(position.x, position.y);
}

enum class Penalty { Linear, Logarithmic, Squared };

static const char* penaltyName(Penalty penalty) {
    switch (penalty) {
        case Penalty::Linear:      return "d";
        case Penalty::Logarithmic: return "log(d)";
        case Penalty::Squared:     return "d^2";
    }
    return "unknown";
}

static double distancePenalty(Penalty penalty, double distance) {
    // A zero-distance item is valid (for example, an exhibit at the entrance),
    // but division by zero is not.  The tiny floor preserves its priority.
    const double safeDistance = max(distance, 1.0e-9);
    switch (penalty) {
        case Penalty::Linear:      return safeDistance;
        case Penalty::Logarithmic: return max(log(safeDistance), 1.0e-9);
        case Penalty::Squared:     return safeDistance * safeDistance;
    }
    return 1.0;
}

struct SignatureResult {
    string algorithm;
    string penalty;
    vector<int> selectedItems;
    double signatureValue = 0.0;
    long long originalValue = 0;
    long long selectedWeight = 0;
    long long rankingChecks = 0;
    RouteResult indexRoute;
    RouteResult nearestRoute;
};

static SignatureResult signatureGreedy(
    const KnapsackInput& input,
    const vector<LootPosition>& positions,
    Penalty penalty) {

    struct Candidate {
        int itemIndex;
        int weight;
        long long value;
        double adjustedValue;
        double score;
    };

    vector<Candidate> candidates;
    candidates.reserve(input.items.size());
    for (const Item& item : input.items) {
        const LootPosition& position = positions.at(static_cast<size_t>(item.index - 1));
        const double distance = itemDistance(position);
        const double adjusted = static_cast<double>(item.value) /
                                distancePenalty(penalty, distance);
        candidates.push_back({item.index, item.weight, item.value, adjusted,
                              adjusted / item.weight});
    }

    // Same value/weight priority idea as Task 2, but without rounding the
    // distance-adjusted value into the project's integer Item representation.
    stable_sort(candidates.begin(), candidates.end(),
        [](const Candidate& a, const Candidate& b) {
            if (a.score != b.score) return a.score > b.score;
            return a.itemIndex < b.itemIndex;
        });

    SignatureResult result;
    result.algorithm = "signatureGreedy";
    result.penalty = penaltyName(penalty);
    int remaining = input.capacity;
    for (const Candidate& candidate : candidates) {
        ++result.rankingChecks;
        // Continue after an item that is too heavy; this makes the signature
        // experiment useful for comparing feasible subsets.
        if (candidate.weight > remaining || candidate.adjustedValue <= 0.0)
            continue;
        remaining -= candidate.weight;
        result.selectedWeight += candidate.weight;
        result.originalValue += candidate.value;
        result.signatureValue += candidate.adjustedValue;
        result.selectedItems.push_back(candidate.itemIndex);
    }

    sort(result.selectedItems.begin(), result.selectedItems.end());
    result.indexRoute = routeInListedOrder(positions, result.selectedItems);
    result.nearestRoute = nearestNeighborRoute(positions, result.selectedItems);
    return result;
}

static void writeHeader(ostream& out) {
    out << "experiment,algorithm,distance_penalty,original_value,signature_value,"
           "selected_weight,selected_count,ranking_checks,index_route_distance,"
           "nn_route_distance,nn_reduction_percent,selected_indices,nn_visit_order\n";
}

static void writeRow(ostream& out, const string& experiment,
                     const string& algorithm, const string& penalty,
                     long long originalValue, double signatureValue,
                     long long selectedWeight, const vector<int>& selectedItems,
                     long long rankingChecks, const RouteResult& indexRoute,
                     const RouteResult& nearestRoute) {
    const double pct = indexRoute.totalDistance > 0.0
        ? 100.0 * (indexRoute.totalDistance - nearestRoute.totalDistance) /
          indexRoute.totalDistance
        : 0.0;
    out << experiment << ',' << algorithm << ',' << penalty << ','
        << originalValue << ',' << fixed << setprecision(4) << signatureValue
        << ',' << selectedWeight << ',' << selectedItems.size() << ','
        << rankingChecks << ',' << setprecision(2) << indexRoute.totalDistance
        << ',' << nearestRoute.totalDistance << ',' << pct << ','
        << joined(selectedItems) << ',' << joined(nearestRoute.visitOrder) << '\n';
}

static void writeBaselineRow(ostream& out, const string& algorithm,
                             const KnapsackResult& selection,
                             const KnapsackInput& input,
                             const vector<LootPosition>& positions) {
    long long weight = 0;
    for (int id : selection.selectedItems) {
        if (id < 1 || static_cast<size_t>(id) > input.items.size())
            throw runtime_error("Invalid selected index");
        weight += input.items.at(static_cast<size_t>(id - 1)).weight;
    }
    if (weight > input.capacity)
        throw runtime_error("Selected subset exceeds capacity");
    const auto indexRoute = routeInListedOrder(positions, selection.selectedItems);
    const auto nearestRoute = nearestNeighborRoute(positions, selection.selectedItems);
    writeRow(out, "baseline", algorithm, "none", selection.bestValue,
             static_cast<double>(selection.bestValue), weight,
             selection.selectedItems, selection.basicOps, indexRoute,
             nearestRoute);
}

static void printSummary(const SignatureResult& result) {
    cout << "distance_signature [" << result.penalty << "]"
         << ": original value=" << result.originalValue
         << ", signature value=" << fixed << setprecision(2)
         << result.signatureValue << ", subset={" << joined(result.selectedItems)
         << "}, nearest route=" << result.nearestRoute.totalDistance << '\n';
}

int main(int argc, char** argv) {
    if (argc < 2 || argc > 4) {
        cerr << "Usage: ./signature_compare <prefix> [coordinate-file] "
                "[csv-output-file]\n";
        return 1;
    }
    try {
        const string arg = argv[1];
        size_t used = 0;
        const int prefix = stoi(arg, &used);
        if (used != arg.size() || prefix < 0)
            throw invalid_argument("Invalid prefix");

        ostringstream defaultFile;
        defaultFile << "signature_data/p" << setfill('0') << setw(2)
                    << prefix << "_xy.txt";
        const string coords = argc >= 3 ? argv[2] : defaultFile.str();
        const KnapsackInput input = readInput(prefix);
        const auto positions = readLootPositions(coords, input);

        ofstream file;
        ostream* output = &cout;
        if (argc == 4) {
            file.open(argv[3]);
            if (!file)
                throw runtime_error("Cannot open CSV output file: " + string(argv[3]));
            output = &file;
        }

        writeHeader(*output);
        writeBaselineRow(*output, "traditionalDP", traditionalDP(input), input, positions);
        writeBaselineRow(*output, "memoryDP", memoryDP(input), input, positions);
        writeBaselineRow(*output, "hashDP_k1009", hashDP(input, 1009), input, positions);
        writeBaselineRow(*output, "greedySort", greedySort(input), input, positions);
        writeBaselineRow(*output, "greedyHeap", greedyHeap(input), input, positions);

        vector<SignatureResult> results;
        for (Penalty penalty : {Penalty::Linear, Penalty::Logarithmic,
                                Penalty::Squared}) {
            results.push_back(signatureGreedy(input, positions, penalty));
            const SignatureResult& result = results.back();
            writeRow(*output, "distance_signature", result.algorithm,
                     result.penalty, result.originalValue, result.signatureValue,
                     result.selectedWeight, result.selectedItems,
                     result.rankingChecks, result.indexRoute,
                     result.nearestRoute);
        }

        if (argc == 4)
            cout << "Wrote signature comparison CSV to " << argv[3] << '\n';
        cout << "\nMuseum entrance distance-signature summary for p"
             << setfill('0') << setw(2) << prefix << ":\n";
        for (const SignatureResult& result : results) printSummary(result);
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
