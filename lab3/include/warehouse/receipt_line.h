#ifndef WAREHOUSE_RECEIPT_LINE_H
#define WAREHOUSE_RECEIPT_LINE_H

#include "warehouse/common/types.h"

namespace warehouse {

class GoodsReceipt;
class Product;
class Batch;

class ReceiptLine {
public:
    ReceiptLine();

    void accept(double amount);
    void reject(double amount);
    double getDelta() const;
    bool isMatch() const;
    bool hasDamage() const;
    double getReceivedQuantity() const;

private:
    Id lineId;
    GoodsReceipt* receipt;
    Product* product;
    double expectedQuantity;
    double receivedQuantity;
    double damagedQuantity;
    Batch* batch;
};

}  // namespace warehouse

#endif  // WAREHOUSE_RECEIPT_LINE_H
