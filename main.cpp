
#include <iostream>
#include <string>
#include "input.hpp"
#include "greedy_sort.hpp"
#include "greedy_heap.hpp"


using namespace std;


void displayResult(const string task, const string& algorithmName, const KnapsackResult& result) {

    cout << task << " " << algorithmName << " Optimal value: " << result.bestValue << endl;
    cout << task << " " << algorithmName << " Optimal subset: {";

    for (size_t i = 0; i < result.selectedItems.size(); i++) {

        cout << result.selectedItems[i];

        if (i + 1 < result.selectedItems.size()) {
            cout << ", ";
        }
    }

    cout << "}" << endl;

    cout << task << " " << algorithmName << " Total Basic Ops: " << result.basicOps << endl;

    /*This I'm adding in for our report, let's make sure to comment it
    out before we turn it in!*/
        cout << "Space Taken: " << result.spaceTaken << endl;


}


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

        /*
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
*/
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

        /*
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
        }*/

        cout << endl;

        //int hashValue = 8000009;
        /*
        KnapsackResult traditional = traditionalDP(input);*/
        KnapsackResult memory = memoryDP(input);
        //KnapsackResult hash = hashDP(input, hashValue);
        //KnapsackResult biHash = binaryHashDP(input, hashValue);
        /*

        displayResult("(1a)", "Traditional Dynamic Programming", traditional);
        cout << endl;*/
        displayResult("(1b)", "Memory-function Dyanmic Programming", memory);
        cout << endl;
        //displayResult("(1c)", "Space-efficient Dynamic Programming", hash);
        //cout << endl;
        //displayResult("Report Only:", "Space-efficient Binary Dynamic Programming", biHash);




        

        /*
        KnapsackResult traditional = traditionalDP(input);
        KnapsackResult memory = memoryDP(input);

        displayResult("Task 1a: Traditional DP", traditional);
        displayResult("Task 1b: Memory DP", memory);
        */
    }
    catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}