#include "warehouse/move_task.h"

#include "warehouse/bin.h"
#include "warehouse/exceptions.h"
#include "warehouse/inventory_item.h"

namespace warehouse {

MoveTask::MoveTask()
    : Task(),
      item(),
      fromBin(),
      toBin(),
      reason()
{}

void MoveTask::execute() {
    validate();
    setStatus(TaskStatus::InProgress);
    fromBin->release();
    toBin->occupy(item->getWeight());
    item->moveTo(toBin);
}

void MoveTask::validate() const {
    if (item == nullptr) {
        throw InvalidMovementException("Move task has no inventory item");
    }
    if (fromBin == nullptr || toBin == nullptr) {
        throw InvalidMovementException("Move task requires both source and destination bins");
    }
    if (fromBin == toBin) {
        throw InvalidMovementException("Source and destination bins are the same");
    }
}

bool MoveTask::isSameLocation() const {
    if (fromBin == nullptr || toBin == nullptr) {
        return false;
    }
    return fromBin == toBin;
}

}  // namespace warehouse
