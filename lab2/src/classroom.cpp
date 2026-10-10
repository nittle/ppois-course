#include "deanoffice/classroom.h"
#include "deanoffice/building.h"
#include "deanoffice/schedule.h"

namespace deanoffice {

Classroom::Classroom()
    : roomId(),
      number(),
      building(),
      capacity(),
      equipment()
{}

void Classroom::reserve(const Date& date, const std::string& timeSlot) {
    (void)date;
    (void)timeSlot;
}

bool Classroom::isFree(const Date& date, const std::string& timeSlot) {
    (void)date;
    (void)timeSlot;
    return {};
}

Schedule* Classroom::getSchedule() {
    return {};
}

bool Classroom::checkCapacity(int students) {
    (void)students;
    return {};
}

}  // namespace deanoffice
