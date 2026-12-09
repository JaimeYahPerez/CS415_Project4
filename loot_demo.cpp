#include "input.hpp"
#include "greedy_sort.hpp"
#include "greedy_heap.hpp"
#include "loot_route.hpp"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

using namespace std;

static void printRoute(const string& title, const RouteResult& route) {
    cout << title << ": Start";
    for (int id : route.visitOrder) cout << " -> " << id;
    cout << "\n  Distance: " << fixed << setprecision(2)
         << route.totalDistance << "\n  Distance checks: "
         << route.distanceChecks << "\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2 || argc > 3) {
        cerr << "Usage: ./loot_demo <prefix> [coordinate-file]\n";
        return 1;
    }
    try {
        string arg = argv[1];
        size_t end = 0;
        int prefix = stoi(arg, &end);
        if (end != arg.size() || prefix < 0) {
            throw invalid_argument("Invalid prefix");
        }

        ostringstream defaultFile;
        defaultFile << "signature_data/p" << setfill('0')
                    << setw(2) << prefix << "_xy.txt";
        string file = argc == 3 ? argv[2] : defaultFile.str();

        KnapsackInput input = readInput(prefix);
        vector<LootPosition> locations = readLootPositions(file, input);
        KnapsackResult sortResult = greedySort(input);
        KnapsackResult heapResult = greedyHeap(input);
        if (sortResult.bestValue != heapResult.bestValue ||
            sortResult.selectedItems != heapResult.selectedItems) {
            throw runtime_error("Tasks 2a and 2b disagree on selected loot");
        }

        cout << "Selected loot value: " << sortResult.bestValue << "\n";
        cout << "Selected item indices (ascending): ";
        for (int id : sortResult.selectedItems) cout << id << " ";
        cout << "\n\n";

        // A comparison between ORIGINAL ITEM INDEX order and nearest-neighbor.
        // Task 2 implementations return sorted indices, not priority/travel order.
        RouteResult baseline = routeInListedOrder(
            locations, sortResult.selectedItems);
        RouteResult improved = nearestNeighborRoute(
            locations, sortResult.selectedItems);
        printRoute("Index-order route", baseline);
        printRoute("Nearest-neighbor route", improved);
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
