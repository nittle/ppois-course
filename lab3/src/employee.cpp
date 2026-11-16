#include "warehouse/employee.h"

#include "warehouse/address.h"
#include "warehouse/exceptions.h"

namespace warehouse {

Employee::Employee()
    : employeeId(),
      firstName(),
      lastName(),
      hireDate(),
      position(),
      salary(),
      phone(),
      active(true),
      homeAddress()
{}

std::string Employee::getFullName() const {
    if (firstName.empty() && lastName.empty()) {
        return {};
    }
    if (firstName.empty()) {
        return lastName;
    }
    if (lastName.empty()) {
        return firstName;
    }
    return firstName + " " + lastName;
}

void Employee::deactivate() {
    active = false;
}

void Employee::changePhone(const std::string& newPhone) {
    if (newPhone.empty()) {
        throw WarehouseException("Phone number cannot be empty for employee " + std::to_string(employeeId));
    }
    phone = newPhone;
}

int Employee::yearsOfWork(const Date& today) const {
    int years = today.year - hireDate.year;
    if (today.month < hireDate.month ||
        (today.month == hireDate.month && today.day < hireDate.day)) {
        --years;
    }
    return years > 0 ? years : 0;
}

std::string Employee::getInitials() const {
    std::string initials;
    if (!firstName.empty()) {
        initials += firstName[0];
        initials += '.';
    }
    if (!lastName.empty()) {
        initials += lastName[0];
        initials += '.';
    }
    return initials;
}

bool Employee::isActive() const {
    return active;
}

Id Employee::getEmployeeId() const {
    return employeeId;
}

}  // namespace warehouse
