#ifndef WAREHOUSE_BIN_H
#define WAREHOUSE_BIN_H

#include <string>

#include "warehouse/common/types.h"

namespace warehouse {

class Shelf;

class Bin {
public:
    Bin();

    void occupy(double weightKg);
    void release();
    bool canHold(double weightKg) const;
    double getFreeCapacity() const;
    bool isAvailable() const;
    double getMaxWeight() const;
    Id getId() const;

private:
    Id binId;
    std::string code;
    Shelf* shelf;
    bool occupied;
    double currentWeightKg;
    double maxWeightKg;
};

}  // namespace warehouse

#endif  // WAREHOUSE_BIN_H
