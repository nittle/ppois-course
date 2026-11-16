#include "warehouse/price_list.h"

#include "warehouse/exceptions.h"

namespace warehouse {

PriceList::PriceList()
    : priceListId(),
      currency(),
      updatedAt(),
      discountPercent(),
      entries()
{}

double PriceList::getPrice(Product* product) const {
    if (product == nullptr) {
        throw ProductNotFoundException("Cannot look up a price for a null product");
    }
    for (const auto& entry : entries) {
        if (entry.first == product) {
            return entry.second;
        }
    }
    throw ProductNotFoundException("Product is not present in price list #" + std::to_string(priceListId));
}

void PriceList::updatePrice(Product* product, double price) {
    if (product == nullptr) {
        throw ProductNotFoundException("Cannot update a price for a null product");
    }
    if (price < 0.0) {
        throw InvalidProductDataException("Price cannot be negative, got " + std::to_string(price));
    }
    for (auto& entry : entries) {
        if (entry.first == product) {
            entry.second = price;
            return;
        }
    }
    entries.emplace_back(product, price);  // новая позиция заводится сразу с заданной ценой
}

void PriceList::applyDiscount(double percent) {
    if (percent < 0.0 || percent > 100.0) {
        throw InvalidProductDataException("Discount must be within 0..100 percent, got " +
                                          std::to_string(percent));
    }
    discountPercent = percent;
}

double PriceList::calculateCost(Product* product, double quantity) const {
    if (quantity < 0.0) {
        throw InvalidProductDataException("Quantity for cost calculation cannot be negative, got " +
                                          std::to_string(quantity));
    }
    const double price = getPrice(product);
    return price * quantity * (1.0 - discountPercent / 100.0);
}

}  // namespace warehouse
