#include "deanoffice/application.h"
#include "deanoffice/employee.h"
#include "deanoffice/student.h"

namespace deanoffice {

Application::Application()
    : applicationId(),
      student(),
      type(),
      text(),
      status(),
      submissionDate()
{}

void Application::submit() {
}

void Application::approve(Employee* reviewer) {
    (void)reviewer;
}

void Application::reject(const std::string& reason) {
    (void)reason;
}

void Application::withdraw() {
}

void Application::assignReviewer(Employee* reviewer) {
    (void)reviewer;
}

std::string Application::getStatus() {
    return {};
}

}  // namespace deanoffice
