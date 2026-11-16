#ifndef WAREHOUSE_CARRIER_H
#define WAREHOUSE_CARRIER_H

#include <string>
#include <vector>

#include "warehouse/common/types.h"

namespace warehouse {

class Truck;
class Shipment;

class Carrier {
public:
    Carrier();

    void assignTruck(Truck* truck);
    void assignShipment(Shipment* shipment);
    double calculateCost(double distanceKm) const;
    bool isAvailable() const;
    void renewContract(const Date& newEnd);

private:
    Id carrierId;
    std::string name;
    double rating;
    Date contractEnd;
    std::vector<Truck*> trucks;
};

}  // namespace warehouse

#endif  // WAREHOUSE_CARRIER_H
