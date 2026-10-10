#include "deanoffice/scholarship.h"
#include "deanoffice/scholarship_type.h"
#include "deanoffice/student.h"

namespace deanoffice {

Scholarship::Scholarship()
    : scholarshipId(),
      student(),
      type(),
      amount(),
      period()
{}

double Scholarship::calculate() {
    return {};
}

void Scholarship::award() {
}

void Scholarship::revoke() {
}

void Scholarship::increase(double percent) {
    (void)percent;
}

bool Scholarship::isActive() {
    return {};
}

}  // namespace deanoffice
