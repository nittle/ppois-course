#include "deanoffice/academic_debt.h"
#include "deanoffice/student.h"
#include "deanoffice/subject.h"

namespace deanoffice {

AcademicDebt::AcademicDebt()
    : debtId(),
      student(),
      subject(),
      deadline()
{}

void AcademicDebt::registerDebt() {
}

void AcademicDebt::close() {
}

void AcademicDebt::extendDeadline(const Date& date) {
    (void)date;
}

bool AcademicDebt::isOverdue() {
    return {};
}

void AcademicDebt::notifyStudent() {
}

}  // namespace deanoffice
