#ifndef WAREHOUSE_COUNT_LINE_H
#define WAREHOUSE_COUNT_LINE_H

#include <string>

#include "warehouse/common/types.h"

namespace warehouse {

class InventoryCount;
class Bin;

class CountLine {
public:
    CountLine();

    void setActual(double value);
    double getDelta() const;
    bool isMatch() const;
    void addComment(const std::string& note);
    void clearComment();

private:
    Id lineId;
    InventoryCount* count;
    Bin* bin;
    double expectedQuantity;
    double actualQuantity;
    std::string comment;
};

}  // namespace warehouse

#endif  // WAREHOUSE_COUNT_LINE_H
