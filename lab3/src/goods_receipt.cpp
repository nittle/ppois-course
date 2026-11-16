#include "warehouse/goods_receipt.h"

#include "warehouse/receipt_line.h"

#include "warehouse/exceptions.h"

namespace warehouse {

GoodsReceipt::GoodsReceipt()
    : receiptId(),
      number(),
      supplier(),
      purchaseOrder(),
      lines(),
      status(),
      arrivedDate(),
      dock(),
      inspector()
{}

void GoodsReceipt::start() {
    if (status != ReceiptStatus::Expected) {
        throw InvalidOrderException("Goods receipt " + number + " has already been started");
    }
    if (lines.empty()) {
        throw InvalidOrderException("Cannot start goods receipt " + number + " with no lines");
    }
    status = ReceiptStatus::Inspecting;
}

void GoodsReceipt::complete() {
    if (status != ReceiptStatus::Inspecting) {
        throw InvalidOrderException("Goods receipt " + number + " is not being inspected");
    }
    for (const ReceiptLine* line : lines) {
        if (line != nullptr && line->hasDamage()) {
            throw QualityInspectionFailedException(
                "Cannot complete goods receipt " + number + ": damaged goods detected");
        }
    }
    status = ReceiptStatus::Completed;
}

void GoodsReceipt::addLine(ReceiptLine* line) {
    if (line == nullptr) {
        throw InvalidOrderException("Cannot add a null line to goods receipt " + number);
    }
    if (status == ReceiptStatus::Accepted || status == ReceiptStatus::Rejected || status == ReceiptStatus::Completed) {
        throw InvalidOrderException("Cannot add lines to a finished goods receipt " + number);
    }
    lines.push_back(line);
}

void GoodsReceipt::reject() {
    if (status == ReceiptStatus::Completed) {
        throw InvalidOrderException("Completed goods receipt " + number + " cannot be rejected");
    }
    if (status == ReceiptStatus::Rejected) {
        throw InvalidOrderException("Goods receipt " + number + " is already rejected");
    }
    status = ReceiptStatus::Rejected;
}

double GoodsReceipt::getReceivedQuantity() const {
    double total = 0.0;
    for (const ReceiptLine* line : lines) {
        if (line == nullptr) {
            continue;
        }
        total += line->getReceivedQuantity();
    }
    return total;
}

bool GoodsReceipt::isFinished() const {
    return status == ReceiptStatus::Completed || status == ReceiptStatus::Rejected;
}

void GoodsReceipt::setSupplier(Supplier* newSupplier) {
    supplier = newSupplier;
}

void GoodsReceipt::setPurchaseOrder(PurchaseOrder* newPurchaseOrder) {
    purchaseOrder = newPurchaseOrder;
}

}  // namespace warehouse
