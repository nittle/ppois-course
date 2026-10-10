#ifndef DEANOFFICE_SEMESTER_H
#define DEANOFFICE_SEMESTER_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class AcademicYear;
class Exam;

class Semester {
public:
    Semester();

    void startSession();
    void endSession();
    int countWeeks();
    bool isCurrent();
    void addExam(Exam* exam);

private:
    Id semesterId;
    int number;
    Date startDate;
    Date endDate;
    AcademicYear* academicYear;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_SEMESTER_H
