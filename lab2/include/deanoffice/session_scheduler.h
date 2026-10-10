#ifndef DEANOFFICE_SESSION_SCHEDULER_H
#define DEANOFFICE_SESSION_SCHEDULER_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class Classroom;
class Exam;
class Session;

class SessionScheduler {
public:
    SessionScheduler();

    void schedule(Exam* exam);
    bool detectConflict(Exam* exam);
    void reschedule(Exam* exam, const Date& date);
    void publish();
    void optimize();

private:
    std::vector<Exam*> exams;
    std::vector<Classroom*> classrooms;
    Session* session;
    int conflicts;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_SESSION_SCHEDULER_H
