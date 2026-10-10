#include "deanoffice/grade.h"
#include "deanoffice/student.h"
#include "deanoffice/subject.h"

namespace deanoffice {

Grade::Grade()
    : gradeId(),
      student(),
      subject(),
      value(),
      date()
{}

bool Grade::validate() {
    return {};
}

double Grade::toECTS() {
    return {};
}

bool Grade::isPositive() {
    return {};
}

void Grade::changeGrade(int value) {
    (void)value;
}

}  // namespace deanoffice
