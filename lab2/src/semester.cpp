#include "deanoffice/semester.h"
#include "deanoffice/academic_year.h"
#include "deanoffice/exam.h"

namespace deanoffice {

Semester::Semester()
    : semesterId(),
      number(),
      startDate(),
      endDate(),
      academicYear()
{}

void Semester::startSession() {
}

void Semester::endSession() {
}

int Semester::countWeeks() {
    return {};
}

bool Semester::isCurrent() {
    return {};
}

void Semester::addExam(Exam* exam) {
    (void)exam;
}

}  // namespace deanoffice
