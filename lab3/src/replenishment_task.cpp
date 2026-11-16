#include "warehouse/replenishment_task.h"

#include "warehouse/bin.h"
#include "warehouse/exceptions.h"
#include "warehouse/product.h"
#include "warehouse/storage_zone.h"

namespace warehouse {

ReplenishmentTask::ReplenishmentTask()
    : Task(),
      product(),
      sourceBin(),
      targetZone(),
      targetQuantity()
{}

void ReplenishmentTask::execute() {
    if (product == nullptr) {
        throw ProductNotFoundException("Cannot execute replenishment: no product specified");
    }
    if (sourceBin == nullptr) {
        throw LocationNotAvailableException("Cannot execute replenishment: no source bin");
    }
    if (targetQuantity <= 0.0) {
        throw WarehouseException("Cannot execute replenishment: target quantity must be positive, got " +
                                 std::to_string(targetQuantity));
    }
    setStatus(TaskStatus::InProgress);
}

double ReplenishmentTask::calculateDeficit(double currentQuantity) const {
    double deficit = targetQuantity - currentQuantity;
    return deficit > 0.0 ? deficit : 0.0;
}

bool ReplenishmentTask::isNeeded(double currentQuantity) const {
    return calculateDeficit(currentQuantity) > 0.0;
}

void ReplenishmentTask::confirm() {
    if (product == nullptr) {
        throw ProductNotFoundException("Cannot confirm replenishment: no product specified");
    }
    if (targetQuantity <= 0.0) {
        throw WarehouseException("Cannot confirm replenishment: target quantity must be positive, got " +
                                 std::to_string(targetQuantity));
    }
    if (getStatus() == TaskStatus::Done) {
        throw WarehouseException("Replenishment task is already confirmed");
    }
    if (getStatus() == TaskStatus::Cancelled) {
        throw WarehouseException("Cannot confirm cancelled replenishment task");
    }
    setStatus(TaskStatus::Done);
}

}  // namespace warehouse
