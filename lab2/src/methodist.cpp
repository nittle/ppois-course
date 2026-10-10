#include "deanoffice/methodist.h"
#include "deanoffice/academic_year.h"
#include "deanoffice/curriculum.h"
#include "deanoffice/report.h"
#include "deanoffice/specialty.h"
#include "deanoffice/subject.h"
#include "deanoffice/teacher.h"

namespace deanoffice {

Methodist::Methodist()
    : curriculaCount(),
      methodicalPlan(),
      workload(),
      subjects(),
      reportPeriod()
{}

Curriculum* Methodist::developCurriculum(Specialty* specialty, AcademicYear* year) {
    (void)specialty;
    (void)year;
    return {};
}

void Methodist::distributeLoad(std::vector<Teacher*> teachers, int totalHours) {
    (void)teachers;
    (void)totalHours;
}

Report* Methodist::prepareReport(const std::string& period) {
    (void)period;
    return {};
}

void Methodist::updatePlan(Curriculum* curriculum) {
    (void)curriculum;
}

void Methodist::coordinateTeachers(std::vector<Teacher*> teachers) {
    (void)teachers;
}

}  // namespace deanoffice
