#include "warehouse/pick_path.h"

#include <algorithm>

#include "warehouse/bin.h"
#include "warehouse/exceptions.h"

namespace warehouse {

PickPath::PickPath()
    : pathId(),
      stops(),
      distanceMeters(),
      algorithm()
{}

void PickPath::addStop(Bin* bin) {
    if (bin == nullptr) {
        throw WarehouseException("Cannot add a null bin to pick path " + std::to_string(pathId));
    }
    stops.push_back(bin);
    distanceMeters = getTotalDistance();
}

double PickPath::getTotalDistance() const {
    if (stops.size() < 2) {
        return 0.0;
    }
    double total = 0.0;
    for (std::size_t i = 1; i < stops.size(); ++i) {
        if (stops[i - 1] == nullptr || stops[i] == nullptr) {
            continue;
        }
        Id previous = stops[i - 1]->getId();
        Id next = stops[i]->getId();
        Id gap = previous > next ? previous - next : next - previous;
        total += static_cast<double>(gap) * 1.5;
    }
    return total;
}

void PickPath::optimize() {
    std::sort(stops.begin(), stops.end(),
              [](const Bin* lhs, const Bin* rhs) { return lhs->getId() < rhs->getId(); });
    algorithm = "sorted-by-bin-id";
    distanceMeters = getTotalDistance();
}

void PickPath::reverse() {
    std::reverse(stops.begin(), stops.end());
    distanceMeters = getTotalDistance();
}

bool PickPath::containsBin(const Bin* bin) const {
    if (bin == nullptr) {
        return false;
    }
    return std::find(stops.begin(), stops.end(), bin) != stops.end();
}

}  // namespace warehouse
