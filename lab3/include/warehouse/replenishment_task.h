#ifndef WAREHOUSE_REPLENISHMENT_TASK_H
#define WAREHOUSE_REPLENISHMENT_TASK_H

#include "warehouse/task.h"

namespace warehouse {

class Product;
class Bin;
class StorageZone;

class ReplenishmentTask : public Task {
public:
    ReplenishmentTask();

    void execute() override;
    double calculateDeficit(double currentQuantity) const;
    bool isNeeded(double currentQuantity) const;
    void confirm();

private:
    Product* product;
    Bin* sourceBin;
    StorageZone* targetZone;
    double targetQuantity;
};

}  // namespace warehouse

#endif  // WAREHOUSE_REPLENISHMENT_TASK_H
