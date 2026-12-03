
#include <iostream>
#include <string>
#include "input.hpp"
#include "greedy_sort.hpp"
#include "greedy_heap.hpp"


using namespace std;

int main(int argc, char* argv[]) {

    if (argc != 2) {
        cerr << "Usage: ./p3 <prefix>" << endl;
        return 1;
    }

    try {
        // Convert command-line argument to integer
        size_t parsed = 0;
        string argument = argv[1];
        int prefix = stoi(argument, &parsed);

        if (parsed != argument.size()) {
            throw invalid_argument("Invalid prefix.");
        }

        // Load problem data
        KnapsackInput input = readInput(prefix);

        KnapsackResult sortResult = greedySort(input);
        KnapsackResult heapResult = greedyHeap(input);

        // Task 2a output
        cout << "\n(2a) Greedy Approach Optimal value: "
            << sortResult.bestValue << endl;

        cout << "(2a) Greedy Approach Optimal subset: {";

        for (size_t i = 0; i < sortResult.selectedItems.size(); i++) {
            if (i > 0) cout << ", ";
            cout << sortResult.selectedItems[i];
        }

        cout << "}" << endl;

        cout << "(2a) Greedy Approach Total Basic Ops: "
            << sortResult.basicOps << endl;

        // Task 2b output
        cout << "\n(2b) Heap-based Greedy Approach Optimal value: "
            << heapResult.bestValue << endl;

        cout << "(2b) Heap-based Greedy Approach Optimal subset: {";

        for (size_t i = 0; i < heapResult.selectedItems.size(); i++) {
            if (i > 0) cout << ", ";
            cout << heapResult.selectedItems[i];
        }

        cout << "}" << endl;

        cout << "(2b) Heap-based Greedy Approach Total Basic Ops: "
            << heapResult.basicOps << endl;


        cout << "Knapsack capacity = "
            << input.capacity << endl;

        cout << "Total number of items = "
            << input.items.size() << endl;

        cout << "\nItems:\n";

        for (const Item& item : input.items) {
            cout << "Item " << item.index
                << ": Weight = " << item.weight
                << ", Value = " << item.value
                << endl;
        }

    }
    catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}