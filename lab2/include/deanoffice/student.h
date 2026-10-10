#ifndef DEANOFFICE_STUDENT_H
#define DEANOFFICE_STUDENT_H

#include "deanoffice/common/types.h"
#include "deanoffice/person.h"

namespace deanoffice {

class Certificate;
class StudentGroup;

class Student : public Person {
public:
    Student();

    void enroll();
    void expel();
    void transferToGroup(StudentGroup* group);
    double calculateGPA();
    bool hasAcademicDebt();
    Certificate* requestCertificate(const std::string& purpose);
    void changeStatus(StudentStatus status);

private:
    Id studentId;
    std::string recordBookNumber;
    Date enrollmentDate;
    StudentStatus status;
    double gpa;
    int currentCourse;
    StudentGroup* group;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_STUDENT_H
