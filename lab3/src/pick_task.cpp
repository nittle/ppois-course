#include "warehouse/pick_task.h"

#include "warehouse/exceptions.h"
#include "warehouse/shipment_line.h"

namespace warehouse {

PickTask::PickTask()
    : Task(),
      shipmentLine(),
      pickPath(),
      pickedQuantity(),
      pallet()
{}

void PickTask::execute() {
    setStatus(TaskStatus::InProgress);
}

void PickTask::pick(double amount) {
    if (shipmentLine == nullptr) {
        throw InvalidShipmentException("Cannot pick: pick task has no shipment line");
    }
    if (amount <= 0.0) {
        throw InvalidShipmentException("Pick amount must be positive, got " + std::to_string(amount));
    }
    if (amount > shipmentLine->getRemaining()) {
        throw InvalidShipmentException("Pick amount " + std::to_string(amount) +
                                       " exceeds remaining quantity " + std::to_string(shipmentLine->getRemaining()));
    }
    pickedQuantity += amount;
    shipmentLine->pick(amount);
}

double PickTask::getProgress() const {
    if (shipmentLine == nullptr) {
        return 0.0;
    }
    double remaining = shipmentLine->getRemaining();
    double total = pickedQuantity + remaining;
    if (total <= 0.0) {
        return 0.0;
    }
    return pickedQuantity / total;
}

bool PickTask::verify() const {
    if (shipmentLine == nullptr) {
        return false;
    }
    return shipmentLine->isPicked();
}

}  // namespace warehouse
