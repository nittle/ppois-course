#ifndef DEANOFFICE_METHODIST_H
#define DEANOFFICE_METHODIST_H

#include "deanoffice/common/types.h"
#include "deanoffice/employee.h"

namespace deanoffice {

class AcademicYear;
class Curriculum;
class Report;
class Specialty;
class Subject;
class Teacher;

class Methodist : public Employee {
public:
    Methodist();

    Curriculum* developCurriculum(Specialty* specialty, AcademicYear* year);
    void distributeLoad(std::vector<Teacher*> teachers, int totalHours);
    Report* prepareReport(const std::string& period);
    void updatePlan(Curriculum* curriculum);
    void coordinateTeachers(std::vector<Teacher*> teachers);

private:
    int curriculaCount;
    std::string methodicalPlan;
    double workload;
    std::vector<Subject*> subjects;
    std::string reportPeriod;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_METHODIST_H
