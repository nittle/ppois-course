#include "deanoffice/subject.h"
#include "deanoffice/department.h"
#include "deanoffice/teacher.h"

namespace deanoffice {

Subject::Subject()
    : subjectId(),
      name(),
      credits(),
      hours(),
      controlType(),
      department()
{}

void Subject::changeHours(int hours) {
    (void)hours;
}

int Subject::countHours() {
    return {};
}

void Subject::assignTeacher(Teacher* teacher) {
    (void)teacher;
}

std::vector<Subject*> Subject::getPrerequisites() {
    return {};
}

}  // namespace deanoffice
