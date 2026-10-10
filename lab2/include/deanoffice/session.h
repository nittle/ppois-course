#ifndef DEANOFFICE_SESSION_H
#define DEANOFFICE_SESSION_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class Exam;
class Schedule;
class Semester;

class Session {
public:
    Session();

    void open();
    void close();
    void addExam(Exam* exam);
    Schedule* getSchedule();
    int countDebts();
    void extend(int days);

private:
    Id sessionId;
    Semester* semester;
    std::vector<Exam*> exams;
    Date startDate;
    Date endDate;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_SESSION_H
