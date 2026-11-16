#include "warehouse/product.h"

#include <iomanip>
#include <sstream>

#include "warehouse/barcode.h"
#include "warehouse/exceptions.h"

namespace warehouse {

namespace {

std::string formatNumber(double value) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << value;
    std::string text = out.str();
    while (text.size() > 1 && text.back() == '0') {
        text.pop_back();
    }
    if (!text.empty() && text.back() == '.') {
        text.pop_back();
    }
    return text;
}

}  // namespace

Product::Product()
    : productId(),
      sku(),
      name(),
      category(),
      unit(),
      barcode(),
      weightKg(),
      volumeM3(),
      shelfLifeDays(),
      requiresSerial()
{}

bool Product::matchesBarcode(const std::string& value) const {
    return barcode != nullptr && barcode->matches(value);
}

bool Product::hasSerial() const {
    return requiresSerial;
}

bool Product::isValidSku() const {
    return sku.size() >= 4;
}

void Product::changeCategory(ProductCategory* newCategory) {
    if (newCategory == nullptr) {
        throw InvalidProductDataException("Product category cannot be null for product #" + std::to_string(productId));
    }
    category = newCategory;
}

bool Product::isPerishable() const {
    return shelfLifeDays > 0;
}

std::string Product::describe() const {
    std::string text = name.empty() ? ("Product #" + std::to_string(productId)) : name;
    if (!sku.empty()) {
        text += " [SKU " + sku + (isValidSku() ? "" : ", invalid") + "]";
    }
    text += ", weight " + formatNumber(weightKg) + " kg";
    text += ", volume " + formatNumber(volumeM3) + " m3";
    if (isPerishable()) {
        text += ", shelf life " + std::to_string(shelfLifeDays) + " days";
    }
    text += requiresSerial ? ", serial tracked" : ", no serial tracking";
    text += (category != nullptr) ? ", categorized" : ", uncategorized";
    text += (unit != nullptr) ? ", unit set" : ", no unit";
    text += (barcode != nullptr) ? ", barcode set" : ", no barcode";
    return text;
}

double Product::getWeightKg() const {
    return weightKg;
}

}  // namespace warehouse
