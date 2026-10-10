#ifndef DEANOFFICE_BACHELOR_STUDENT_H
#define DEANOFFICE_BACHELOR_STUDENT_H

#include "deanoffice/common/types.h"
#include "deanoffice/student.h"

namespace deanoffice {

class Specialty;

class BachelorStudent : public Student {
public:
    BachelorStudent();

    void chooseSpecialty(Specialty* specialty);
    bool defendThesis();
    void applyForMaster();
    std::string getQualification();

private:
    Specialty* specialty;
    std::string bachelorProgram;
    int graduationYear;
    std::string thesisTopic;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_BACHELOR_STUDENT_H
