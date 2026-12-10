#include "coordinates.hpp"

#include <cmath>
#include <fstream>
#include <stdexcept>

std::vector<ItemPosition> readItemPositions(
    const std::string& filename,
    const KnapsackInput& input
) {
    std::ifstream file(filename);
    if (!file) {
        throw std::runtime_error("Cannot open coordinate file: " + filename);
    }
    std::vector<ItemPosition> positions;
    double x = 0.0, y = 0.0;
    while (file >> x) {
        if (!(file >> y) || !std::isfinite(x) || !std::isfinite(y)) {
            throw std::runtime_error("Invalid x/y pair in: " + filename);
        }
        if (positions.size() >= input.items.size()) {
            throw std::runtime_error("Too many coordinate pairs in: " + filename);
        }
        positions.push_back({input.items[positions.size()].index, x, y});
    }
    if (!file.eof() || positions.size() != input.items.size()) {
        throw std::runtime_error("Coordinate count/format mismatch in: " + filename);
    }
    return positions;
}
