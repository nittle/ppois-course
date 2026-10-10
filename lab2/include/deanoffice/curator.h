#ifndef DEANOFFICE_CURATOR_H
#define DEANOFFICE_CURATOR_H

#include "deanoffice/common/types.h"
#include "deanoffice/employee.h"

namespace deanoffice {

class Student;
class StudentGroup;

class Curator : public Employee {
public:
    Curator();

    void holdMeeting(const std::string& topic);
    void monitorProgress(Student* student);
    void helpStudent(Student* student, const std::string& issue);
    void contactParents(Student* student, const std::string& message);
    void organizeEvent(const std::string& name);

private:
    StudentGroup* group;
    int studentsCount;
    int meetingsHeld;
    int contactHours;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_CURATOR_H
