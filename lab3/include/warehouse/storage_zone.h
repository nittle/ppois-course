#ifndef WAREHOUSE_STORAGE_ZONE_H
#define WAREHOUSE_STORAGE_ZONE_H

#include <string>
#include <vector>

#include "warehouse/common/types.h"

namespace warehouse {

class Rack;

class StorageZone {
public:
    StorageZone();

    void addRack(Rack* rack);
    void removeRack(Rack* rack);
    Rack* findRack(const std::string& rackCode) const;
    double getUtilization() const;
    bool isClimateControlled() const;
    double getFreeCapacity() const;
    std::string getName() const;

private:
    Id zoneId;
    std::string name;
    ZoneType zoneType;
    std::vector<Rack*> racks;
    double minTemp;
    double maxTemp;
    double capacityKg;
};

}  // namespace warehouse

#endif  // WAREHOUSE_STORAGE_ZONE_H
