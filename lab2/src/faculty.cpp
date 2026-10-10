#include "deanoffice/faculty.h"
#include "deanoffice/dean.h"
#include "deanoffice/department.h"
#include "deanoffice/report.h"
#include "deanoffice/specialty.h"
#include "deanoffice/student.h"

namespace deanoffice {

Faculty::Faculty()
    : facultyId(),
      name(),
      dean(),
      departments(),
      specialties(),
      studentsCount()
{}

void Faculty::addDepartment(Department* department) {
    (void)department;
}

int Faculty::countStudents() {
    return {};
}

Student* Faculty::findStudent(const std::string& studentId) {
    (void)studentId;
    return {};
}

void Faculty::holdMeeting(const std::string& agenda) {
    (void)agenda;
}

void Faculty::assignDean(Dean* dean) {
    (void)dean;
}

Report* Faculty::generateReport() {
    return {};
}

}  // namespace deanoffice
