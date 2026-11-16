#ifndef WAREHOUSE_MOVE_TASK_H
#define WAREHOUSE_MOVE_TASK_H

#include <string>

#include "warehouse/task.h"

namespace warehouse {

class InventoryItem;
class Bin;

class MoveTask : public Task {
public:
    MoveTask();

    void execute() override;
    void validate() const;
    bool isSameLocation() const;

private:
    InventoryItem* item;
    Bin* fromBin;
    Bin* toBin;
    std::string reason;
};

}  // namespace warehouse

#endif  // WAREHOUSE_MOVE_TASK_H
