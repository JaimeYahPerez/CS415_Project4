#pragma once

#ifndef KNAPSACK_HPP
#define KNAPSACK_HPP

#include <vector>

struct Item {
    int index;
    int weight;
    long long value;
};

struct KnapsackInput {
    int capacity;
    std::vector<Item> items;
};

struct KnapsackResult {
    long long bestValue = 0;
    std::vector<int> selectedItems;
    long long basicOps = 0;
    long long spaceTaken = 0;
};


// Task 1a 
KnapsackResult traditionalDP(const KnapsackInput& input);

// Task 1b
KnapsackResult memoryDP(const KnapsackInput& input);

// Task 1c
KnapsackResult hashDP(const KnapsackInput& input, int k);

// This is just for our report!
KnapsackResult binaryHashDP(const KnapsackInput& input, int k);
#endif
