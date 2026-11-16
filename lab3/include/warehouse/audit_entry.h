#ifndef WAREHOUSE_AUDIT_ENTRY_H
#define WAREHOUSE_AUDIT_ENTRY_H

#include <string>

#include "warehouse/common/types.h"

namespace warehouse {

class Employee;

class AuditEntry {
public:
    AuditEntry();

    std::string describe() const;
    bool belongsTo(const Employee* employee) const;
    bool isSameDay(const Date& other) const;
    Employee* getActor() const;

private:
    Id entryId;
    Date timestamp;
    Employee* actor;
    std::string action;
    std::string details;
};

}  // namespace warehouse

#endif  // WAREHOUSE_AUDIT_ENTRY_H
