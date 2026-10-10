#include "deanoffice/admission_committee.h"
#include "deanoffice/application.h"
#include "deanoffice/dean.h"

namespace deanoffice {

AdmissionCommittee::AdmissionCommittee()
    : committeeId(),
      applicants(),
      plan(),
      chairman(),
      results()
{}

void AdmissionCommittee::acceptApplication(Application* application) {
    (void)application;
}

void AdmissionCommittee::conductExam(Application* application) {
    (void)application;
}

double AdmissionCommittee::calculateScore(Application* application) {
    (void)application;
    return {};
}

void AdmissionCommittee::enroll(Application* application) {
    (void)application;
}

void AdmissionCommittee::reject(Application* application) {
    (void)application;
}

std::string AdmissionCommittee::publishList() {
    return {};
}

}  // namespace deanoffice
