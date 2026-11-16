#ifndef WAREHOUSE_UNIT_OF_MEASURE_H
#define WAREHOUSE_UNIT_OF_MEASURE_H

#include <string>

#include "warehouse/common/types.h"

namespace warehouse {

class UnitOfMeasure {
public:
    UnitOfMeasure();

    double convert(double value, const UnitOfMeasure& target) const;
    bool isBase() const;
    bool sameAs(const UnitOfMeasure& other) const;
    std::string formatQuantity(double value) const;

private:
    Id unitId;
    std::string symbol;
    std::string name;
    UnitOfMeasure* baseUnit;
    double factor;
};

}  // namespace warehouse

#endif  // WAREHOUSE_UNIT_OF_MEASURE_H
