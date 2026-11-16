#include "warehouse/return_line.h"

#include "warehouse/exceptions.h"

namespace warehouse {

ReturnLine::ReturnLine()
    : lineId(),
      returnOrder(),
      product(),
      quantity(),
      unitPrice(),
      condition(),
      restocked()
{}

void ReturnLine::inspect(ReturnCondition newCondition) {
    if (restocked) {
        throw InvalidOrderException("Already restocked line cannot be re-inspected");
    }
    condition = newCondition;
}

void ReturnLine::restock() {
    if (!isRestockable()) {
        throw InvalidProductDataException(
            "Return line condition does not allow restocking (restocked flag or bad condition)");
    }
    restocked = true;
}

void ReturnLine::writeOff() {
    if (restocked) {
        throw InvalidOrderException("Restocked line cannot be written off");
    }
    // Списание делает товар явно непригодным для возврата в продажу.
    condition = ReturnCondition::Damaged;
}

bool ReturnLine::isRestockable() const {
    return !restocked && (condition == ReturnCondition::New || condition == ReturnCondition::LikeNew);
}

double ReturnLine::getSum() const {
    return quantity * unitPrice;
}

}  // namespace warehouse
