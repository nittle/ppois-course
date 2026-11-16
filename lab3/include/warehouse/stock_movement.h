#ifndef WAREHOUSE_STOCK_MOVEMENT_H
#define WAREHOUSE_STOCK_MOVEMENT_H

#include <string>

#include "warehouse/common/types.h"

namespace warehouse {

class InventoryItem;
class Bin;
class Employee;

class StockMovement {
public:
    StockMovement();

    void validate() const;
    bool isIncoming() const;
    bool isOutgoing() const;
    std::string describe() const;
    MovementType getOpposite() const;
    InventoryItem* getItem() const;
    double getQuantity() const;
    Date getTimestamp() const;

private:
    Id movementId;
    InventoryItem* item;
    MovementType movementType;
    double quantity;
    Bin* fromBin;
    Bin* toBin;
    Date timestamp;
    Employee* performer;
    std::string reason;
};

}  // namespace warehouse

#endif  // WAREHOUSE_STOCK_MOVEMENT_H
