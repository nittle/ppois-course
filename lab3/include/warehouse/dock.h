#ifndef WAREHOUSE_DOCK_H
#define WAREHOUSE_DOCK_H

#include "warehouse/common/types.h"

namespace warehouse {

class Dock {
public:
    Dock();

    void book();
    void release();
    bool isAvailable() const;
    void scheduleArrival();

private:
    Id dockId;
    int number;
    DockType dockType;
    bool busy;
    int scheduledArrivals;
};

}  // namespace warehouse

#endif  // WAREHOUSE_DOCK_H
