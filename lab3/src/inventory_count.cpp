#include "warehouse/inventory_count.h"

#include "warehouse/count_line.h"
#include "warehouse/exceptions.h"

namespace warehouse {

InventoryCount::InventoryCount()
    : countId(),
      zone(),
      lines(),
      status(),
      plannedDate(),
      controller()
{}

void InventoryCount::addLine(CountLine* line) {
    if (line == nullptr) {
        throw WarehouseException("Cannot add a null line to inventory count #" + std::to_string(countId));
    }
    if (status == CountStatus::Closed || status == CountStatus::Cancelled) {
        throw CountAlreadyClosedException("Cannot add lines to a finished inventory count #" +
                                          std::to_string(countId));
    }
    for (CountLine* existing : lines) {
        if (existing == line) {
            return;  // строка уже учитывается
        }
    }
    lines.push_back(line);
}

void InventoryCount::start() {
    if (status == CountStatus::Closed || status == CountStatus::Cancelled) {
        throw CountAlreadyClosedException("Inventory count #" + std::to_string(countId) +
                                          " is already closed and cannot be started");
    }
    status = CountStatus::InProgress;
}

void InventoryCount::close() {
    if (status == CountStatus::Closed || status == CountStatus::Cancelled) {
        throw CountAlreadyClosedException("Inventory count #" + std::to_string(countId) +
                                          " is already closed");
    }
    status = CountStatus::Closed;
}

double InventoryCount::calculateDelta() const {
    double delta = 0.0;
    for (const CountLine* line : lines) {
        if (line != nullptr) {
            delta += line->getDelta();
        }
    }
    return delta;
}

bool InventoryCount::hasDiscrepancy() const {
    for (const CountLine* line : lines) {
        if (line != nullptr && !line->isMatch()) {
            return true;
        }
    }
    return false;
}

bool InventoryCount::isClosed() const {
    return status == CountStatus::Closed;
}

void InventoryCount::attachController(InventoryController* newController) {
    if (status == CountStatus::Closed || status == CountStatus::Cancelled) {
        throw CountAlreadyClosedException("Cannot attach a controller to a finished inventory count #" +
                                          std::to_string(countId));
    }
    controller = newController;  // nullptr допустим — снятие контролёра
}

Date InventoryCount::getPlannedDate() const {
    return plannedDate;
}

}  // namespace warehouse
