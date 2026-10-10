#include "deanoffice/attendance_record.h"
#include "deanoffice/student.h"

namespace deanoffice {

AttendanceRecord::AttendanceRecord()
    : recordId(),
      student(),
      status(),
      comment()
{}

void AttendanceRecord::setStatus(AttendanceStatus status) {
    (void)status;
}

bool AttendanceRecord::isAbsent() {
    return {};
}

void AttendanceRecord::justify(const std::string& reason) {
    (void)reason;
}

std::string AttendanceRecord::getReason() {
    return {};
}

}  // namespace deanoffice
