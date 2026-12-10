
#include "knapsack.hpp"

#include <algorithm>
#include <list>
#include <stdexcept>
#include <cstdint>
//#include <vector>

using namespace std;

// ============================================
// Task 1a: Traditional Dynamic Programming
// ============================================

KnapsackResult traditionalDP(const KnapsackInput& input) {

    KnapsackResult result;

    int n = static_cast<int>(input.items.size());
    int W = input.capacity;

    // Create DP table (n+1) x (W+1)
    vector<vector<long long>> F(
        n + 1,
        vector<long long>(W + 1, 0)
    );


    // 1: Fills out the entire table

    for (int i = 1; i <= n; i++) {

        const Item& item = input.items[i - 1];

        for (int j = 1; j <= W; j++) {

            result.basicOps++;

            // when the capacity is too full
            if (item.weight > j) {

                F[i][j] = F[i - 1][j];

            }
            else {

                long long exclude = F[i - 1][j];

                long long include =
                    item.value + F[i - 1][j - item.weight];

                result.basicOps++;

                F[i][j] = max(exclude, include);
            }
        }
    }

  // 2: Set the optimal value

    result.bestValue = F[n][W];

   // Create the list of optimal items

    int remainingCapacity = W;

    for (int i = n; i >= 1; i--) {

        result.basicOps++;

        // If value differs from row above,
        // item i must have been selected.
        if (F[i][remainingCapacity] !=
            F[i - 1][remainingCapacity]) {

            result.selectedItems.push_back(
                input.items[i - 1].index
            );

            remainingCapacity -= input.items[i - 1].weight;
        }
    }

    // Reverse so selected items are in ascending order
    reverse(
        result.selectedItems.begin(),
        result.selectedItems.end()
    );

    // The space it's taken up is saved to help with the report later
    // and to make sure each of the methods are making sense when testing.

    result.spaceTaken =
        static_cast<long long>(n + 1) * (W + 1);

    return result;
}

KnapsackResult memoryDP(const KnapsackInput& input) {

    KnapsackResult result;

    int n = static_cast<int>(input.items.size());
    int W = input.capacity;

    // -1 indicates that a cell has not been calculated
    vector<vector<long long>> F(
        n + 1,
        vector<long long>(W + 1, -1)
    );

    // 1: Setting up the base cases for the memory function

    // Zero capacity always produces zero value
    for (int i = 0; i <= n; i++) {
        F[i][0] = 0;
    }

    // No items means zero value
    for (int j = 0; j <= W; j++) {
        F[0][j] = 0;
    }

    // 2: Check to see if (i,j) has been calculated already


    auto MF = [&](auto&& self, int i, int j) -> long long {

        // Return previously calculated result
        if (F[i][j] != -1) {
            return F[i][j];
        }

        const Item& item = input.items[i - 1];

        result.basicOps++;

        // Item is too heavy
        if (item.weight > j) {

            F[i][j] = self(self, i - 1, j);

        }
        else {

            long long exclude =
                self(self, i - 1, j);

            long long include =
                item.value +
                self(self, i - 1, j - item.weight);

            result.basicOps++;

            F[i][j] = max(exclude, include);
        }

        return F[i][j];
    };

   
    // 3. calulating and setting best value

    result.bestValue = MF(MF, n, W);

    // 4: Creating optimal item list

    int remainingCapacity = W;

    for (int i = n; i >= 1; i--) {

        // Only inspect cells that were calculated.
        // If not calculated, calculate them through MF.
        long long current = MF(MF, i, remainingCapacity);
        long long previous = MF(MF, i - 1, remainingCapacity);

        result.basicOps++;

        if (current != previous) {

            result.selectedItems.push_back(
                input.items[i - 1].index
            );

            remainingCapacity -= input.items[i - 1].weight;
        }
    }

    // Reverse selected items into ascending order
    reverse(
        result.selectedItems.begin(),
        result.selectedItems.end()
    );

    // 5: Counting used tables for the space for use in the report and making sure
    // things make sense.

    for (int i = 0; i <= n; i++) {
        for (int j = 0; j <= W; j++) {

            if (F[i][j] != -1) {
                result.spaceTaken++;
            }
        }
    }

    return result;
}



// Task 1c: Space-efficient Hash Table DP


struct HashNode {
    int i;
    int j;
    long long value;
};

