#ifndef DEANOFFICE_ACADEMIC_DEBT_H
#define DEANOFFICE_ACADEMIC_DEBT_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class Student;
class Subject;

class AcademicDebt {
public:
    AcademicDebt();

    void registerDebt();
    void close();
    void extendDeadline(const Date& date);
    bool isOverdue();
    void notifyStudent();

private:
    Id debtId;
    Student* student;
    Subject* subject;
    Date deadline;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_ACADEMIC_DEBT_H
