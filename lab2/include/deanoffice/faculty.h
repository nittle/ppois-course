#ifndef DEANOFFICE_FACULTY_H
#define DEANOFFICE_FACULTY_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class Dean;
class Department;
class Report;
class Specialty;
class Student;

class Faculty {
public:
    Faculty();

    void addDepartment(Department* department);
    int countStudents();
    Student* findStudent(const std::string& studentId);
    void holdMeeting(const std::string& agenda);
    void assignDean(Dean* dean);
    Report* generateReport();

private:
    Id facultyId;
    std::string name;
    Dean* dean;
    std::vector<Department*> departments;
    std::vector<Specialty*> specialties;
    int studentsCount;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_FACULTY_H
