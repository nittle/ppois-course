#ifndef DEANOFFICE_CREDIT_H
#define DEANOFFICE_CREDIT_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class Student;
class Subject;

class Credit {
public:
    Credit();

    void grant();
    void revoke();
    bool isPassed();
    Date getExamDate();

private:
    Id creditId;
    Student* student;
    Subject* subject;
    bool passed;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_CREDIT_H
