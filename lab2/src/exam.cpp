#include "deanoffice/exam.h"
#include "deanoffice/classroom.h"
#include "deanoffice/statement.h"
#include "deanoffice/student.h"
#include "deanoffice/subject.h"
#include "deanoffice/teacher.h"

namespace deanoffice {

Exam::Exam()
    : examId(),
      subject(),
      date(),
      classroom(),
      examiner()
{}

void Exam::conduct() {
}

void Exam::gradeStudent(Student* student, int value) {
    (void)student;
    (void)value;
}

void Exam::registerAbsence(Student* student) {
    (void)student;
}

void Exam::publishResults() {
}

Statement* Exam::createStatement(Teacher* teacher) {
    (void)teacher;
    return {};
}

}  // namespace deanoffice
