#include "warehouse/order_line.h"

#include "warehouse/exceptions.h"

namespace warehouse {

OrderLine::OrderLine()
    : lineId(),
      order(),
      product(),
      quantity(),
      shippedQuantity(),
      unitPrice(),
      status()
{}

void OrderLine::ship(double amount) {
    if (amount <= 0.0) {
        throw InvalidShipmentException("Shipment amount must be positive");
    }
    if (amount > getRemaining()) {
        throw InvalidShipmentException("Shipment amount exceeds the remaining quantity of the line");
    }
    shippedQuantity += amount;
    status = isFullyShipped() ? OrderLineStatus::Done : OrderLineStatus::Picking;
}

void OrderLine::cancel() {
    if (status == OrderLineStatus::Cancelled) {
        throw InvalidOrderException("Order line is already cancelled");
    }
    if (isFullyShipped()) {
        throw InvalidOrderException("Fully shipped order line cannot be cancelled");
    }
    status = OrderLineStatus::Cancelled;
}

double OrderLine::getRemaining() const {
    double rest = quantity - shippedQuantity;
    return rest > 0.0 ? rest : 0.0;
}

bool OrderLine::isFullyShipped() const {
    return shippedQuantity >= quantity;
}

double OrderLine::getSum() const {
    return quantity * unitPrice;
}

Product* OrderLine::getProduct() const {
    return product;
}

double OrderLine::getQuantity() const {
    return quantity;
}

}  // namespace warehouse
