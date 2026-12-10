// Compare the SAME five knapsack algorithms on original and distance-penalized
// item values. D_i is always measured from the fixed origin (0,0).
#include "distance_penalty.hpp"
#include "input.hpp"
#include "knapsack.hpp"
#include "greedy_sort.hpp"
#include "greedy_heap.hpp"

#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using namespace std;

static string joinIndices(const vector<int>& indices) {
    ostringstream output;
    for (size_t i = 0; i < indices.size(); ++i) {
        if (i) output << '|';
        output << indices[i];
    }
    return output.str();
}

static vector<pair<string, KnapsackResult>> runAlgorithms(
    const KnapsackInput& input,
    int buckets
) {
    vector<pair<string, KnapsackResult>> results;
    results.emplace_back("traditionalDP", traditionalDP(input));
    results.emplace_back("memoryDP", memoryDP(input));
    results.emplace_back("hashDP", hashDP(input, buckets));
    results.emplace_back("greedySort", greedySort(input));
    results.emplace_back("greedyHeap", greedyHeap(input));
    return results;
}

static void validateAgreements(
    const vector<pair<string, KnapsackResult>>& results
) {
    if (results.size() != 5) throw runtime_error("Expected five algorithms");
    for (size_t i = 1; i <= 2; ++i) {
        if (results[i].second.bestValue != results[0].second.bestValue)
            throw runtime_error("Dynamic programming algorithms disagree");
    }
    if (results[3].second.bestValue != results[4].second.bestValue ||
        results[3].second.selectedItems != results[4].second.selectedItems)
        throw runtime_error("Greedy algorithms disagree");
}

static void printHeader(ostream& out) {
    out << "case,lambda,mode,algorithm,capacity,raw_value,"
           "adjusted_objective_exact,adjusted_objective_integer,selected_weight,"
           "selected_count,sum_origin_distances,basic_ops,space_taken,selected_indices\n";
}

static void printRow(
    ostream& out,
    int prefix,
    double lambda,
    const string& mode,
    const string& algorithm,
    const KnapsackResult& result,
    const KnapsackInput& original,
    const DistanceAdjustedInput& adjusted
) {
    long long rawValue = 0;
    long long integerAdjustedValue = 0;
    long long weight = 0;
    double distanceSum = 0.0;
    vector<bool> seen(original.items.size(), false);

    for (int id : result.selectedItems) {
        if (id < 1 || static_cast<size_t>(id) > original.items.size())
            throw runtime_error("Invalid selected item index");
        const size_t ix = static_cast<size_t>(id - 1);
        if (seen[ix] || original.items[ix].index != id)
            throw runtime_error("Repeated item or incorrect index ordering");
        seen[ix] = true;
        rawValue += original.items[ix].value;
        integerAdjustedValue += adjusted.knapsack.items[ix].value;
        weight += original.items[ix].weight;
        distanceSum += adjusted.originDistances[ix];
    }
    if (weight > original.capacity)
        throw runtime_error("Selection exceeds knapsack capacity");
    if (mode == "original" && result.bestValue != rawValue)
        throw runtime_error("Original objective does not match the selected subset");
    if (mode == "penalized" && result.bestValue != integerAdjustedValue)
        throw runtime_error("Penalized objective does not match the selected subset");

    // Exact evaluation uses the requested mathematical model, independently
    // of the integer rounding needed by the pre-existing algorithms.
    const double objectiveExact = static_cast<double>(rawValue) - lambda * distanceSum;
    out << 'p' << setfill('0') << setw(2) << prefix << setfill(' ')
        << ',' << fixed << setprecision(5) << lambda
        << ',' << mode << ',' << algorithm << ',' << original.capacity
        << ',' << rawValue << ',' << setprecision(6) << objectiveExact
        << ',' << integerAdjustedValue << ',' << weight
        << ',' << result.selectedItems.size()
        << ',' << setprecision(3) << distanceSum
        << ',' << result.basicOps << ',' << result.spaceTaken
        << ',' << joinIndices(result.selectedItems) << '\n';
}

int main(int argc, char* argv[]) {
    if (argc < 3 || argc > 5) {
        cerr << "Usage: ./signature_compare <prefix> <lambda> "
                "[coordinate-file] [csv-output-file]\n";
        return 1;
    }
    try {
        size_t consumed = 0;
        const string caseArg(argv[1]);
        const int prefix = stoi(caseArg, &consumed);
        if (consumed != caseArg.size() || prefix < 0)
            throw invalid_argument("Invalid prefix");

        const string lambdaArg(argv[2]);
        const double lambda = stod(lambdaArg, &consumed);
        if (consumed != lambdaArg.size() || !isfinite(lambda) || lambda < 0.0)
            throw invalid_argument("Invalid lambda");

        ostringstream defaultCoords;
        defaultCoords << "signature_data/p" << setfill('0')
                      << setw(2) << prefix << "_xy.txt";
        const string coords = argc >= 4 ? argv[3] : defaultCoords.str();

        const KnapsackInput original = readInput(prefix);
        const vector<LootPosition> positions = readLootPositions(coords, original);
        const DistanceAdjustedInput adjusted = applyDistancePenalty(original, positions, lambda);
        const int buckets = 1009; // Explicit and consistent for both runs.

        // Hold both result sets in memory; never modify the original items.
        const auto baselineResults = runAlgorithms(original, buckets);
        const auto penalizedResults = runAlgorithms(adjusted.knapsack, buckets);
        validateAgreements(baselineResults);
        validateAgreements(penalizedResults);
        if (lambda == 0.0) {
            for (size_t i = 0; i < baselineResults.size(); ++i) {
                if (baselineResults[i].second.bestValue != penalizedResults[i].second.bestValue ||
                    baselineResults[i].second.selectedItems != penalizedResults[i].second.selectedItems)
                    throw runtime_error("lambda=0 failed to reproduce baseline");
            }
        }

        ofstream file;
        ostream* output = &cout;
        if (argc == 5) {
            file.open(argv[4]);
            if (!file) throw runtime_error("Cannot open CSV output file");
            output = &file;
        }

        printHeader(*output);
        for (size_t i = 0; i < baselineResults.size(); ++i) {
            printRow(*output, prefix, lambda, "original",
                     baselineResults[i].first, baselineResults[i].second,
                     original, adjusted);
        }
        for (size_t i = 0; i < penalizedResults.size(); ++i) {
            printRow(*output, prefix, lambda, "penalized",
                     penalizedResults[i].first, penalizedResults[i].second,
                     original, adjusted);
        }
        if (argc == 5) cerr << "Wrote comparison CSV to " << argv[4] << '\n';
    } catch (const exception& error) {
        cerr << "Error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
