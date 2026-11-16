#include "warehouse/purchase_line.h"

#include "warehouse/exceptions.h"

namespace warehouse {

PurchaseLine::PurchaseLine()
    : lineId(),
      purchaseOrder(),
      product(),
      orderedQuantity(),
      receivedQuantity(),
      unitPrice()
{}

void PurchaseLine::receive(double amount) {
    if (amount <= 0.0) {
        throw InvalidOrderException("Received amount must be positive");
    }
    if (receivedQuantity + amount > orderedQuantity) {
        throw InvalidOrderException("Received amount exceeds the ordered quantity of the line");
    }
    receivedQuantity += amount;
}

double PurchaseLine::getRemaining() const {
    double rest = orderedQuantity - receivedQuantity;
    return rest > 0.0 ? rest : 0.0;
}

bool PurchaseLine::isComplete() const {
    return receivedQuantity >= orderedQuantity;
}

double PurchaseLine::getSum() const {
    // Стоимость позиции закупки считается по заказанному количеству.
    return orderedQuantity * unitPrice;
}

}  // namespace warehouse
