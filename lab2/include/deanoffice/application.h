#ifndef DEANOFFICE_APPLICATION_H
#define DEANOFFICE_APPLICATION_H

#include "deanoffice/common/types.h"
#include "deanoffice/document.h"

namespace deanoffice {

class Employee;
class Student;

class Application : public Document {
public:
    Application();

    void submit();
    void approve(Employee* reviewer);
    void reject(const std::string& reason);
    void withdraw();
    void assignReviewer(Employee* reviewer);
    std::string getStatus();

private:
    Id applicationId;
    Student* student;
    std::string type;
    std::string text;
    std::string status;
    Date submissionDate;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_APPLICATION_H
