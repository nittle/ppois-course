#ifndef DEANOFFICE_DEAN_H
#define DEANOFFICE_DEAN_H

#include "deanoffice/common/types.h"
#include "deanoffice/employee.h"

namespace deanoffice {

class Curriculum;
class DeputyDean;
class Faculty;
class Order;
class ScholarshipType;
class Student;

class Dean : public Employee {
public:
    Dean();

    void signOrder(Order* order);
    void approveCurriculum(Curriculum* curriculum);
    void expelStudent(Student* student);
    void admitStudent(Student* student);
    void awardScholarship(Student* student, ScholarshipType* type);
    void holdFacultyMeeting(const std::string& agenda);

private:
    Faculty* faculty;
    Date termStart;
    std::string signature;
    std::string receptionHours;
    DeputyDean* deputy;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_DEAN_H
