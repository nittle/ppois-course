#include "warehouse/receipt_line.h"

#include "warehouse/exceptions.h"

namespace warehouse {

ReceiptLine::ReceiptLine()
    : lineId(),
      receipt(),
      product(),
      expectedQuantity(),
      receivedQuantity(),
      damagedQuantity(),
      batch()
{}

void ReceiptLine::accept(double amount) {
    if (amount <= 0.0) {
        throw InvalidProductDataException("Accepted amount must be positive");
    }
    if (receivedQuantity + amount > expectedQuantity) {
        throw InvalidProductDataException("Accepted amount exceeds the expected quantity of the line");
    }
    receivedQuantity += amount;
}

void ReceiptLine::reject(double amount) {
    if (amount <= 0.0) {
        throw InvalidProductDataException("Rejected amount must be positive");
    }
    // Повреждённый товар физически поступил на склад, поэтому он
    // учитывается и как полученный, и как повреждённый.
    receivedQuantity += amount;
    damagedQuantity += amount;
}

double ReceiptLine::getDelta() const {
    return receivedQuantity - expectedQuantity;
}

bool ReceiptLine::isMatch() const {
    return getDelta() == 0.0;
}

bool ReceiptLine::hasDamage() const {
    return damagedQuantity > 0.0;
}

double ReceiptLine::getReceivedQuantity() const {
    return receivedQuantity;
}

}  // namespace warehouse
