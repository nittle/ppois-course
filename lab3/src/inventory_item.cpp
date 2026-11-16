#include "warehouse/inventory_item.h"

#include "warehouse/exceptions.h"
#include "warehouse/product.h"

namespace warehouse {

InventoryItem::InventoryItem()
    : itemId(),
      product(),
      batch(),
      bin(),
      quantity(),
      reservedQuantity(),
      unitCost(),
      status(),
      receivedDate()
{}

void InventoryItem::reserve(double amount) {
    if (amount <= 0.0) {
        throw InsufficientStockException("Amount to reserve must be positive");
    }
    const double available = getAvailable();
    if (amount > available) {
        throw InsufficientStockException("Cannot reserve " + std::to_string(amount) +
                                         " of item #" + std::to_string(itemId) + ": only " +
                                         std::to_string(available) + " available");
    }
    reservedQuantity += amount;  // не уводит reservedQuantity вправо от quantity
}

void InventoryItem::release(double amount) {
    if (amount <= 0.0) {
        throw InsufficientStockException("Amount to release must be positive");
    }
    if (amount > reservedQuantity) {
        throw InsufficientStockException("Cannot release " + std::to_string(amount) +
                                         " of item #" + std::to_string(itemId) + ": only " +
                                         std::to_string(reservedQuantity) + " reserved");
    }
    reservedQuantity -= amount;  // не уводит reservedQuantity ниже нуля
}

void InventoryItem::increase(double amount) {
    if (amount <= 0.0) {
        throw InvalidProductDataException("Quantity increase must be positive");
    }
    quantity += amount;
    if (status == ItemStatus::Depleted) {
        status = ItemStatus::Available;
    }
}

void InventoryItem::decrease(double amount) {
    if (amount <= 0.0) {
        throw InsufficientStockException("Quantity decrease must be positive");
    }
    if (amount > quantity) {
        throw InsufficientStockException("Item #" + std::to_string(itemId) + " holds only " +
                                         std::to_string(quantity) + ", cannot remove " +
                                         std::to_string(amount));
    }
    quantity -= amount;
    if (reservedQuantity > quantity) {
        reservedQuantity = quantity;  // резерв не может превышать фактический остаток
    }
    if (quantity <= 0.0) {
        quantity = 0.0;
        status = ItemStatus::Depleted;
    }
}

double InventoryItem::getAvailable() const {
    return quantity - reservedQuantity;
}

bool InventoryItem::isDepleted() const {
    return quantity <= 0.0;
}

double InventoryItem::getValue() const {
    return quantity * unitCost;
}

Product* InventoryItem::getProduct() const {
    return product;
}

void InventoryItem::moveTo(Bin* newBin) {
    bin = newBin;  // nullptr допустим — позиция временно не привязана к ячейке
}

double InventoryItem::getWeight() const {
    return (product != nullptr) ? product->getWeightKg() * quantity : 0.0;
}

Id InventoryItem::getId() const {
    return itemId;
}

}  // namespace warehouse
