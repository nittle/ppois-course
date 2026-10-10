#ifndef DEANOFFICE_GRADE_H
#define DEANOFFICE_GRADE_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class Student;
class Subject;

class Grade {
public:
    Grade();

    bool validate();
    double toECTS();
    bool isPositive();
    void changeGrade(int value);

private:
    Id gradeId;
    Student* student;
    Subject* subject;
    int value;
    Date date;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_GRADE_H
