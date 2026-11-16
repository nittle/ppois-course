#ifndef WAREHOUSE_PRODUCT_H
#define WAREHOUSE_PRODUCT_H

#include <string>

#include "warehouse/common/types.h"

namespace warehouse {

class ProductCategory;
class UnitOfMeasure;
class Barcode;

class Product {
public:
    Product();

    bool matchesBarcode(const std::string& value) const;
    bool hasSerial() const;
    bool isValidSku() const;
    void changeCategory(ProductCategory* newCategory);
    bool isPerishable() const;
    std::string describe() const;
    double getWeightKg() const;

private:
    Id productId;
    std::string sku;
    std::string name;
    ProductCategory* category;
    UnitOfMeasure* unit;
    Barcode* barcode;
    double weightKg;
    double volumeM3;
    int shelfLifeDays;
    bool requiresSerial;
};

}  // namespace warehouse

#endif  // WAREHOUSE_PRODUCT_H
