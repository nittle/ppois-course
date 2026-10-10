#ifndef DEANOFFICE_STUDENT_GROUP_H
#define DEANOFFICE_STUDENT_GROUP_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class Curator;
class Specialty;
class Student;

class StudentGroup {
public:
    StudentGroup();

    void addStudent(Student* student);
    void removeStudent(Student* student);
    Student* getHeadman();
    int countStudents();
    void promoteToNextCourse();
    void expelMember(Student* student);
    void transferMember(Student* student, StudentGroup* target);

private:
    Id groupId;
    std::string name;
    int courseNumber;
    Curator* curator;
    std::vector<Student*> students;
    Specialty* specialty;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_STUDENT_GROUP_H
