#include "deanoffice/session_scheduler.h"
#include "deanoffice/classroom.h"
#include "deanoffice/exam.h"
#include "deanoffice/session.h"

namespace deanoffice {

SessionScheduler::SessionScheduler()
    : exams(),
      classrooms(),
      session(),
      conflicts()
{}

void SessionScheduler::schedule(Exam* exam) {
    (void)exam;
}

bool SessionScheduler::detectConflict(Exam* exam) {
    (void)exam;
    return {};
}

void SessionScheduler::reschedule(Exam* exam, const Date& date) {
    (void)exam;
    (void)date;
}

void SessionScheduler::publish() {
}

void SessionScheduler::optimize() {
}

}  // namespace deanoffice
