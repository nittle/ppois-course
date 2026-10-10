#include "deanoffice/statement.h"
#include "deanoffice/grade.h"
#include "deanoffice/student_group.h"
#include "deanoffice/subject.h"
#include "deanoffice/teacher.h"

namespace deanoffice {

Statement::Statement()
    : statementId(),
      subject(),
      teacher(),
      group(),
      grades(),
      signedFlag()
{}

void Statement::fill() {
}

void Statement::sign(Teacher* teacher) {
    (void)teacher;
}

void Statement::close() {
}

void Statement::addGrade(Grade* grade) {
    (void)grade;
}

double Statement::calculateAverage() {
    return {};
}

void Statement::exportToFile(const std::string& path) {
    (void)path;
}

}  // namespace deanoffice
