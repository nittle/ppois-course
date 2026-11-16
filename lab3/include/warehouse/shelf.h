#ifndef WAREHOUSE_SHELF_H
#define WAREHOUSE_SHELF_H

#include <vector>

#include "warehouse/common/types.h"

namespace warehouse {

class Rack;
class Bin;

class Shelf {
public:
    Shelf();

    void addBin(Bin* bin);
    Bin* getBin(int index) const;
    int countFreeBins() const;
    bool isFree() const;
    double getFreeWeight() const;
    double getMaxWeight() const;

private:
    Id shelfId;
    Rack* rack;
    int level;
    std::vector<Bin*> bins;
    double maxWeightKg;
};

}  // namespace warehouse

#endif  // WAREHOUSE_SHELF_H
