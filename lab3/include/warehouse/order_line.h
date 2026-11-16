#ifndef WAREHOUSE_ORDER_LINE_H
#define WAREHOUSE_ORDER_LINE_H

#include "warehouse/common/types.h"

namespace warehouse {

class WarehouseOrder;
class Product;

class OrderLine {
public:
    OrderLine();

    void ship(double amount);
    void cancel();
    double getRemaining() const;
    bool isFullyShipped() const;
    double getSum() const;
    Product* getProduct() const;
    double getQuantity() const;

private:
    Id lineId;
    WarehouseOrder* order;
    Product* product;
    double quantity;
    double shippedQuantity;
    double unitPrice;
    OrderLineStatus status;
};

}  // namespace warehouse

#endif  // WAREHOUSE_ORDER_LINE_H
