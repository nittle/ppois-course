#ifndef DEANOFFICE_ACADEMIC_YEAR_H
#define DEANOFFICE_ACADEMIC_YEAR_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class Semester;

class AcademicYear {
public:
    AcademicYear();

    void startYear();
    void endYear();
    Semester* getCurrentSemester();
    int countWeeks();
    void addSemester(Semester* semester);

private:
    Id yearId;
    Date startDate;
    Date endDate;
    std::vector<Semester*> semesters;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_ACADEMIC_YEAR_H
