#include "warehouse/purchase_order.h"

#include "warehouse/purchase_line.h"

#include "warehouse/exceptions.h"

namespace warehouse {

PurchaseOrder::PurchaseOrder()
    : purchaseId(),
      number(),
      supplier(),
      lines(),
      expectedDate(),
      status(),
      warehouse()
{}

void PurchaseOrder::addLine(PurchaseLine* line) {
    if (line == nullptr) {
        throw InvalidOrderException("Cannot add a null line to purchase order " + number);
    }
    if (status == PurchaseStatus::Received || status == PurchaseStatus::Cancelled) {
        throw InvalidOrderException("Cannot add lines to a closed purchase order " + number);
    }
    lines.push_back(line);
}

void PurchaseOrder::confirm() {
    if (status == PurchaseStatus::Cancelled || status == PurchaseStatus::Received) {
        throw InvalidOrderException("Cancelled or received purchase order " + number + " cannot be confirmed");
    }
    if (lines.empty()) {
        throw InvalidOrderException("Cannot confirm purchase order " + number + " with no lines");
    }
    status = PurchaseStatus::Sent;
}

void PurchaseOrder::cancel() {
    if (status == PurchaseStatus::Received) {
        throw InvalidOrderException("Received purchase order " + number + " cannot be cancelled");
    }
    if (status == PurchaseStatus::Cancelled) {
        throw InvalidOrderException("Purchase order " + number + " is already cancelled");
    }
    status = PurchaseStatus::Cancelled;
}

double PurchaseOrder::getCost() const {
    double cost = 0.0;
    for (const PurchaseLine* line : lines) {
        if (line == nullptr) {
            continue;
        }
        cost += line->getSum();
    }
    return cost;
}

bool PurchaseOrder::isOpen() const {
    return status == PurchaseStatus::Draft || status == PurchaseStatus::Sent || status == PurchaseStatus::PartiallyReceived;
}

void PurchaseOrder::receiveAll() {
    if (status == PurchaseStatus::Cancelled) {
        throw InvalidOrderException("Cancelled purchase order " + number + " cannot receive goods");
    }
    if (status == PurchaseStatus::Received) {
        throw InvalidOrderException("Purchase order " + number + " is already fully received");
    }
    if (lines.empty()) {
        throw InvalidOrderException("Nothing to receive: purchase order " + number + " has no lines");
    }
    for (PurchaseLine* line : lines) {
        if (line == nullptr) {
            continue;
        }
        line->receive(line->getRemaining());
    }
    bool allComplete = true;
    for (const PurchaseLine* line : lines) {
        if (line != nullptr && !line->isComplete()) {
            allComplete = false;
            break;
        }
    }
    status = allComplete ? PurchaseStatus::Received : PurchaseStatus::PartiallyReceived;
}

}  // namespace warehouse
