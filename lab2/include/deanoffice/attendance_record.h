#ifndef DEANOFFICE_ATTENDANCE_RECORD_H
#define DEANOFFICE_ATTENDANCE_RECORD_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class Student;

class AttendanceRecord {
public:
    AttendanceRecord();

    void setStatus(AttendanceStatus status);
    bool isAbsent();
    void justify(const std::string& reason);
    std::string getReason();

private:
    Id recordId;
    Student* student;
    AttendanceStatus status;
    std::string comment;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_ATTENDANCE_RECORD_H
