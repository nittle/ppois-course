#include "warehouse/bin.h"

#include "warehouse/exceptions.h"

namespace warehouse {

Bin::Bin()
    : binId(),
      code(),
      shelf(),
      occupied(),
      currentWeightKg(),
      maxWeightKg()
{}

void Bin::occupy(double weightKg) {
    if (weightKg <= 0.0) {
        throw WarehouseException("Cannot occupy bin " + code + " with a non-positive weight");
    }
    if (occupied) {
        throw LocationNotAvailableException("Bin " + code + " is already occupied");
    }
    if (weightKg > getFreeCapacity()) {
        throw OverCapacityException("Weight " + std::to_string(weightKg) +
                                    " exceeds the free capacity of bin " + code);
    }
    occupied = true;
    currentWeightKg = weightKg;
}

void Bin::release() {
    occupied = false;
    currentWeightKg = 0.0;
}

bool Bin::canHold(double weightKg) const {
    return !occupied && weightKg > 0.0 && weightKg <= getFreeCapacity();
}

double Bin::getFreeCapacity() const {
    double freeKg = maxWeightKg - currentWeightKg;
    return freeKg > 0.0 ? freeKg : 0.0;
}

bool Bin::isAvailable() const {
    return !occupied;
}

double Bin::getMaxWeight() const {
    return maxWeightKg;
}

Id Bin::getId() const {
    return binId;
}

}  // namespace warehouse
