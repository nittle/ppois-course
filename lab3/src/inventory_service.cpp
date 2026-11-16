#include "warehouse/inventory_service.h"

#include "warehouse/inventory_item.h"

#include "warehouse/exceptions.h"

namespace warehouse {

InventoryService::InventoryService()
    : serviceId(),
      items(),
      ledger(),
      prices()
{}

void InventoryService::addItem(InventoryItem* item) {
    if (item == nullptr) {
        return;  // null-позиция не добавляется
    }
    items.push_back(item);
}

InventoryItem* InventoryService::findItem(Id itemId) const {
    for (InventoryItem* item : items) {
        if (item == nullptr) {
            continue;
        }
        if (item->getId() == itemId) {
            return item;
        }
    }
    return nullptr;
}

double InventoryService::getTotalValue() const {
    double total = 0.0;
    for (InventoryItem* item : items) {
        if (item == nullptr) {
            continue;
        }
        total += item->getValue();
    }
    return total;
}

void InventoryService::reserveStock(Product* product, double amount) {
    if (product == nullptr) {
        throw ProductNotFoundException("Cannot reserve stock of a null product");
    }
    bool itemFound = false;
    // Резервирование распределяется по всем позициям товара: пока одна
    // позиция не хватает, пробуется следующая; исключение InsufficientStock
    // из InventoryItem::reserve пробрасывается, если не хватает везде.
    for (InventoryItem* item : items) {
        if (item == nullptr || item->getProduct() != product) {
            continue;
        }
        itemFound = true;
        try {
            item->reserve(amount);
            return;
        } catch (const InsufficientStockException&) {
            continue;
        }
    }
    if (!itemFound) {
        throw ProductNotFoundException("No inventory item holds the requested product");
    }
    throw InsufficientStockException("Insufficient stock of the requested product");
}

void InventoryService::releaseStock(Product* product, double amount) {
    if (product == nullptr) {
        throw ProductNotFoundException("Cannot release stock of a null product");
    }
    for (InventoryItem* item : items) {
        if (item == nullptr || item->getProduct() != product) {
            continue;
        }
        item->release(amount);
        return;
    }
    throw ProductNotFoundException("No inventory item holds the requested product");
}

void InventoryService::removeItem(InventoryItem* item) {
    if (item == nullptr) {
        return;
    }
    for (auto it = items.begin(); it != items.end(); ++it) {
        if (*it == item) {
            items.erase(it);
            return;
        }
    }
}

}  // namespace warehouse
