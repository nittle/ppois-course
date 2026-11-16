#ifndef WAREHOUSE_RETURN_LINE_H
#define WAREHOUSE_RETURN_LINE_H

#include "warehouse/common/types.h"

namespace warehouse {

class ReturnOrder;
class Product;

class ReturnLine {
public:
    ReturnLine();

    void inspect(ReturnCondition newCondition);
    void restock();
    void writeOff();
    bool isRestockable() const;
    double getSum() const;

private:
    Id lineId;
    ReturnOrder* returnOrder;
    Product* product;
    double quantity;
    double unitPrice;
    ReturnCondition condition;
    bool restocked;
};

}  // namespace warehouse

#endif  // WAREHOUSE_RETURN_LINE_H
