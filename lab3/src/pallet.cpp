#include "warehouse/pallet.h"

#include "warehouse/exceptions.h"
#include "warehouse/inventory_item.h"

namespace warehouse {

Pallet::Pallet()
    : palletId(),
      code(),
      maxWeightKg(1000.0),
      items(),
      currentWeightKg(),
      format()
{}

void Pallet::load(InventoryItem* item) {
    if (item == nullptr) {
        throw WarehouseException("Cannot load a null item onto pallet #" + std::to_string(palletId));
    }
    for (InventoryItem* existing : items) {
        if (existing == item) {
            return;  // позиция уже на поддоне — повторно не добавляем
        }
    }
    const double weight = item->getWeight();
    if (currentWeightKg + weight > maxWeightKg) {
        throw OverCapacityException("Pallet #" + std::to_string(palletId) + " cannot hold " +
                                    std::to_string(weight) + " kg more: only " +
                                    std::to_string(maxWeightKg - currentWeightKg) + " kg free");
    }
    items.push_back(item);
    currentWeightKg += weight;
}

void Pallet::unload(InventoryItem* item) {
    if (item == nullptr) {
        return;
    }
    for (auto it = items.begin(); it != items.end(); ++it) {
        if (*it == item) {
            currentWeightKg -= item->getWeight();
            if (currentWeightKg < 0.0) {
                currentWeightKg = 0.0;
            }
            items.erase(it);
            return;
        }
    }
    // Позиции не было на поддоне — снимать нечего.
}

double Pallet::getFreeWeight() const {
    return maxWeightKg - currentWeightKg;
}

bool Pallet::isFull() const {
    return currentWeightKg >= maxWeightKg;
}

bool Pallet::containsProduct(Product* product) const {
    if (product == nullptr) {
        return false;
    }
    for (const InventoryItem* item : items) {
        if (item != nullptr && item->getProduct() == product) {
            return true;
        }
    }
    return false;
}

}  // namespace warehouse
