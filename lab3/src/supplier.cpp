#include "warehouse/supplier.h"

#include "warehouse/address.h"

#include "warehouse/exceptions.h"

namespace warehouse {

Supplier::Supplier()
    : supplierId(),
      name(),
      address(),
      phone(),
      rating(),
      leadTimeDays(),
      contractsCount(),
      orders()
{}

void Supplier::rate(double newRating) {
    if (newRating < 0.0 || newRating > 5.0) {
        throw InvalidProductDataException("Supplier rating must be in the range 0..5");
    }
    rating = newRating;
}

int Supplier::getLeadTime() const {
    return leadTimeDays;
}

bool Supplier::isReliable() const {
    return rating >= 4.0 && leadTimeDays <= 14;
}

void Supplier::addOrder(PurchaseOrder* order) {
    if (order == nullptr) {
        return;  // null-заказ поставщику не добавляется
    }
    orders.push_back(order);
}

std::string Supplier::getSummary() const {
    std::string summary = name;
    summary += " (rating: " + std::to_string(rating);
    if (address != nullptr) {
        summary += ", address: " + address->format();
    }
    summary += ")";
    return summary;
}

}  // namespace warehouse
