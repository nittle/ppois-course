#include "warehouse/count_line.h"

#include <cmath>

#include "warehouse/exceptions.h"
#include "warehouse/inventory_count.h"

namespace warehouse {

CountLine::CountLine()
    : lineId(),
      count(),
      bin(),
      expectedQuantity(),
      actualQuantity(),
      comment()
{}

void CountLine::setActual(double value) {
    if (count != nullptr && count->isClosed()) {
        throw CountAlreadyClosedException("Cannot recount a line of a closed inventory count");
    }
    if (value < 0.0) {
        throw InvalidProductDataException("Actual quantity cannot be negative, got " + std::to_string(value));
    }
    actualQuantity = value;
}

double CountLine::getDelta() const {
    return actualQuantity - expectedQuantity;
}

bool CountLine::isMatch() const {
    return std::fabs(getDelta()) < 1e-9;
}

void CountLine::addComment(const std::string& note) {
    if (note.empty()) {
        throw InvalidProductDataException("Comment note cannot be empty");
    }
    if (!comment.empty()) {
        comment += "; ";
    }
    comment += note;
}

void CountLine::clearComment() {
    comment.clear();
}

}  // namespace warehouse
