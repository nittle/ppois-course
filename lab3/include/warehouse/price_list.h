#ifndef WAREHOUSE_PRICE_LIST_H
#define WAREHOUSE_PRICE_LIST_H

#include <string>
#include <utility>
#include <vector>

#include "warehouse/common/types.h"

namespace warehouse {

class Product;

class PriceList {
public:
    PriceList();

    double getPrice(Product* product) const;
    void updatePrice(Product* product, double price);
    void applyDiscount(double percent);
    double calculateCost(Product* product, double quantity) const;

private:
    Id priceListId;
    std::string currency;
    Date updatedAt;
    double discountPercent;
    std::vector<std::pair<Product*, double>> entries;
};

}  // namespace warehouse

#endif  // WAREHOUSE_PRICE_LIST_H
