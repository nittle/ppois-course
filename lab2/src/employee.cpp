#include "deanoffice/employee.h"
#include "deanoffice/department.h"

namespace deanoffice {

Employee::Employee()
    : employeeId(),
      hireDate(),
      position(),
      salary(),
      experience(),
      department()
{}

void Employee::promote(const std::string& newPosition) {
    (void)newPosition;
}

double Employee::calculateSalary() {
    return {};
}

void Employee::takeVacation(int days) {
    (void)days;
}

void Employee::retire() {
}

void Employee::transferToDepartment(Department* department) {
    (void)department;
}

}  // namespace deanoffice
