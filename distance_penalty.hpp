#ifndef DISTANCE_PENALTY_HPP
#define DISTANCE_PENALTY_HPP

#include "knapsack.hpp"
#include "coordinates.hpp"

#include <vector>

// Distances are measured independently from the fixed start (0, 0).
// Algorithm inputs remain integer-valued, so each V_i - lambda * D_i
// is rounded once to the nearest long long before optimization.
struct DistanceAdjustedInput {
    KnapsackInput knapsack;
    std::vector<double> originDistances;
};

DistanceAdjustedInput applyDistancePenalty(
    const KnapsackInput& original,
    const std::vector<ItemPosition>& positions,
    double lambda
);

#endif
