#include "warehouse/dock.h"

#include <string>

#include "warehouse/exceptions.h"

namespace warehouse {

namespace {

constexpr int kMaxScheduledArrivals = 10;

}  // namespace

Dock::Dock()
    : dockId(),
      number(),
      dockType(),
      busy(),
      scheduledArrivals()
{}

void Dock::book() {
    if (busy) {
        throw LocationNotAvailableException("Dock " + std::to_string(number) + " is already busy");
    }
    busy = true;
}

void Dock::release() {
    busy = false;
}

bool Dock::isAvailable() const {
    return !busy;
}

void Dock::scheduleArrival() {
    if (scheduledArrivals >= kMaxScheduledArrivals) {
        throw OverCapacityException("Dock " + std::to_string(number) + " already has " +
                                    std::to_string(kMaxScheduledArrivals) +
                                    " scheduled arrivals");
    }
    ++scheduledArrivals;
}

}  // namespace warehouse
