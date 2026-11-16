#ifndef WAREHOUSE_PURCHASE_ORDER_H
#define WAREHOUSE_PURCHASE_ORDER_H

#include <string>
#include <vector>

#include "warehouse/common/types.h"

namespace warehouse {

class Supplier;
class PurchaseLine;
class Warehouse;

class PurchaseOrder {
public:
    PurchaseOrder();

    void addLine(PurchaseLine* line);
    void confirm();
    void cancel();
    double getCost() const;
    bool isOpen() const;
    void receiveAll();

private:
    Id purchaseId;
    std::string number;
    Supplier* supplier;
    std::vector<PurchaseLine*> lines;
    Date expectedDate;
    PurchaseStatus status;
    Warehouse* warehouse;
};

}  // namespace warehouse

#endif  // WAREHOUSE_PURCHASE_ORDER_H
