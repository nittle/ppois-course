#include "warehouse/shipment_line.h"

#include "warehouse/exceptions.h"

namespace warehouse {

ShipmentLine::ShipmentLine()
    : lineId(),
      shipment(),
      product(),
      quantity(),
      pickedQuantity(),
      packed()
{}

void ShipmentLine::pick(double amount) {
    if (amount <= 0.0) {
        throw InvalidShipmentException("Picked amount must be positive");
    }
    if (amount > getRemaining()) {
        throw InvalidShipmentException("Picked amount exceeds the remaining quantity of the line");
    }
    pickedQuantity += amount;
}

void ShipmentLine::pack() {
    if (!isPicked()) {
        throw InvalidShipmentException("Cannot pack a line that is not fully picked");
    }
    packed = true;
}

void ShipmentLine::cancel() {
    if (packed) {
        throw InvalidShipmentException("Packed line cannot be cancelled");
    }
    pickedQuantity = 0.0;
    packed = false;
}

double ShipmentLine::getRemaining() const {
    double rest = quantity - pickedQuantity;
    return rest > 0.0 ? rest : 0.0;
}

bool ShipmentLine::isPicked() const {
    return pickedQuantity >= quantity;
}

Product* ShipmentLine::getProduct() const {
    return product;
}

double ShipmentLine::getQuantity() const {
    return quantity;
}

}  // namespace warehouse
