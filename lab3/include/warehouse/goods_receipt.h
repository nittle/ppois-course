#ifndef WAREHOUSE_GOODS_RECEIPT_H
#define WAREHOUSE_GOODS_RECEIPT_H

#include <string>
#include <vector>

#include "warehouse/common/types.h"

namespace warehouse {

class Supplier;
class PurchaseOrder;
class ReceiptLine;
class Dock;
class Employee;

class GoodsReceipt {
public:
    GoodsReceipt();

    void start();
    void complete();
    void addLine(ReceiptLine* line);
    void reject();
    double getReceivedQuantity() const;
    bool isFinished() const;
    void setSupplier(Supplier* supplier);
    void setPurchaseOrder(PurchaseOrder* purchaseOrder);

private:
    Id receiptId;
    std::string number;
    Supplier* supplier;
    PurchaseOrder* purchaseOrder;
    std::vector<ReceiptLine*> lines;
    ReceiptStatus status;
    Date arrivedDate;
    Dock* dock;
    Employee* inspector;
};

}  // namespace warehouse

#endif  // WAREHOUSE_GOODS_RECEIPT_H
