#include "warehouse/truck.h"

#include "warehouse/exceptions.h"

namespace warehouse {

Truck::Truck()
    : truckId(),
      plateNumber(),
      capacityKg(),
      volumeM3(),
      status(),
      mileageKm(),
      currentLoadKg()
{}

void Truck::load(double weightKg) {
    if (weightKg <= 0.0) {
        throw InvalidShipmentException("Cannot load a non-positive weight onto a truck");
    }
    if (currentLoadKg + weightKg > capacityKg) {
        throw OverCapacityException("Truck " + plateNumber + " would exceed its capacity");
    }
    currentLoadKg += weightKg;
    if (status == TruckStatus::Empty) {
        status = TruckStatus::Loading;
    }
}

void Truck::unload(double weightKg) {
    if (weightKg < 0.0 || weightKg > currentLoadKg) {
        throw InvalidShipmentException("Cannot unload more weight than the truck carries");
    }
    currentLoadKg -= weightKg;
    if (status != TruckStatus::InService) {
        status = currentLoadKg <= 0.0 ? TruckStatus::Empty : TruckStatus::Loading;
    }
}

bool Truck::isOverloaded() const {
    return currentLoadKg > capacityKg;
}

void Truck::addMileage(double km) {
    if (km <= 0.0) {
        return;  // неположительный пробег не учитывается
    }
    mileageKm += km;
    if (mileageKm >= 100000.0) {
        status = TruckStatus::InService;
    }
}

bool Truck::needsService() const {
    return mileageKm >= 100000.0;
}

TruckStatus Truck::getStatus() const {
    return status;
}

}  // namespace warehouse
