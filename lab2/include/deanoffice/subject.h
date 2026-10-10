#ifndef DEANOFFICE_SUBJECT_H
#define DEANOFFICE_SUBJECT_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class Department;
class Teacher;

class Subject {
public:
    Subject();

    void changeHours(int hours);
    int countHours();
    void assignTeacher(Teacher* teacher);
    std::vector<Subject*> getPrerequisites();

private:
    Id subjectId;
    std::string name;
    int credits;
    int hours;
    ControlForm controlType;
    Department* department;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_SUBJECT_H
