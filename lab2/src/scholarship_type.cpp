#include "deanoffice/scholarship_type.h"
#include "deanoffice/student.h"

namespace deanoffice {

ScholarshipType::ScholarshipType()
    : typeId(),
      name(),
      minGPA(),
      amount()
{}

bool ScholarshipType::checkEligibility(const Student* student) {
    (void)student;
    return {};
}

double ScholarshipType::getAmount() {
    return {};
}

void ScholarshipType::updateRate(double amount) {
    (void)amount;
}

int ScholarshipType::compare(ScholarshipType* other) {
    (void)other;
    return {};
}

}  // namespace deanoffice
