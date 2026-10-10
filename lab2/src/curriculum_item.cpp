#include "deanoffice/curriculum_item.h"
#include "deanoffice/semester.h"
#include "deanoffice/subject.h"

namespace deanoffice {

CurriculumItem::CurriculumItem()
    : itemId(),
      subject(),
      semester(),
      hours(),
      controlForm()
{}

void CurriculumItem::changeHours(int hours) {
    (void)hours;
}

void CurriculumItem::setControlForm(ControlForm form) {
    (void)form;
}

Subject* CurriculumItem::getSubject() {
    return {};
}

bool CurriculumItem::validate() {
    return {};
}

}  // namespace deanoffice
