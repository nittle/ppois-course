#ifndef WAREHOUSE_RETURN_ORDER_H
#define WAREHOUSE_RETURN_ORDER_H

#include <string>
#include <vector>

#include "warehouse/common/types.h"

namespace warehouse {

class Customer;
class ReturnLine;

class ReturnOrder {
public:
    ReturnOrder();

    void addLine(ReturnLine* line);
    void approve();
    void reject();
    void restock();
    double calculateRefund();

private:
    Id returnId;
    std::string number;
    Customer* customer;
    std::string reason;
    std::vector<ReturnLine*> lines;
    ReturnStatus status;
    double refundAmount;
};

}  // namespace warehouse

#endif  // WAREHOUSE_RETURN_ORDER_H
