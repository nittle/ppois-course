#ifndef DEANOFFICE_ORDER_TYPE_H
#define DEANOFFICE_ORDER_TYPE_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class Order;

class OrderType {
public:
    OrderType();

    void apply(Order* order);
    std::string getTemplate();
    bool validate();
    std::string describe();

private:
    Id typeId;
    std::string name;
    std::string templateText;
    bool requiresDeanSignature;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_ORDER_TYPE_H
