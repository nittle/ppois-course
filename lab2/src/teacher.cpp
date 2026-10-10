#include "deanoffice/teacher.h"
#include "deanoffice/lesson.h"
#include "deanoffice/statement.h"
#include "deanoffice/student.h"
#include "deanoffice/student_group.h"
#include "deanoffice/subject.h"

namespace deanoffice {

Teacher::Teacher()
    : teacherId(),
      academicDegree(),
      academicTitle(),
      rate(),
      weeklyHours(),
      subjects()
{}

void Teacher::conductLesson(Lesson* lesson) {
    (void)lesson;
}

void Teacher::gradeStudent(Student* student, Subject* subject, int value) {
    (void)student;
    (void)subject;
    (void)value;
}

Statement* Teacher::createStatement(Subject* subject, StudentGroup* group) {
    (void)subject;
    (void)group;
    return {};
}

void Teacher::holdConsultation(Student* student, const std::string& topic) {
    (void)student;
    (void)topic;
}

int Teacher::checkAttendance(Lesson* lesson) {
    (void)lesson;
    return {};
}

void Teacher::assignCourseWork(StudentGroup* group, const std::string& topic) {
    (void)group;
    (void)topic;
}

}  // namespace deanoffice
