#include "deanoffice/order_type.h"
#include "deanoffice/order.h"

namespace deanoffice {

OrderType::OrderType()
    : typeId(),
      name(),
      templateText(),
      requiresDeanSignature()
{}

void OrderType::apply(Order* order) {
    (void)order;
}

std::string OrderType::getTemplate() {
    return {};
}

bool OrderType::validate() {
    return {};
}

std::string OrderType::describe() {
    return {};
}

}  // namespace deanoffice
