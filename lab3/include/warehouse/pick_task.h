#ifndef WAREHOUSE_PICK_TASK_H
#define WAREHOUSE_PICK_TASK_H

#include "warehouse/task.h"

namespace warehouse {

class ShipmentLine;
class PickPath;
class Pallet;

class PickTask : public Task {
public:
    PickTask();

    void execute() override;
    void pick(double amount);
    double getProgress() const;
    bool verify() const;

private:
    ShipmentLine* shipmentLine;
    PickPath* pickPath;
    double pickedQuantity;
    Pallet* pallet;
};

}  // namespace warehouse

#endif  // WAREHOUSE_PICK_TASK_H
