#ifndef DEANOFFICE_CERTIFICATE_H
#define DEANOFFICE_CERTIFICATE_H

#include "deanoffice/common/types.h"
#include "deanoffice/document.h"

namespace deanoffice {

class Employee;
class Student;

class Certificate : public Document {
public:
    Certificate();

    void issue();
    void print();
    void sign(Employee* author);
    void cancel();
    bool getValidity();

private:
    Id certificateId;
    Student* student;
    std::string purpose;
    Date issueDate;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_CERTIFICATE_H
