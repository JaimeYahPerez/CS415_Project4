
#include "greedy_sort.hpp"
#include "greedy_common.hpp"

#include <algorithm>
#include <vector>

using namespace std;

// Merge two sorted parts of the item array.
static void mergeItems(
    vector<Item>& items,
    vector<Item>& temp,
    int left,
    int mid,
    int right,
    long long& ops
) {
    int i = left;
    int j = mid + 1;
    int k = left;

    // Merge both halves in decreasing priority.
    while (i <= mid && j <= right) {

        ops++;  // Priority comparison

        if (higherPriority(items[i], items[j])) {
            temp[k++] = items[i++];
        }
        else {
            temp[k++] = items[j++];
        }

        ops++;  // Copy to temporary array
    }

    // Copy remaining left-half items.
    while (i <= mid) {
        temp[k++] = items[i++];
        ops++;
    }

    // Copy remaining right-half items.
    while (j <= right) {
        temp[k++] = items[j++];
        ops++;
    }

    // Copy merged section back to original array.
    for (int p = left; p <= right; p++) {
        items[p] = temp[p];
        ops++;
    }
}

// Recursive merge sort.
static void mergeSortItems(
    vector<Item>& items,
    vector<Item>& temp,
    int left,
    int right,
    long long& ops
) {
    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;

    mergeSortItems(items, temp, left, mid, ops);
    mergeSortItems(items, temp, mid + 1, right, ops);

    mergeItems(items, temp, left, mid, right, ops);
}

// Task 2a: Greedy knapsack using merge sort.
KnapsackResult greedySort(const KnapsackInput& input) {

    KnapsackResult result;

    // Work with a copy so the original input is unchanged.
    vector<Item> items = input.items;

    int n = static_cast<int>(items.size());

    if (n == 0) {
        return result;
    }

    // Sort items by decreasing value-to-weight ratio.
    vector<Item> temp(n);

    mergeSortItems(items, temp, 0, n - 1, result.basicOps);

    // Apply greedy selection.
    int remainingCapacity = input.capacity;

    for (const Item& item : items) {

        result.basicOps++;  // Check whether item fits

        // Stop at the FIRST item that does not fit.
        if (item.weight > remainingCapacity) {
            break;
        }

        result.bestValue += item.value;
        result.basicOps++;

        remainingCapacity -= item.weight;
        result.basicOps++;

        result.selectedItems.push_back(item.index);
        result.basicOps++;
    }

    // Sort original indices for consistent subset display.
    // Since indices are in [1,n], use an index-presence array
    // to avoid an additional comparison sort.
    vector<bool> selected(n + 1, false);

    for (int index : result.selectedItems) {
        selected[index] = true;
        result.basicOps++;
    }

    result.selectedItems.clear();

    for (int i = 1; i <= n; i++) {
        result.basicOps++;  // Check whether index was selected

        if (selected[i]) {
            result.selectedItems.push_back(i);
            result.basicOps++;  // Record index
        }
    }

    return result;
}
