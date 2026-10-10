#ifndef DEANOFFICE_SPECIALTY_H
#define DEANOFFICE_SPECIALTY_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class Curriculum;
class Student;
class StudentGroup;
class StudyDirection;

class Specialty {
public:
    Specialty();

    void admitStudent(Student* student);
    Curriculum* getCurriculum();
    int countGraduates();
    void updateCode(const std::string& code);

private:
    std::string code;
    std::string name;
    StudyDirection* direction;
    std::vector<StudentGroup*> groups;
    std::string qualification;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_SPECIALTY_H
