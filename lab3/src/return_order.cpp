#include "warehouse/return_order.h"

#include "warehouse/return_line.h"

#include "warehouse/exceptions.h"

namespace warehouse {

ReturnOrder::ReturnOrder()
    : returnId(),
      number(),
      customer(),
      reason(),
      lines(),
      status(),
      refundAmount()
{}

void ReturnOrder::addLine(ReturnLine* line) {
    if (line == nullptr) {
        throw InvalidOrderException("Cannot add a null line to return order " + number);
    }
    if (status != ReturnStatus::Requested) {
        throw InvalidOrderException("Lines can only be added to a REQUESTED return order " + number);
    }
    lines.push_back(line);
}

void ReturnOrder::approve() {
    if (status != ReturnStatus::Requested) {
        throw InvalidOrderException("Only a REQUESTED return order can be approved");
    }
    if (lines.empty()) {
        throw InvalidOrderException("Cannot approve return order " + number + " with no lines");
    }
    status = ReturnStatus::Approved;
}

void ReturnOrder::reject() {
    if (status == ReturnStatus::Restocked) {
        throw InvalidOrderException("Restocked return order " + number + " cannot be rejected");
    }
    if (status == ReturnStatus::Rejected) {
        throw InvalidOrderException("Return order " + number + " is already rejected");
    }
    status = ReturnStatus::Rejected;
}

void ReturnOrder::restock() {
    if (status != ReturnStatus::Approved && status != ReturnStatus::Inspected) {
        throw InvalidOrderException("Return order " + number + " must be approved before restocking");
    }
    // В продажу возвращаются только пригодные строки; непригодные
    // пропускаются (их судьба — списание через ReturnLine::writeOff).
    for (ReturnLine* line : lines) {
        if (line == nullptr || !line->isRestockable()) {
            continue;
        }
        line->restock();
    }
    status = ReturnStatus::Restocked;
}

double ReturnOrder::calculateRefund() {
    double total = 0.0;
    for (const ReturnLine* line : lines) {
        if (line == nullptr) {
            continue;
        }
        total += line->getSum();
    }
    refundAmount = total;
    return refundAmount;
}

}  // namespace warehouse
