#include "deanoffice/stream.h"
#include "deanoffice/lesson.h"
#include "deanoffice/semester.h"
#include "deanoffice/student_group.h"

namespace deanoffice {

Stream::Stream()
    : streamId(),
      name(),
      groups(),
      semester()
{}

void Stream::addGroup(StudentGroup* group) {
    (void)group;
}

int Stream::countStudents() {
    return {};
}

void Stream::scheduleLesson(Lesson* lesson) {
    (void)lesson;
}

void Stream::mergeGroups(StudentGroup* a, StudentGroup* b) {
    (void)a;
    (void)b;
}

}  // namespace deanoffice
