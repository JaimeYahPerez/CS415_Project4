// Optional experiment driver, separate from p3 and loot_demo.
// Build instructions are in README_SIGNATURE_DATA.md.
#include "input.hpp"
#include "greedy_sort.hpp"
#include "greedy_heap.hpp"
#include "loot_route.hpp"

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

static void writeComparison(const string& label, const KnapsackResult& selection,
                            const KnapsackInput& input,
                            const vector<LootPosition>& positions) {
    long long weight = 0;
    for (int id : selection.selectedItems) {
        if (id < 1 || static_cast<size_t>(id) > input.items.size())
            throw runtime_error("Invalid selected index");
        weight += input.items.at(id - 1).weight;
    }
    if (weight > input.capacity)
        throw runtime_error("Selected subset exceeds capacity");

    auto baseline = routeInListedOrder(positions, selection.selectedItems);
    auto nearest = nearestNeighborRoute(positions, selection.selectedItems);
    const double pct = baseline.totalDistance > 0
        ? 100.0 * (baseline.totalDistance - nearest.totalDistance) / baseline.totalDistance
        : 0.0;
    cout << label << ',' << selection.bestValue << ',' << weight << ','
         << selection.selectedItems.size() << ',' << selection.basicOps << ','
         << fixed << setprecision(2) << baseline.totalDistance << ','
         << nearest.totalDistance << ',' << pct << ','
         << baseline.distanceChecks << ',' << nearest.distanceChecks << ','
         << joined(selection.selectedItems) << ',' << joined(nearest.visitOrder) << '\n';
}

int main(int argc, char** argv) {
    if (argc != 2 && argc != 3) {
        cerr << "Usage: ./signature_compare <prefix> [coordinate-file]\n";
        return 1;
    }
    try {
        string arg = argv[1];
        size_t used = 0;
        int prefix = stoi(arg, &used);
        if (used != arg.size() || prefix < 0)
            throw invalid_argument("Invalid prefix");
        ostringstream defaultFile;
        defaultFile << "signature_data/p" << setfill('0') << setw(2)
                    << prefix << "_xy.txt";
        string coords = argc == 3 ? argv[2] : defaultFile.str();
        KnapsackInput input = readInput(prefix);
        auto positions = readLootPositions(coords, input);
        cout << "algorithm,value,selected_weight,selected_count,selection_basic_ops,"
                "index_route_distance,nn_route_distance,nn_reduction_percent,"
                "index_distance_checks,nn_distance_checks,selected_indices,nn_visit_order\n";
        writeComparison("traditionalDP", traditionalDP(input),input,positions);
        writeComparison("memoryDP", memoryDP(input),input,positions);
        writeComparison("hashDP_k1009", hashDP(input,1009),input,positions);
        writeComparison("greedySort", greedySort(input),input,positions);
        writeComparison("greedyHeap", greedyHeap(input),input,positions);
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
