#ifndef DEANOFFICE_SCHOLARSHIP_H
#define DEANOFFICE_SCHOLARSHIP_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class ScholarshipType;
class Student;

class Scholarship {
public:
    Scholarship();

    double calculate();
    void award();
    void revoke();
    void increase(double percent);
    bool isActive();

private:
    Id scholarshipId;
    Student* student;
    ScholarshipType* type;
    double amount;
    std::string period;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_SCHOLARSHIP_H
