#include "loot_route.hpp"

#include <cmath>
#include <fstream>
#include <stdexcept>
#include <unordered_map>
#include <unordered_set>

using namespace std;

vector<LootPosition> readLootPositions(
    const string& filename, const KnapsackInput& input) {

    ifstream file(filename);
    if (!file) {
        throw runtime_error("Cannot open coordinates file: " + filename);
    }

    vector<LootPosition> locations;
    double x, y;
    while (file >> x) {
        if (!(file >> y) || !isfinite(x) || !isfinite(y)) {
            throw runtime_error("Invalid x/y coordinate pair in: " + filename);
        }
        if (locations.size() >= input.items.size()) {
            throw runtime_error("Too many coordinate pairs in: " + filename);
        }
        locations.push_back({ input.items[locations.size()].index, x, y });
    }
    if (!file.eof() || locations.size() != input.items.size()) {
        throw runtime_error("Coordinate count or format does not match items in: " + filename);
    }
    return locations;
}

static vector<LootPosition> resolveSelected(
    const vector<LootPosition>& locations,
    const vector<int>& selectedIndices) {

    unordered_map<int, LootPosition> byIndex;
    for (const LootPosition& p : locations) {
        if (!isfinite(p.x) || !isfinite(p.y) ||
            !byIndex.emplace(p.itemIndex, p).second) {
            throw invalid_argument("Invalid or duplicate loot position");
        }
    }

    vector<LootPosition> chosen;
    unordered_set<int> used;
    for (int id : selectedIndices) {
        if (!used.insert(id).second || byIndex.count(id) == 0) {
            throw invalid_argument("Selected item missing position or repeated");
        }
        chosen.push_back(byIndex.at(id));
    }
    return chosen;
}

static double distanceBetween(double ax, double ay, double bx, double by) {
    return hypot(ax - bx, ay - by);
}

RouteResult routeInListedOrder(
    const vector<LootPosition>& locations,
    const vector<int>& selectedIndices,
    double startX, double startY, bool returnToStart) {

    if (!isfinite(startX) || !isfinite(startY)) {
        throw invalid_argument("Starting coordinates must be finite");
    }
    vector<LootPosition> chosen = resolveSelected(locations, selectedIndices);
    RouteResult result;
    double x = startX, y = startY;

    for (const LootPosition& p : chosen) {
        result.totalDistance += distanceBetween(x, y, p.x, p.y);
        ++result.distanceChecks;
        result.visitOrder.push_back(p.itemIndex);
        x = p.x;
        y = p.y;
    }
    if (returnToStart && !chosen.empty()) {
        result.totalDistance += distanceBetween(x, y, startX, startY);
        ++result.distanceChecks;
    }
    return result;
}

RouteResult nearestNeighborRoute(
    const vector<LootPosition>& locations,
    const vector<int>& selectedIndices,
    double startX, double startY, bool returnToStart) {

    if (!isfinite(startX) || !isfinite(startY)) {
        throw invalid_argument("Starting coordinates must be finite");
    }
    vector<LootPosition> chosen = resolveSelected(locations, selectedIndices);
    vector<bool> visited(chosen.size(), false);
    RouteResult result;
    double x = startX, y = startY;

    for (size_t step = 0; step < chosen.size(); ++step) {
        size_t nearest = chosen.size();
        double best = 0.0;

        for (size_t j = 0; j < chosen.size(); ++j) {
            if (visited[j]) continue;
            double d = distanceBetween(x, y, chosen[j].x, chosen[j].y);
            ++result.distanceChecks;
            if (nearest == chosen.size() || d < best ||
                (d == best && chosen[j].itemIndex < chosen[nearest].itemIndex)) {
                best = d;
                nearest = j;
            }
        }

        visited[nearest] = true;
        result.visitOrder.push_back(chosen[nearest].itemIndex);
        result.totalDistance += best;
        x = chosen[nearest].x;
        y = chosen[nearest].y;
    }
    if (returnToStart && !chosen.empty()) {
        result.totalDistance += distanceBetween(x, y, startX, startY);
        ++result.distanceChecks;
    }
    return result;
}
