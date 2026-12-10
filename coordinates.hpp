#ifndef COORDINATES_HPP
#define COORDINATES_HPP

#include "knapsack.hpp"
#include <string>
#include <vector>

// Input row i describes the position of item i+1.
// The linear signature penalty uses distance only from (0,0).
struct ItemPosition {
    int itemIndex;
    double x;
    double y;
};

std::vector<ItemPosition> readItemPositions(
    const std::string& filename,
    const KnapsackInput& input
);

#endif
