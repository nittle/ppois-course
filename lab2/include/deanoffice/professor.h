#ifndef DEANOFFICE_PROFESSOR_H
#define DEANOFFICE_PROFESSOR_H

#include "deanoffice/common/types.h"
#include "deanoffice/teacher.h"

namespace deanoffice {

class Department;
class Lesson;
class PhDStudent;

class Professor : public Teacher {
public:
    Professor();

    void deliverLecture(Lesson* lesson);
    void supervisePhD(PhDStudent* student);
    void publishMonograph(const std::string& title);
    void chairDepartment(Department* department);

private:
    std::string scientificSchool;
    int publications;
    std::vector<PhDStudent*> doctoralStudents;
    int lectureHours;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_PROFESSOR_H
