#ifndef WAREHOUSE_SHIPMENT_H
#define WAREHOUSE_SHIPMENT_H

#include <string>
#include <vector>

#include "warehouse/common/types.h"

namespace warehouse {

class Customer;
class Carrier;
class ShipmentLine;
class Address;
class Truck;

class Shipment {
public:
    Shipment();

    void addLine(ShipmentLine* line);
    void dispatch();
    void cancel();
    double calculateWeight() const;
    bool isReady() const;
    void loadTruck();
    std::string printManifest() const;

private:
    Id shipmentId;
    std::string number;
    Customer* customer;
    Carrier* carrier;
    std::vector<ShipmentLine*> lines;
    ShipmentStatus status;
    Date shipDate;
    Address* destination;
    double totalWeight;
    Truck* truck;
};

}  // namespace warehouse

#endif  // WAREHOUSE_SHIPMENT_H
