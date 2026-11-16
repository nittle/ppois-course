#ifndef WAREHOUSE_AISLE_H
#define WAREHOUSE_AISLE_H

#include <string>
#include <vector>

#include "warehouse/common/types.h"

namespace warehouse {

class StorageZone;
class Rack;

class Aisle {
public:
    Aisle();

    void addRack(Rack* rack);
    Rack* getRack(int index) const;
    int countRacks() const;
    double getLength() const;

private:
    Id aisleId;
    std::string letter;
    StorageZone* zone;
    std::vector<Rack*> racks;
    double lengthMeters;
};

}  // namespace warehouse

#endif  // WAREHOUSE_AISLE_H
