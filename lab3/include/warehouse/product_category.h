#ifndef WAREHOUSE_PRODUCT_CATEGORY_H
#define WAREHOUSE_PRODUCT_CATEGORY_H

#include <string>
#include <vector>

#include "warehouse/common/types.h"

namespace warehouse {

class ProductCategory {
public:
    ProductCategory();

    void addSubcategory(ProductCategory* child);
    bool isHazardous() const;
    std::string getPath() const;
    bool hasChildren() const;
    bool contains(const ProductCategory* child) const;

private:
    Id categoryId;
    std::string name;
    ProductCategory* parent;
    std::vector<ProductCategory*> children;
    HazardClass hazardClass;
};

}  // namespace warehouse

#endif  // WAREHOUSE_PRODUCT_CATEGORY_H
