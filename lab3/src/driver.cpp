#include "warehouse/driver.h"

#include "warehouse/exceptions.h"

namespace warehouse {

Driver::Driver()
    : licenseClass(),
      experienceYears(),
      truck(),
      routesDone(),
      available()
{}

void Driver::drive() {
    if (!available) {
        throw WorkerNotAvailableException("Driver is not available for a route");
    }
    if (truck == nullptr) {
        throw WorkerNotAvailableException("Driver cannot drive without an assigned truck");
    }
}

void Driver::assignTruck(Truck* newTruck) {
    truck = newTruck;
    // Назначенный грузовик делает водителя доступным для рейса,
    // освобождение грузовика водителя недоступен.
    available = newTruck != nullptr;
}

void Driver::addRoute() {
    ++routesDone;
}

bool Driver::isAvailable() const {
    return available;
}

int Driver::getExperience() const {
    return experienceYears;
}

}  // namespace warehouse
