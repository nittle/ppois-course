#ifndef WAREHOUSE_EMPLOYEE_H
#define WAREHOUSE_EMPLOYEE_H

#include <string>

#include "warehouse/common/types.h"

namespace warehouse {

class Address;

class Employee {
public:
    Employee();

    std::string getFullName() const;
    void deactivate();
    void changePhone(const std::string& newPhone);
    int yearsOfWork(const Date& today) const;
    std::string getInitials() const;
    bool isActive() const;
    Id getEmployeeId() const;

private:
    Id employeeId;
    std::string firstName;
    std::string lastName;
    Date hireDate;
    std::string position;
    double salary;
    std::string phone;
    bool active;
    Address* homeAddress;
};

}  // namespace warehouse

#endif  // WAREHOUSE_EMPLOYEE_H
