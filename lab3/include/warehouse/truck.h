#ifndef WAREHOUSE_TRUCK_H
#define WAREHOUSE_TRUCK_H

#include <string>

#include "warehouse/common/types.h"

namespace warehouse {

class Truck {
public:
    Truck();

    void load(double weightKg);
    void unload(double weightKg);
    bool isOverloaded() const;
    void addMileage(double km);
    bool needsService() const;
    TruckStatus getStatus() const;

private:
    Id truckId;
    std::string plateNumber;
    double capacityKg;
    double volumeM3;
    TruckStatus status;
    double mileageKm;
    double currentLoadKg;
};

}  // namespace warehouse

#endif  // WAREHOUSE_TRUCK_H
