#include "deanoffice/dean.h"
#include "deanoffice/curriculum.h"
#include "deanoffice/deputy_dean.h"
#include "deanoffice/faculty.h"
#include "deanoffice/order.h"
#include "deanoffice/scholarship_type.h"
#include "deanoffice/student.h"

namespace deanoffice {

Dean::Dean()
    : faculty(),
      termStart(),
      signature(),
      receptionHours(),
      deputy()
{}

void Dean::signOrder(Order* order) {
    (void)order;
}

void Dean::approveCurriculum(Curriculum* curriculum) {
    (void)curriculum;
}

void Dean::expelStudent(Student* student) {
    (void)student;
}

void Dean::admitStudent(Student* student) {
    (void)student;
}

void Dean::awardScholarship(Student* student, ScholarshipType* type) {
    (void)student;
    (void)type;
}

void Dean::holdFacultyMeeting(const std::string& agenda) {
    (void)agenda;
}

}  // namespace deanoffice
