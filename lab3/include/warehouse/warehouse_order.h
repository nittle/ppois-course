#ifndef WAREHOUSE_WAREHOUSE_ORDER_H
#define WAREHOUSE_WAREHOUSE_ORDER_H

#include <string>
#include <vector>

#include "warehouse/common/types.h"

namespace warehouse {

class Customer;
class OrderLine;

class WarehouseOrder {
public:
    WarehouseOrder();

    void addLine(OrderLine* line);
    void removeOrderLine(OrderLine* line);
    void confirm();
    void cancel();
    double getTotalWeight() const;
    double calculateTotal() const;
    bool isReady() const;
    void changePriority(TaskPriority newPriority);
    void setCustomer(Customer* customer);

private:
    Id orderId;
    std::string number;
    OrderType orderType;
    Customer* customer;
    std::vector<OrderLine*> lines;
    OrderStatus status;
    Date createdAt;
    TaskPriority priority;
    Date dueDate;
};

}  // namespace warehouse

#endif  // WAREHOUSE_WAREHOUSE_ORDER_H
