#include "deanoffice/certificate.h"
#include "deanoffice/employee.h"
#include "deanoffice/student.h"

namespace deanoffice {

Certificate::Certificate()
    : certificateId(),
      student(),
      purpose(),
      issueDate()
{}

void Certificate::issue() {
}

void Certificate::print() {
}

void Certificate::sign(Employee* author) {
    (void)author;
}

void Certificate::cancel() {
}

bool Certificate::getValidity() {
    return {};
}

}  // namespace deanoffice
