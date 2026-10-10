#include "deanoffice/attendance.h"
#include "deanoffice/attendance_record.h"
#include "deanoffice/lesson.h"
#include "deanoffice/student.h"

namespace deanoffice {

Attendance::Attendance()
    : attendanceId(),
      lesson(),
      records(),
      date()
{}

void Attendance::markPresent(Student* student) {
    (void)student;
}

void Attendance::markAbsent(Student* student) {
    (void)student;
}

double Attendance::calculatePercent(Student* student) {
    (void)student;
    return {};
}

std::vector<Student*> Attendance::getAbsenteeList() {
    return {};
}

void Attendance::correct(AttendanceRecord* record, AttendanceStatus status) {
    (void)record;
    (void)status;
}

}  // namespace deanoffice
