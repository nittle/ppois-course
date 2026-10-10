#ifndef DEANOFFICE_SCHEDULE_H
#define DEANOFFICE_SCHEDULE_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class Lesson;
class Semester;
class StudentGroup;
class Teacher;

class Schedule {
public:
    Schedule();

    void addLesson(Lesson* lesson);
    void removeLesson(Lesson* lesson);
    int findTeacherLoad(Teacher* teacher);
    bool detectConflict(Lesson* lesson);
    void publish();
    std::vector<Lesson*> getWeekSchedule(int week);

private:
    Id scheduleId;
    StudentGroup* group;
    Semester* semester;
    std::vector<Lesson*> lessons;
    int version;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_SCHEDULE_H
