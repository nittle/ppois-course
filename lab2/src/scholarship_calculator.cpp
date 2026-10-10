#include "deanoffice/scholarship_calculator.h"
#include "deanoffice/scholarship.h"
#include "deanoffice/student.h"

namespace deanoffice {

ScholarshipCalculator::ScholarshipCalculator()
    : rules(),
      minGPA(),
      budget()
{}

double ScholarshipCalculator::calculate(const Student* student) {
    (void)student;
    return {};
}

bool ScholarshipCalculator::checkEligibility(const Student* student) {
    (void)student;
    return {};
}

void ScholarshipCalculator::distribute(std::vector<Scholarship*> scholarships) {
    (void)scholarships;
}

double ScholarshipCalculator::getRemainingFunds() {
    return {};
}

}  // namespace deanoffice
