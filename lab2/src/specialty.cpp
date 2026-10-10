#include "deanoffice/specialty.h"
#include "deanoffice/curriculum.h"
#include "deanoffice/student.h"
#include "deanoffice/student_group.h"
#include "deanoffice/study_direction.h"

namespace deanoffice {

Specialty::Specialty()
    : code(),
      name(),
      direction(),
      groups(),
      qualification()
{}

void Specialty::admitStudent(Student* student) {
    (void)student;
}

Curriculum* Specialty::getCurriculum() {
    return {};
}

int Specialty::countGraduates() {
    return {};
}

void Specialty::updateCode(const std::string& code) {
    (void)code;
}

}  // namespace deanoffice
