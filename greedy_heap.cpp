
#include "greedy_heap.hpp"
#include "greedy_common.hpp"

#include <algorithm>
#include <vector>

using namespace std;

// Restore max-heap property starting at index i.
static void siftDown(
    vector<Item>& heap,
    size_t i,
    long long& ops
) {
    size_t n = heap.size();

    while (true) {
        size_t largest = i;
        size_t left = 2 * i + 1;
        size_t right = 2 * i + 2;

        // Compare left child with current largest.
        if (left < n) {
            ops++;

            if (higherPriority(heap[left], heap[largest])) {
                largest = left;
            }
        }

        // Compare right child with current largest.
        if (right < n) {
            ops++;

            if (higherPriority(heap[right], heap[largest])) {
                largest = right;
            }
        }

        // Heap property is satisfied.
        if (largest == i) {
            break;
        }

        swap(heap[i], heap[largest]);
        ops++;  // One swap

        i = largest;
    }
}

// Build max-heap using bottom-up construction.
static void buildMaxHeap(
    vector<Item>& heap,
    long long& ops
) {
    // Start at the last internal node.
    for (size_t i = heap.size() / 2; i > 0; --i) {
        siftDown(heap, i - 1, ops);
    }
}

// Remove and return the maximum-priority item.
static Item deleteMax(
    vector<Item>& heap,
    long long& ops
) {
    // Caller guarantees heap is nonempty.
    Item maximum = heap.front();
    ops++;  // Retrieve maximum item

    if (heap.size() == 1) {
        heap.pop_back();
        return maximum;
    }

    // Move last item to root.
    heap[0] = heap.back();
    ops++;  // Item movement

    heap.pop_back();

    // Restore heap property.
    siftDown(heap, 0, ops);

    return maximum;
}

// Task 2b: Greedy knapsack using a max-heap.
KnapsackResult greedyHeap(const KnapsackInput& input) {

    KnapsackResult result;

    // Copy input to preserve original item order.
    vector<Item> heap = input.items;

    int n = static_cast<int>(heap.size());

    if (n == 0) {
        return result;
    }

    // Build heap in linear time.
    buildMaxHeap(heap, result.basicOps);

    int remainingCapacity = input.capacity;

    // Repeatedly retrieve highest-priority item.
    while (!heap.empty()) {

        Item item = deleteMax(heap, result.basicOps);

        result.basicOps++;  // Check whether item fits

        // Required stopping rule:
        // Stop immediately at the first item that does not fit.
        if (item.weight > remainingCapacity) {
            break;
        }

        // Select item.
        result.bestValue += item.value;
        result.basicOps++;

        remainingCapacity -= item.weight;
        result.basicOps++;

        result.selectedItems.push_back(item.index);
        result.basicOps++;
    }

    // Arrange selected indices in ascending order,
    // using the same method as Task 2a.
    vector<bool> selected(n + 1, false);

    for (int index : result.selectedItems) {
        selected[index] = true;
        result.basicOps++;
    }

    result.selectedItems.clear();

    for (int i = 1; i <= n; i++) {
        result.basicOps++;  // Check selected index

        if (selected[i]) {
            result.selectedItems.push_back(i);
            result.basicOps++;
        }
    }

    return result;
}
