#include "deanoffice/curriculum.h"
#include "deanoffice/academic_year.h"
#include "deanoffice/curriculum_item.h"
#include "deanoffice/specialty.h"
#include "deanoffice/subject.h"

namespace deanoffice {

Curriculum::Curriculum()
    : curriculumId(),
      specialty(),
      academicYear(),
      items(),
      totalCredits(),
      approvalDate()
{}

void Curriculum::addItem(CurriculumItem* item) {
    (void)item;
}

void Curriculum::removeItem(CurriculumItem* item) {
    (void)item;
}

bool Curriculum::validate() {
    return {};
}

int Curriculum::calculateCredits() {
    return {};
}

void Curriculum::approve(const Date& date) {
    (void)date;
}

Subject* Curriculum::findSubject(const std::string& name) {
    (void)name;
    return {};
}

}  // namespace deanoffice
