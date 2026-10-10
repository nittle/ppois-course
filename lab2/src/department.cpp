#include "deanoffice/department.h"
#include "deanoffice/subject.h"
#include "deanoffice/teacher.h"

namespace deanoffice {

Department::Department()
    : departmentId(),
      name(),
      head(),
      teachers(),
      subjects(),
      roomNumber()
{}

void Department::addTeacher(Teacher* teacher) {
    (void)teacher;
}

void Department::assignSubject(Subject* subject) {
    (void)subject;
}

int Department::countTeachingLoad() {
    return {};
}

void Department::holdSession(const std::string& topic) {
    (void)topic;
}

void Department::electHead(Teacher* teacher) {
    (void)teacher;
}

}  // namespace deanoffice
