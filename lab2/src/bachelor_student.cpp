#include "deanoffice/bachelor_student.h"
#include "deanoffice/specialty.h"

namespace deanoffice {

BachelorStudent::BachelorStudent()
    : specialty(),
      bachelorProgram(),
      graduationYear(),
      thesisTopic()
{}

void BachelorStudent::chooseSpecialty(Specialty* specialty) {
    (void)specialty;
}

bool BachelorStudent::defendThesis() {
    return {};
}

void BachelorStudent::applyForMaster() {
}

std::string BachelorStudent::getQualification() {
    return {};
}

}  // namespace deanoffice
