#ifndef DEANOFFICE_CURRICULUM_ITEM_H
#define DEANOFFICE_CURRICULUM_ITEM_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class Semester;
class Subject;

class CurriculumItem {
public:
    CurriculumItem();

    void changeHours(int hours);
    void setControlForm(ControlForm form);
    Subject* getSubject();
    bool validate();

private:
    Id itemId;
    Subject* subject;
    Semester* semester;
    int hours;
    ControlForm controlForm;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_CURRICULUM_ITEM_H
