#ifndef DEANOFFICE_STUDY_DIRECTION_H
#define DEANOFFICE_STUDY_DIRECTION_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class Specialty;

class StudyDirection {
public:
    StudyDirection();

    void addSpecialty(Specialty* specialty);
    std::vector<Specialty*> getSpecialties();
    bool validateCode(const std::string& code);
    int countStudents();

private:
    std::string code;
    std::string name;
    std::vector<Specialty*> specialties;
    DegreeLevel degreeLevel;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_STUDY_DIRECTION_H
