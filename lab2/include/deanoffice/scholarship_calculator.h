#ifndef DEANOFFICE_SCHOLARSHIP_CALCULATOR_H
#define DEANOFFICE_SCHOLARSHIP_CALCULATOR_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class Scholarship;
class Student;

class ScholarshipCalculator {
public:
    ScholarshipCalculator();

    double calculate(const Student* student);
    bool checkEligibility(const Student* student);
    void distribute(std::vector<Scholarship*> scholarships);
    double getRemainingFunds();

private:
    std::string rules;
    double minGPA;
    double budget;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_SCHOLARSHIP_CALCULATOR_H
