#include "warehouse/putaway_task.h"

#include "warehouse/bin.h"
#include "warehouse/exceptions.h"
#include "warehouse/inventory_item.h"

namespace warehouse {

PutawayTask::PutawayTask()
    : Task(),
      item(),
      targetBin(),
      strategy(),
      sourcePallet()
{}

void PutawayTask::execute() {
    if (item == nullptr) {
        throw WarehouseException("Cannot execute putaway task: no inventory item");
    }
    if (targetBin == nullptr) {
        throw LocationNotAvailableException("Cannot execute putaway task: no target bin chosen");
    }
    setStatus(TaskStatus::InProgress);
    item->moveTo(targetBin);
}

Bin* PutawayTask::chooseBin(const std::vector<Bin*>& candidates) {
    for (Bin* candidate : candidates) {
        if (candidate != nullptr && candidate->isAvailable()) {
            targetBin = candidate;
            return targetBin;
        }
    }
    throw LocationNotAvailableException("No available bin among " + std::to_string(candidates.size()) + " candidates");
}

void PutawayTask::confirm() {
    if (item == nullptr) {
        throw WarehouseException("Cannot confirm putaway: no inventory item");
    }
    if (targetBin == nullptr) {
        throw LocationNotAvailableException("Cannot confirm putaway: no target bin chosen");
    }
    targetBin->occupy(item->getWeight());
}

bool PutawayTask::isDone() const {
    if (getStatus() == TaskStatus::Done) {
        return true;
    }
    if (item == nullptr || targetBin == nullptr) {
        return false;
    }
    return !targetBin->isAvailable();
}

}  // namespace warehouse
