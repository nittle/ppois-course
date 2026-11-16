#ifndef WAREHOUSE_INVENTORY_COUNT_H
#define WAREHOUSE_INVENTORY_COUNT_H

#include <vector>

#include "warehouse/common/types.h"

namespace warehouse {

class StorageZone;
class CountLine;
class InventoryController;

class InventoryCount {
public:
    InventoryCount();

    void addLine(CountLine* line);
    void start();
    void close();
    double calculateDelta() const;
    bool hasDiscrepancy() const;
    bool isClosed() const;
    void attachController(InventoryController* controller);
    Date getPlannedDate() const;

private:
    Id countId;
    StorageZone* zone;
    std::vector<CountLine*> lines;
    CountStatus status;
    Date plannedDate;
    InventoryController* controller;
};

}  // namespace warehouse

#endif  // WAREHOUSE_INVENTORY_COUNT_H
