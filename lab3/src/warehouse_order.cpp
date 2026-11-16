#include "warehouse/warehouse_order.h"

#include "warehouse/order_line.h"
#include "warehouse/product.h"

#include "warehouse/exceptions.h"

namespace warehouse {

WarehouseOrder::WarehouseOrder()
    : orderId(),
      number(),
      orderType(),
      customer(),
      lines(),
      status(),
      createdAt(),
      priority(),
      dueDate()
{}

void WarehouseOrder::addLine(OrderLine* line) {
    if (line == nullptr) {
        throw InvalidOrderException("Cannot add a null line to order " + number);
    }
    if (status == OrderStatus::Shipped || status == OrderStatus::Closed || status == OrderStatus::Cancelled) {
        throw InvalidOrderException("Cannot add lines to a finished order " + number);
    }
    lines.push_back(line);
}

void WarehouseOrder::removeOrderLine(OrderLine* line) {
    if (line == nullptr) {
        throw InvalidOrderException("Cannot remove a null line from order " + number);
    }
    for (auto it = lines.begin(); it != lines.end(); ++it) {
        if (*it == line) {
            lines.erase(it);
            return;
        }
    }
    throw OrderNotFoundException("Line not found in order " + number);
}

void WarehouseOrder::confirm() {
    if (status != OrderStatus::New) {
        throw InvalidOrderException("Only a NEW order can be confirmed, current status is not New");
    }
    if (customer == nullptr) {
        throw InvalidOrderException("Cannot confirm order " + number + " without a customer");
    }
    if (lines.empty()) {
        throw InvalidOrderException("Cannot confirm order " + number + " with no lines");
    }
    status = OrderStatus::Confirmed;
}

void WarehouseOrder::cancel() {
    if (status == OrderStatus::Cancelled) {
        throw InvalidOrderException("Order " + number + " is already cancelled");
    }
    if (status == OrderStatus::Shipped || status == OrderStatus::Closed) {
        throw InvalidOrderException("Shipped or closed order " + number + " cannot be cancelled");
    }
    for (OrderLine* line : lines) {
        if (line != nullptr) {
            line->cancel();
        }
    }
    status = OrderStatus::Cancelled;
}

double WarehouseOrder::getTotalWeight() const {
    double total = 0.0;
    for (const OrderLine* line : lines) {
        if (line == nullptr || line->getProduct() == nullptr) {
            continue;
        }
        total += line->getProduct()->getWeightKg() * line->getQuantity();
    }
    return total;
}

double WarehouseOrder::calculateTotal() const {
    double total = 0.0;
    for (const OrderLine* line : lines) {
        if (line == nullptr) {
            continue;
        }
        total += line->getSum();
    }
    return total;
}

bool WarehouseOrder::isReady() const {
    if (lines.empty()) {
        return false;
    }
    for (const OrderLine* line : lines) {
        if (line == nullptr || !line->isFullyShipped()) {
            return false;
        }
    }
    return true;
}

void WarehouseOrder::changePriority(TaskPriority newPriority) {
    priority = newPriority;
}

void WarehouseOrder::setCustomer(Customer* newCustomer) {
    customer = newCustomer;
}

}  // namespace warehouse
