#include "deanoffice/lesson.h"
#include "deanoffice/classroom.h"
#include "deanoffice/subject.h"
#include "deanoffice/teacher.h"

namespace deanoffice {

Lesson::Lesson()
    : lessonId(),
      subject(),
      teacher(),
      classroom(),
      date(),
      timeSlot()
{}

void Lesson::reschedule(const Date& date, const std::string& timeSlot) {
    (void)date;
    (void)timeSlot;
}

void Lesson::cancel() {
}

int Lesson::getDuration() {
    return {};
}

bool Lesson::checkConflict() {
    return {};
}

}  // namespace deanoffice
