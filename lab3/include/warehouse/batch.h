#ifndef WAREHOUSE_BATCH_H
#define WAREHOUSE_BATCH_H

#include <string>

#include "warehouse/common/types.h"

namespace warehouse {

class Product;

class Batch {
public:
    Batch();

    bool isExpired(const Date& today) const;
    int daysToExpiry(const Date& today) const;
    void take(double amount);
    void merge(const Batch& other);
    bool isPerishable() const;
    double getRemaining() const;

private:
    Id batchId;
    Product* product;
    std::string supplierLot;
    Date productionDate;
    Date expirationDate;
    double quantity;
    std::string traceCode;
};

}  // namespace warehouse

#endif  // WAREHOUSE_BATCH_H
