#include "warehouse/stock_ledger.h"

#include <iomanip>
#include <sstream>

#include "warehouse/exceptions.h"
#include "warehouse/inventory_item.h"
#include "warehouse/product.h"
#include "warehouse/stock_movement.h"

namespace warehouse {

namespace {

// Момент движения берётся напрямую из StockMovement::getTimestamp(),
// границы периода включительно.
bool belongsToPeriod(const StockMovement* movement, const Date& from, const Date& to) {
    const Date when = movement->getTimestamp();
    return !(when < from) && !(to < when);
}

}  // namespace

StockLedger::StockLedger()
    : ledgerId(),
      entries(),
      title()
{}

void StockLedger::append(StockMovement* movement) {
    if (movement == nullptr) {
        throw WarehouseException("Cannot append a null movement to ledger '" + title + "'");
    }
    entries.push_back(movement);
}

int StockLedger::countEntries() const {
    return static_cast<int>(entries.size());
}

double StockLedger::getBalance(Product* product) const {
    if (product == nullptr) {
        return 0.0;
    }
    double balance = 0.0;
    for (const StockMovement* movement : entries) {
        if (movement == nullptr || movement->getItem() == nullptr) {
            continue;
        }
        if (movement->getItem()->getProduct() != product) {
            continue;
        }
        if (movement->isIncoming()) {
            balance += movement->getQuantity();
        } else if (movement->isOutgoing()) {
            balance -= movement->getQuantity();
        }
    }
    return balance;
}

std::vector<StockMovement*> StockLedger::getPeriodEntries(const Date& from, const Date& to) const {
    std::vector<StockMovement*> result;
    if (to < from) {
        return result;  // вырожденный период
    }
    for (StockMovement* movement : entries) {
        if (movement != nullptr && belongsToPeriod(movement, from, to)) {
            result.push_back(movement);
        }
    }
    return result;
}

std::string StockLedger::summarize() const {
    double incoming = 0.0;
    double outgoing = 0.0;
    for (const StockMovement* movement : entries) {
        if (movement == nullptr) {
            continue;
        }
        if (movement->isIncoming()) {
            incoming += movement->getQuantity();
        } else if (movement->isOutgoing()) {
            outgoing += movement->getQuantity();
        }
    }
    std::ostringstream out;
    out << "Ledger '" << title << "' #" << ledgerId;
    out << ": " << countEntries() << " entries";
    out << ", received " << std::fixed << std::setprecision(2) << incoming;
    out << ", shipped " << outgoing;
    out << ", balance " << (incoming - outgoing);
    return out.str();
}

}  // namespace warehouse
