#include "warehouse/unit_of_measure.h"

#include <cmath>
#include <iomanip>
#include <sstream>

#include "warehouse/exceptions.h"

namespace warehouse {

UnitOfMeasure::UnitOfMeasure()
    : unitId(),
      symbol(),
      name(),
      baseUnit(),
      factor()
{}

double UnitOfMeasure::convert(double value, const UnitOfMeasure& target) const {
    if (!sameAs(target)) {
        throw InvalidProductDataException("Cannot convert '" + name + "' to '" + target.name +
                                          "': the units have different base units");
    }
    // Единица без базовой (baseUnit == nullptr) считается базовой сама по себе,
    // поэтому её множитель в пересчёте равен 1.
    const double fromFactor = isBase() ? 1.0 : factor;
    const double toFactor = target.isBase() ? 1.0 : target.factor;
    if (fromFactor <= 0.0 || toFactor <= 0.0) {
        throw InvalidProductDataException("Unit conversion factors must be positive");
    }
    return value * fromFactor / toFactor;
}

bool UnitOfMeasure::isBase() const {
    return baseUnit == nullptr || baseUnit == this;
}

bool UnitOfMeasure::sameAs(const UnitOfMeasure& other) const {
    // Одинаковы единицы, сводимые к одному и тому же базовому объекту.
    const UnitOfMeasure* mine = (baseUnit != nullptr) ? baseUnit : this;
    const UnitOfMeasure* theirs = (other.baseUnit != nullptr) ? other.baseUnit : &other;
    return mine == theirs;
}

std::string UnitOfMeasure::formatQuantity(double value) const {
    std::ostringstream out;
    if (std::fabs(value) < 1e18 && std::fabs(value - std::floor(value)) < 1e-9) {
        out << static_cast<long long>(value);
    } else {
        out << std::fixed << std::setprecision(2) << value;
    }
    std::string text = out.str();
    if (!symbol.empty()) {
        return text + " " + symbol;
    }
    if (!name.empty()) {
        return text + " " + name;
    }
    return text;
}

}  // namespace warehouse
