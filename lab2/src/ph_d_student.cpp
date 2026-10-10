#include "deanoffice/ph_d_student.h"
#include "deanoffice/teacher.h"

namespace deanoffice {

PhDStudent::PhDStudent()
    : dissertationTopic(),
      supervisor(),
      publicationsCount(),
      defenseDate(),
      scientificDegree()
{}

void PhDStudent::publishArticle(const std::string& title) {
    (void)title;
}

bool PhDStudent::passCandidateExam(const std::string& subject) {
    (void)subject;
    return {};
}

bool PhDStudent::defendDissertation() {
    return {};
}

void PhDStudent::submitAbstract(const std::string& text) {
    (void)text;
}

std::string PhDStudent::getDegree() {
    return {};
}

}  // namespace deanoffice
