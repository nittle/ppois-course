#include "deanoffice/assistant.h"
#include "deanoffice/lesson.h"
#include "deanoffice/student_group.h"
#include "deanoffice/teacher.h"

namespace deanoffice {

Assistant::Assistant()
    : practiceHours(),
      labSkills(),
      mentor()
{}

void Assistant::conductPractice(Lesson* lesson) {
    (void)lesson;
}

int Assistant::checkLabs(StudentGroup* group) {
    (void)group;
    return {};
}

void Assistant::assistProfessor(Teacher* professor, Lesson* lesson) {
    (void)professor;
    (void)lesson;
}

}  // namespace deanoffice
