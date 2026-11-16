#ifndef WAREHOUSE_STOCK_LEDGER_H
#define WAREHOUSE_STOCK_LEDGER_H

#include <string>
#include <vector>

#include "warehouse/common/types.h"

namespace warehouse {

class StockMovement;
class Product;

class StockLedger {
public:
    StockLedger();

    void append(StockMovement* movement);
    int countEntries() const;
    double getBalance(Product* product) const;
    std::vector<StockMovement*> getPeriodEntries(const Date& from, const Date& to) const;
    std::string summarize() const;

private:
    Id ledgerId;
    std::vector<StockMovement*> entries;
    std::string title;
};

}  // namespace warehouse

#endif  // WAREHOUSE_STOCK_LEDGER_H
