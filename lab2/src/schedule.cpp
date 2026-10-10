#include "deanoffice/schedule.h"
#include "deanoffice/lesson.h"
#include "deanoffice/semester.h"
#include "deanoffice/student_group.h"
#include "deanoffice/teacher.h"

namespace deanoffice {

Schedule::Schedule()
    : scheduleId(),
      group(),
      semester(),
      lessons(),
      version()
{}

void Schedule::addLesson(Lesson* lesson) {
    (void)lesson;
}

void Schedule::removeLesson(Lesson* lesson) {
    (void)lesson;
}

int Schedule::findTeacherLoad(Teacher* teacher) {
    (void)teacher;
    return {};
}

bool Schedule::detectConflict(Lesson* lesson) {
    (void)lesson;
    return {};
}

void Schedule::publish() {
}

std::vector<Lesson*> Schedule::getWeekSchedule(int week) {
    (void)week;
    return {};
}

}  // namespace deanoffice
