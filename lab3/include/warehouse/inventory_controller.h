#ifndef WAREHOUSE_INVENTORY_CONTROLLER_H
#define WAREHOUSE_INVENTORY_CONTROLLER_H

#include "warehouse/common/types.h"
#include "warehouse/employee.h"

namespace warehouse {

class InventoryCount;
class StorageZone;

class InventoryController : public Employee {
public:
    InventoryController();

    void planCount(InventoryCount* count);
    void recordCount(InventoryCount* count);
    double getAccuracy() const;
    void assignZone(StorageZone* zone);

private:
    Date lastCountDate;
    double accuracy;
    int countsDone;
    StorageZone* assignedZone;
};

}  // namespace warehouse

#endif  // WAREHOUSE_INVENTORY_CONTROLLER_H
