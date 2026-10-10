#ifndef DEANOFFICE_DEAN_OFFICE_H
#define DEANOFFICE_DEAN_OFFICE_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class AcademicYear;
class Certificate;
class Dean;
class Document;
class Employee;
class Faculty;
class Order;
class OrderType;
class Report;
class Student;
class StudentGroup;

class DeanOffice {
public:
    DeanOffice();

    void admitStudent(Student* student);
    void expelStudent(Student* student);
    Student* findStudent(const std::string& studentId);
    Order* registerOrder(OrderType* type, const std::string& content);
    Certificate* issueCertificate(Student* student, const std::string& purpose);
    void assignGroup(Student* student, StudentGroup* group);
    Report* generateReport(const std::string& period);
    void transferStudent(Student* student, StudentGroup* target);

private:
    Id officeId;
    Faculty* faculty;
    Dean* dean;
    std::vector<Employee*> employees;
    std::vector<Document*> documents;
    int studentsCount;
    AcademicYear* academicYear;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_DEAN_OFFICE_H
