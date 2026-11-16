#ifndef WAREHOUSE_INVENTORY_ITEM_H
#define WAREHOUSE_INVENTORY_ITEM_H

#include "warehouse/common/types.h"

namespace warehouse {

class Product;
class Batch;
class Bin;

class InventoryItem {
public:
    InventoryItem();

    void reserve(double amount);
    void release(double amount);
    void increase(double amount);
    void decrease(double amount);
    double getAvailable() const;
    bool isDepleted() const;
    double getValue() const;
    Product* getProduct() const;
    void moveTo(Bin* newBin);
    double getWeight() const;
    Id getId() const;

private:
    Id itemId;
    Product* product;
    Batch* batch;
    Bin* bin;
    double quantity;
    double reservedQuantity;
    double unitCost;
    ItemStatus status;
    Date receivedDate;
};

}  // namespace warehouse

#endif  // WAREHOUSE_INVENTORY_ITEM_H
