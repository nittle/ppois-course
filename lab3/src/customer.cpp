#include "warehouse/customer.h"

#include "warehouse/address.h"

#include "warehouse/exceptions.h"

namespace warehouse {

Customer::Customer()
    : customerId(),
      name(),
      address(),
      phone(),
      ordersCount(),
      discountPercent(),
      level()
{}

void Customer::addOrder(WarehouseOrder* order) {
    if (order == nullptr) {
        return;  // null-заказ не учитывается
    }
    ++ordersCount;
    if (ordersCount >= 50) {
        level = CustomerLevel::Platinum;
    } else if (ordersCount >= 25) {
        level = CustomerLevel::Gold;
    } else if (ordersCount >= 10) {
        level = CustomerLevel::Silver;
    }
}

void Customer::applyDiscount(double percent) {
    if (percent < 0.0 || percent > 50.0) {
        throw InvalidProductDataException("Customer discount must be in the range 0..50");
    }
    discountPercent = percent;
}

bool Customer::isVip() const {
    return level == CustomerLevel::Gold || level == CustomerLevel::Platinum;
}

void Customer::upgradeLevel() {
    if (level == CustomerLevel::Regular) {
        level = CustomerLevel::Silver;
    } else if (level == CustomerLevel::Silver) {
        level = CustomerLevel::Gold;
    } else if (level == CustomerLevel::Gold) {
        level = CustomerLevel::Platinum;
    }
    // Platinum — максимальный уровень, повышение дальше невозможно
}

std::string Customer::getSummary() const {
    std::string levelText = level == CustomerLevel::Platinum   ? "Platinum"
                            : level == CustomerLevel::Gold     ? "Gold"
                            : level == CustomerLevel::Silver   ? "Silver"
                                                               : "Regular";
    std::string summary = name + " [" + levelText;
    summary += ", orders: " + std::to_string(ordersCount);
    summary += ", discount: " + std::to_string(discountPercent) + "%";
    if (address != nullptr) {
        summary += ", address: " + address->format();
    }
    summary += "]";
    return summary;
}

}  // namespace warehouse
