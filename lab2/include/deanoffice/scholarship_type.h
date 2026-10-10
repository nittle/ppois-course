#ifndef DEANOFFICE_SCHOLARSHIP_TYPE_H
#define DEANOFFICE_SCHOLARSHIP_TYPE_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class Student;

class ScholarshipType {
public:
    ScholarshipType();

    bool checkEligibility(const Student* student);
    double getAmount();
    void updateRate(double amount);
    int compare(ScholarshipType* other);

private:
    Id typeId;
    std::string name;
    double minGPA;
    double amount;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_SCHOLARSHIP_TYPE_H
