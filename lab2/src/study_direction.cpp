#include "deanoffice/study_direction.h"
#include "deanoffice/specialty.h"

namespace deanoffice {

StudyDirection::StudyDirection()
    : code(),
      name(),
      specialties(),
      degreeLevel()
{}

void StudyDirection::addSpecialty(Specialty* specialty) {
    (void)specialty;
}

std::vector<Specialty*> StudyDirection::getSpecialties() {
    return {};
}

bool StudyDirection::validateCode(const std::string& code) {
    (void)code;
    return {};
}

int StudyDirection::countStudents() {
    return {};
}

}  // namespace deanoffice
