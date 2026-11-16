#ifndef WAREHOUSE_PALLET_H
#define WAREHOUSE_PALLET_H

#include <string>
#include <vector>

#include "warehouse/common/types.h"

namespace warehouse {

class InventoryItem;
class Product;

class Pallet {
public:
    Pallet();

    void load(InventoryItem* item);
    void unload(InventoryItem* item);
    double getFreeWeight() const;
    bool isFull() const;
    bool containsProduct(Product* product) const;

private:
    Id palletId;
    std::string code;
    double maxWeightKg;
    std::vector<InventoryItem*> items;
    double currentWeightKg;
    PalletFormat format;
};

}  // namespace warehouse

#endif  // WAREHOUSE_PALLET_H
