#ifndef DEANOFFICE_SECRETARY_H
#define DEANOFFICE_SECRETARY_H

#include "deanoffice/common/types.h"
#include "deanoffice/employee.h"

namespace deanoffice {

class Certificate;
class Document;
class Student;

class Secretary : public Employee {
public:
    Secretary();

    void registerDocument(Document* document);
    Certificate* issueCertificate(Student* student, const std::string& purpose);
    void scheduleAppointment(Student* student, const std::string& time);
    void fileDocument(Document* document);
    void answerCall(const std::string& number);

private:
    std::string officeNumber;
    std::string workPhone;
    int documentsCount;
    bool archiveAccess;
    std::string receptionSchedule;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_SECRETARY_H
