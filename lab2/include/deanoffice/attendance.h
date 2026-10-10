#ifndef DEANOFFICE_ATTENDANCE_H
#define DEANOFFICE_ATTENDANCE_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class AttendanceRecord;
class Lesson;
class Student;

class Attendance {
public:
    Attendance();

    void markPresent(Student* student);
    void markAbsent(Student* student);
    double calculatePercent(Student* student);
    std::vector<Student*> getAbsenteeList();
    void correct(AttendanceRecord* record, AttendanceStatus status);

private:
    Id attendanceId;
    Lesson* lesson;
    std::vector<AttendanceRecord*> records;
    Date date;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_ATTENDANCE_H