KnapsackResult hashDP(const KnapsackInput& input, int k) {

    KnapsackResult result;

    int n = static_cast<int>(input.items.size());
    int W = input.capacity;

    // Check that the hash table has a valid size
    if (k <= 0) {
        throw invalid_argument("Hash table size must be positive");
    }

    // Create hash table with k buckets
    vector<list<HashNode>> table(k);

    // 1. Hash function

    auto hashFunction = [&](int i, int j) -> int {

        long long key =
            static_cast<long long>(i - 1) * W + j;

        return static_cast<int>(key % k);
    };


   
    // 2. Search for an existing state


    auto findValue = [&](int i, int j, long long& value) -> bool {

        int bucket = hashFunction(i, j);

        // Search the linked list in this bucket
        for (const HashNode& node : table[bucket]) {

            result.basicOps++;

            if (node.i == i && node.j == j) {

                value = node.value;

                return true;
            }
        }

        return false;
    };


   
    // 3. Insert a new state
  

    auto insertValue = [&](int i, int j, long long value) {

        int bucket = hashFunction(i, j);

        table[bucket].push_back({i, j, value});
    };


  
    // 4. Memory function
   

    auto MF = [&](auto&& self, int i, int j) -> long long {

        // Base cases
        if (i == 0 || j == 0) {
            return 0;
        }

        long long storedValue;

        // Check whether this state has already been calculated
        if (findValue(i, j, storedValue)) {

            return storedValue;
        }

        const Item& item = input.items[i - 1];

        result.basicOps++;

        // Item is too heavy
        if (item.weight > j) {

            storedValue = self(self, i - 1, j);

        }
        else {

            // Exclude the current item
            long long exclude =
                self(self, i - 1, j);

            // Include the current item
            long long include =
                item.value +
                self(self, i - 1, j - item.weight);

            result.basicOps++;

            storedValue = max(exclude, include);
        }

        // Store the newly calculated state
        insertValue(i, j, storedValue);

        return storedValue;
    };



    // 5. Calculate optimal knapsack value
   

    result.bestValue = MF(MF, n, W);


  
    // 6. Reconstruct optimal subset
    

    int remainingCapacity = W;

    for (int i = n; i >= 1; i--) {

        long long current =
            MF(MF, i, remainingCapacity);

        long long previous =
            MF(MF, i - 1, remainingCapacity);

        result.basicOps++;

        // If the values differ, item i was selected
        if (current != previous) {

            result.selectedItems.push_back(
                input.items[i - 1].index
            );

            remainingCapacity -= input.items[i - 1].weight;
        }
    }

    // Put selected items in ascending order
    reverse(
        result.selectedItems.begin(),
        result.selectedItems.end()
    );


    // 7. Calculate space used
   

    // Count the number of stored states
    long long storedStates = 0;

    for (const auto& bucket : table) {

        storedStates += bucket.size();
    }
    printf("stored states: %d\n", storedStates);
    // Count buckets + stored nodes
    result.spaceTaken = k + storedStates;


    return result;
}


// Report: Binary Concatenation Hash DP


KnapsackResult binaryHashDP(const KnapsackInput& input, int k) {

    KnapsackResult result;

    int n = static_cast<int>(input.items.size());
    int W = input.capacity;

    if (k <= 0) {
        throw invalid_argument("Hash table size must be positive");
    }

    // Create hash table
    vector<list<HashNode>> table(k);

    // Calculate number of bits required
    auto bitCount = [](int number) -> int {

        int bits = 0;

        while (number > 0) {
            bits++;
            number >>= 1;
        }

        return bits;
    };

    int bn = bitCount(n);
    int bw = bitCount(W);

    // 1. Binary concatenation hash function

    auto hashFunction = [&](int i, int j) -> int {

        uint64_t key =
            (1ULL << (bn + bw)) |
            (static_cast<uint64_t>(i) << bw) |
            static_cast<uint64_t>(j);

        return static_cast<int>(key % k);
    };


    // 2. Search for existing state

    auto findValue = [&](int i, int j, long long& value) -> bool {

        int bucket = hashFunction(i, j);

        for (const HashNode& node : table[bucket]) {

            result.basicOps++;

            if (node.i == i && node.j == j) {

                value = node.value;
                return true;
            }
        }

        return false;
    };

    // 3. Insert new state
    auto insertValue = [&](int i, int j, long long value) {

        int bucket = hashFunction(i, j);

        table[bucket].push_back({i, j, value});
    };
    // 4. Memory function

    auto MF = [&](auto&& self, int i, int j) -> long long {

        if (i == 0 || j == 0) {
            return 0;
        }

        long long storedValue;

        if (findValue(i, j, storedValue)) {
            return storedValue;
        }

        const Item& item = input.items[i - 1];

        result.basicOps++;

        if (item.weight > j) {

            storedValue = self(self, i - 1, j);

        }
        else {

            long long exclude =
                self(self, i - 1, j);

            long long include =
                item.value + self(self, i - 1, j - item.weight);

            result.basicOps++;

            storedValue = max(exclude, include);
        }

        insertValue(i, j, storedValue);

        return storedValue;
    };

    // 5. Calculate optimal value

    result.bestValue = MF(MF, n, W);

    // 6. Reconstruct optimal subset
   

    int remainingCapacity = W;

    for (int i = n; i >= 1; i--) {

        long long current = MF(MF, i, remainingCapacity);
        long long previous = MF(MF, i - 1, remainingCapacity);

        result.basicOps++;

        if (current != previous) {

            result.selectedItems.push_back(
                input.items[i - 1].index
            );

            remainingCapacity -= input.items[i - 1].weight;
        }
    }

    reverse(
        result.selectedItems.begin(),
        result.selectedItems.end()
    );


    // 7. Calculate space used

    long long storedStates = 0;

    for (const auto& bucket : table) {
        storedStates += bucket.size();
    }

    result.spaceTaken = k + storedStates;
    return result;
}