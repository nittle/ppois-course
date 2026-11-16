#ifndef WAREHOUSE_PUTAWAY_TASK_H
#define WAREHOUSE_PUTAWAY_TASK_H

#include <vector>

#include "warehouse/common/types.h"
#include "warehouse/task.h"

namespace warehouse {

class InventoryItem;
class Bin;
class Pallet;

class PutawayTask : public Task {
public:
    PutawayTask();

    void execute() override;
    Bin* chooseBin(const std::vector<Bin*>& candidates);
    void confirm();
    bool isDone() const;

private:
    InventoryItem* item;
    Bin* targetBin;
    PutawayStrategy strategy;
    Pallet* sourcePallet;
};

}  // namespace warehouse

#endif  // WAREHOUSE_PUTAWAY_TASK_H
