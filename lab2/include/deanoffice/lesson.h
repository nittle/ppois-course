#ifndef DEANOFFICE_LESSON_H
#define DEANOFFICE_LESSON_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class Classroom;
class Subject;
class Teacher;

class Lesson {
public:
    Lesson();

    void reschedule(const Date& date, const std::string& timeSlot);
    void cancel();
    int getDuration();
    bool checkConflict();

private:
    Id lessonId;
    Subject* subject;
    Teacher* teacher;
    Classroom* classroom;
    Date date;
    std::string timeSlot;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_LESSON_H
