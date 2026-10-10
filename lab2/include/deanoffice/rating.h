#ifndef DEANOFFICE_RATING_H
#define DEANOFFICE_RATING_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class Semester;
class Student;

class Rating {
public:
    Rating();

    void recalculate();
    int getRank();
    bool isTop(double threshold);
    int compareWith(Rating* other);

private:
    Id ratingId;
    Student* student;
    Semester* semester;
    double value;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_RATING_H
