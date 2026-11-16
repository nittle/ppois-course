#include "warehouse/inventory_controller.h"

#include "warehouse/exceptions.h"
#include "warehouse/inventory_count.h"
#include "warehouse/storage_zone.h"

namespace warehouse {

InventoryController::InventoryController()
    : Employee(),
      lastCountDate(),
      accuracy(),
      countsDone(),
      assignedZone()
{}

void InventoryController::planCount(InventoryCount* count) {
    if (count == nullptr) {
        throw WarehouseException("Cannot plan a null inventory count");
    }
    count->attachController(this);
}

void InventoryController::recordCount(InventoryCount* count) {
    if (count == nullptr) {
        throw WarehouseException("Cannot record a null inventory count");
    }
    lastCountDate = count->getPlannedDate();
    ++countsDone;
}

double InventoryController::getAccuracy() const {
    return accuracy;
}

void InventoryController::assignZone(StorageZone* zone) {
    assignedZone = zone;
}

}  // namespace warehouse
