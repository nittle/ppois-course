#ifndef WAREHOUSE_PURCHASE_LINE_H
#define WAREHOUSE_PURCHASE_LINE_H

#include "warehouse/common/types.h"

namespace warehouse {

class PurchaseOrder;
class Product;

class PurchaseLine {
public:
    PurchaseLine();

    void receive(double amount);
    double getRemaining() const;
    bool isComplete() const;
    double getSum() const;

private:
    Id lineId;
    PurchaseOrder* purchaseOrder;
    Product* product;
    double orderedQuantity;
    double receivedQuantity;
    double unitPrice;
};

}  // namespace warehouse

#endif  // WAREHOUSE_PURCHASE_LINE_H
