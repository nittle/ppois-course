#ifndef WAREHOUSE_SUPPLIER_H
#define WAREHOUSE_SUPPLIER_H

#include <string>
#include <vector>

#include "warehouse/common/types.h"

namespace warehouse {

class Address;
class PurchaseOrder;

class Supplier {
public:
    Supplier();

    void rate(double newRating);
    int getLeadTime() const;
    bool isReliable() const;
    void addOrder(PurchaseOrder* order);
    std::string getSummary() const;

private:
    Id supplierId;
    std::string name;
    Address* address;
    std::string phone;
    double rating;
    int leadTimeDays;
    int contractsCount;
    std::vector<PurchaseOrder*> orders;
};

}  // namespace warehouse

#endif  // WAREHOUSE_SUPPLIER_H
