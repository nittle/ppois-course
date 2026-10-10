#include "deanoffice/academic_year.h"
#include "deanoffice/semester.h"

namespace deanoffice {

AcademicYear::AcademicYear()
    : yearId(),
      startDate(),
      endDate(),
      semesters()
{}

void AcademicYear::startYear() {
}

void AcademicYear::endYear() {
}

Semester* AcademicYear::getCurrentSemester() {
    return {};
}

int AcademicYear::countWeeks() {
    return {};
}

void AcademicYear::addSemester(Semester* semester) {
    (void)semester;
}

}  // namespace deanoffice
