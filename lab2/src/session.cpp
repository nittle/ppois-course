#include "deanoffice/session.h"
#include "deanoffice/exam.h"
#include "deanoffice/schedule.h"
#include "deanoffice/semester.h"

namespace deanoffice {

Session::Session()
    : sessionId(),
      semester(),
      exams(),
      startDate(),
      endDate()
{}

void Session::open() {
}

void Session::close() {
}

void Session::addExam(Exam* exam) {
    (void)exam;
}

Schedule* Session::getSchedule() {
    return {};
}

int Session::countDebts() {
    return {};
}

void Session::extend(int days) {
    (void)days;
}

}  // namespace deanoffice
