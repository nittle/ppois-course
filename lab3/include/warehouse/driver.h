#ifndef WAREHOUSE_DRIVER_H
#define WAREHOUSE_DRIVER_H

#include <string>

#include "warehouse/common/types.h"

namespace warehouse {

class Truck;

class Driver {
public:
    Driver();

    void drive();
    void assignTruck(Truck* newTruck);
    void addRoute();
    bool isAvailable() const;
    int getExperience() const;

private:
    std::string licenseClass;
    int experienceYears;
    Truck* truck;
    int routesDone;
    bool available;
};

}  // namespace warehouse

#endif  // WAREHOUSE_DRIVER_H
