#include "deanoffice/credit.h"
#include "deanoffice/student.h"
#include "deanoffice/subject.h"

namespace deanoffice {

Credit::Credit()
    : creditId(),
      student(),
      subject(),
      passed()
{}

void Credit::grant() {
}

void Credit::revoke() {
}

bool Credit::isPassed() {
    return {};
}

Date Credit::getExamDate() {
    return {};
}

}  // namespace deanoffice
