#include "deanoffice/transcript.h"
#include "deanoffice/employee.h"
#include "deanoffice/grade.h"
#include "deanoffice/student.h"

namespace deanoffice {

Transcript::Transcript()
    : transcriptId(),
      student(),
      grades(),
      averageMark(),
      issueDate()
{}

void Transcript::generate() {
}

void Transcript::addGrade(Grade* grade) {
    (void)grade;
}

double Transcript::calculateAverage() {
    return {};
}

void Transcript::sign(Employee* author) {
    (void)author;
}

void Transcript::exportToFile(const std::string& path) {
    (void)path;
}

}  // namespace deanoffice
