#ifndef DEANOFFICE_DEPUTY_DEAN_H
#define DEANOFFICE_DEPUTY_DEAN_H

#include "deanoffice/common/types.h"
#include "deanoffice/employee.h"

namespace deanoffice {

class Application;
class Dean;
class Student;
class StudentGroup;

class DeputyDean : public Employee {
public:
    DeputyDean();

    void reviewApplication(Application* application);
    void resolveConflict(Student* student, const std::string& issue);
    int controlAttendance(StudentGroup* group);
    void issuePermit(Student* student, const std::string& reason);
    void reportToDean();

private:
    std::string responsibilityArea;
    Dean* dean;
    std::vector<StudentGroup*> delegatedGroups;
    Date termEnd;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_DEPUTY_DEAN_H
