#ifndef WAREHOUSE_CUSTOMER_H
#define WAREHOUSE_CUSTOMER_H

#include <string>

#include "warehouse/common/types.h"

namespace warehouse {

class Address;
class WarehouseOrder;

class Customer {
public:
    Customer();

    void addOrder(WarehouseOrder* order);
    void applyDiscount(double percent);
    bool isVip() const;
    void upgradeLevel();
    std::string getSummary() const;

private:
    Id customerId;
    std::string name;
    Address* address;
    std::string phone;
    int ordersCount;
    double discountPercent;
    CustomerLevel level;
};

}  // namespace warehouse

#endif  // WAREHOUSE_CUSTOMER_H
