#include "distance_penalty.hpp"

#include <cmath>
#include <limits>
#include <stdexcept>
#include <string>

DistanceAdjustedInput applyDistancePenalty(
    const KnapsackInput& original,
    const std::vector<LootPosition>& positions,
    double lambda
) {
    if (!std::isfinite(lambda) || lambda < 0.0) {
        throw std::invalid_argument("Lambda must be finite and nonnegative");
    }
    if (original.items.size() != positions.size()) {
        throw std::invalid_argument("Item/position count mismatch");
    }

    DistanceAdjustedInput adjusted;
    adjusted.knapsack = original;  // Never modify the original experiment input.
    adjusted.originDistances.reserve(positions.size());

    for (size_t i = 0; i < original.items.size(); ++i) {
        const Item& source = original.items[i];
        const LootPosition& position = positions[i];

        if (position.itemIndex != source.index ||
            !std::isfinite(position.x) || !std::isfinite(position.y)) {
            throw std::invalid_argument("Invalid coordinates or item index order");
        }

        const double distance = std::hypot(position.x, position.y);
        const double effective = static_cast<double>(source.value) - lambda * distance;
        if (!std::isfinite(distance) || !std::isfinite(effective) ||
            effective < 0.5 ||
            static_cast<long double>(effective) >=
                static_cast<long double>(std::numeric_limits<long long>::max())) {
            throw std::invalid_argument(
                "Lambda yields a zero/negative or out-of-range rounded item value for item " +
                std::to_string(source.index) + "; reduce lambda"
            );
        }

        adjusted.originDistances.push_back(distance);
        adjusted.knapsack.items[i].value = std::llround(effective);
    }

    return adjusted;
}
