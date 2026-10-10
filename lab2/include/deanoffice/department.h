#ifndef DEANOFFICE_DEPARTMENT_H
#define DEANOFFICE_DEPARTMENT_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class Subject;
class Teacher;

class Department {
public:
    Department();

    void addTeacher(Teacher* teacher);
    void assignSubject(Subject* subject);
    int countTeachingLoad();
    void holdSession(const std::string& topic);
    void electHead(Teacher* teacher);

private:
    Id departmentId;
    std::string name;
    Teacher* head;
    std::vector<Teacher*> teachers;
    std::vector<Subject*> subjects;
    std::string roomNumber;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_DEPARTMENT_H
