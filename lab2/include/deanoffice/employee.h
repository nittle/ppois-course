#ifndef DEANOFFICE_EMPLOYEE_H
#define DEANOFFICE_EMPLOYEE_H

#include "deanoffice/common/types.h"
#include "deanoffice/person.h"

namespace deanoffice {

class Department;

class Employee : public Person {
public:
    Employee();

    void promote(const std::string& newPosition);
    double calculateSalary();
    void takeVacation(int days);
    void retire();
    void transferToDepartment(Department* department);

private:
    Id employeeId;
    Date hireDate;
    std::string position;
    double salary;
    int experience;
    Department* department;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_EMPLOYEE_H
