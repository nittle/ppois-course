#ifndef WAREHOUSE_INVENTORY_SERVICE_H
#define WAREHOUSE_INVENTORY_SERVICE_H

#include <vector>

#include "warehouse/common/types.h"

namespace warehouse {

class InventoryItem;
class StockLedger;
class PriceList;
class Product;

class InventoryService {
public:
    InventoryService();

    void addItem(InventoryItem* item);
    InventoryItem* findItem(Id itemId) const;
    double getTotalValue() const;
    void reserveStock(Product* product, double amount);
    void releaseStock(Product* product, double amount);
    void removeItem(InventoryItem* item);

private:
    Id serviceId;
    std::vector<InventoryItem*> items;
    StockLedger* ledger;
    PriceList* prices;
};

}  // namespace warehouse

#endif  // WAREHOUSE_INVENTORY_SERVICE_H
