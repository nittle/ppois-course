#ifndef DEANOFFICE_ADMISSION_COMMITTEE_H
#define DEANOFFICE_ADMISSION_COMMITTEE_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class Application;
class Dean;

class AdmissionCommittee {
public:
    AdmissionCommittee();

    void acceptApplication(Application* application);
    void conductExam(Application* application);
    double calculateScore(Application* application);
    void enroll(Application* application);
    void reject(Application* application);
    std::string publishList();

private:
    Id committeeId;
    std::vector<Application*> applicants;
    int plan;
    Dean* chairman;
    std::string results;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_ADMISSION_COMMITTEE_H
