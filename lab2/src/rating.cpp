#include "deanoffice/rating.h"
#include "deanoffice/semester.h"
#include "deanoffice/student.h"

namespace deanoffice {

Rating::Rating()
    : ratingId(),
      student(),
      semester(),
      value()
{}

void Rating::recalculate() {
}

int Rating::getRank() {
    return {};
}

bool Rating::isTop(double threshold) {
    (void)threshold;
    return {};
}

int Rating::compareWith(Rating* other) {
    (void)other;
    return {};
}

}  // namespace deanoffice
