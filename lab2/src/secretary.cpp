#include "deanoffice/secretary.h"
#include "deanoffice/certificate.h"
#include "deanoffice/document.h"
#include "deanoffice/student.h"

namespace deanoffice {

Secretary::Secretary()
    : officeNumber(),
      workPhone(),
      documentsCount(),
      archiveAccess(),
      receptionSchedule()
{}

void Secretary::registerDocument(Document* document) {
    (void)document;
}

Certificate* Secretary::issueCertificate(Student* student, const std::string& purpose) {
    (void)student;
    (void)purpose;
    return {};
}

void Secretary::scheduleAppointment(Student* student, const std::string& time) {
    (void)student;
    (void)time;
}

void Secretary::fileDocument(Document* document) {
    (void)document;
}

void Secretary::answerCall(const std::string& number) {
    (void)number;
}

}  // namespace deanoffice
