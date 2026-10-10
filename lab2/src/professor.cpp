#include "deanoffice/professor.h"
#include "deanoffice/department.h"
#include "deanoffice/lesson.h"
#include "deanoffice/ph_d_student.h"

namespace deanoffice {

Professor::Professor()
    : scientificSchool(),
      publications(),
      doctoralStudents(),
      lectureHours()
{}

void Professor::deliverLecture(Lesson* lesson) {
    (void)lesson;
}

void Professor::supervisePhD(PhDStudent* student) {
    (void)student;
}

void Professor::publishMonograph(const std::string& title) {
    (void)title;
}

void Professor::chairDepartment(Department* department) {
    (void)department;
}

}  // namespace deanoffice
