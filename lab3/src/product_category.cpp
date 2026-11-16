#include "warehouse/product_category.h"

#include "warehouse/exceptions.h"

namespace warehouse {

ProductCategory::ProductCategory()
    : categoryId(),
      name(),
      parent(),
      children(),
      hazardClass()
{}

void ProductCategory::addSubcategory(ProductCategory* child) {
    if (child == nullptr) {
        throw WarehouseException("Cannot add a null subcategory to category #" + std::to_string(categoryId));
    }
    for (ProductCategory* existing : children) {
        if (existing == child) {
            return;  // подкатегория уже добавлена — повторно не регистрируем
        }
    }
    if (child->contains(this)) {
        throw WarehouseException("Circular category hierarchy: this category is already inside the child subtree");
    }
    for (ProductCategory* ancestor = this; ancestor != nullptr; ancestor = ancestor->parent) {
        if (ancestor == child) {
            throw WarehouseException("Circular category hierarchy: a category cannot become a subcategory of itself");
        }
    }
    children.push_back(child);
    child->parent = this;
}

bool ProductCategory::isHazardous() const {
    return hazardClass != HazardClass::None;
}

std::string ProductCategory::getPath() const {
    if (parent == nullptr) {
        return name;
    }
    return parent->getPath() + "/" + name;
}

bool ProductCategory::hasChildren() const {
    return !children.empty();
}

bool ProductCategory::contains(const ProductCategory* child) const {
    if (child == nullptr) {
        return false;
    }
    for (const ProductCategory* existing : children) {
        if (existing == child) {
            return true;
        }
        if (existing != nullptr && existing->contains(child)) {
            return true;
        }
    }
    return false;
}

}  // namespace warehouse
