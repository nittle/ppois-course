#ifndef WAREHOUSE_PICK_PATH_H
#define WAREHOUSE_PICK_PATH_H

#include <string>
#include <vector>

#include "warehouse/common/types.h"

namespace warehouse {

class Bin;

class PickPath {
public:
    PickPath();

    void addStop(Bin* bin);
    double getTotalDistance() const;
    void optimize();
    void reverse();
    bool containsBin(const Bin* bin) const;

private:
    Id pathId;
    std::vector<Bin*> stops;
    double distanceMeters;
    std::string algorithm;
};

}  // namespace warehouse

#endif  // WAREHOUSE_PICK_PATH_H
