#include "deanoffice/student.h"
#include "deanoffice/certificate.h"
#include "deanoffice/student_group.h"

namespace deanoffice {

Student::Student()
    : studentId(),
      recordBookNumber(),
      enrollmentDate(),
      status(),
      gpa(),
      currentCourse(),
      group()
{}

void Student::enroll() {
}

void Student::expel() {
}

void Student::transferToGroup(StudentGroup* group) {
    (void)group;
}

double Student::calculateGPA() {
    return {};
}

bool Student::hasAcademicDebt() {
    return {};
}

Certificate* Student::requestCertificate(const std::string& purpose) {
    (void)purpose;
    return {};
}

void Student::changeStatus(StudentStatus status) {
    (void)status;
}

}  // namespace deanoffice
