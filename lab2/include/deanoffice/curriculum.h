#ifndef DEANOFFICE_CURRICULUM_H
#define DEANOFFICE_CURRICULUM_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class AcademicYear;
class CurriculumItem;
class Specialty;
class Subject;

class Curriculum {
public:
    Curriculum();

    void addItem(CurriculumItem* item);
    void removeItem(CurriculumItem* item);
    bool validate();
    int calculateCredits();
    void approve(const Date& date);
    Subject* findSubject(const std::string& name);

private:
    Id curriculumId;
    Specialty* specialty;
    AcademicYear* academicYear;
    std::vector<CurriculumItem*> items;
    int totalCredits;
    Date approvalDate;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_CURRICULUM_H
