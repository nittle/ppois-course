#include "deanoffice/deputy_dean.h"
#include "deanoffice/application.h"
#include "deanoffice/dean.h"
#include "deanoffice/student.h"
#include "deanoffice/student_group.h"

namespace deanoffice {

DeputyDean::DeputyDean()
    : responsibilityArea(),
      dean(),
      delegatedGroups(),
      termEnd()
{}

void DeputyDean::reviewApplication(Application* application) {
    (void)application;
}

void DeputyDean::resolveConflict(Student* student, const std::string& issue) {
    (void)student;
    (void)issue;
}

int DeputyDean::controlAttendance(StudentGroup* group) {
    (void)group;
    return {};
}

void DeputyDean::issuePermit(Student* student, const std::string& reason) {
    (void)student;
    (void)reason;
}

void DeputyDean::reportToDean() {
}

}  // namespace deanoffice
