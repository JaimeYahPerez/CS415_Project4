#ifndef LOOT_ROUTE_HPP
#define LOOT_ROUTE_HPP

#include "knapsack.hpp"
#include <string>
#include <vector>

struct LootPosition {
    int itemIndex;
    double x;
    double y;
};

struct RouteResult {
    std::vector<int> visitOrder;
    double totalDistance = 0.0;
    long long distanceChecks = 0;
};

std::vector<LootPosition> readLootPositions(
    const std::string& filename,
    const KnapsackInput& input
);

RouteResult routeInListedOrder(
    const std::vector<LootPosition>& positions,
    const std::vector<int>& selectedIndices,
    double startX = 0.0,
    double startY = 0.0,
    bool returnToStart = false
);

RouteResult nearestNeighborRoute(
    const std::vector<LootPosition>& positions,
    const std::vector<int>& selectedIndices,
    double startX = 0.0,
    double startY = 0.0,
    bool returnToStart = false
);

#endif
