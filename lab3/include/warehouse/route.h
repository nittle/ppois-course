#ifndef WAREHOUSE_ROUTE_H
#define WAREHOUSE_ROUTE_H

#include <string>
#include <vector>

#include "warehouse/common/types.h"

namespace warehouse {

class Address;
class Driver;

class Route {
public:
    Route();

    void addStop(Address* stop);
    double getTotalDistance() const;
    double estimateTime(double speedKmh) const;
    void optimize();
    void assignDriver(Driver* newDriver);

private:
    Id routeId;
    std::string name;
    std::vector<Address*> stops;
    double distanceKm;
    double estimatedHours;
    Driver* driver;
};

}  // namespace warehouse

#endif  // WAREHOUSE_ROUTE_H
