#ifndef WAREHOUSE_SUPERVISOR_H
#define WAREHOUSE_SUPERVISOR_H

#include <vector>

#include "warehouse/employee.h"

namespace warehouse {

class Shift;
class Task;
class InventoryCount;

class Supervisor : public Employee {
public:
    Supervisor();

    void approveOverride();
    void assignTask(Task* task, Employee* worker);
    bool reviewCount(InventoryCount* count);
    void addTeamMember(Employee* member);

private:
    std::vector<Employee*> team;
    Shift* shift;
    int overrideCount;
    int permissionLevel;
};

}  // namespace warehouse

#endif  // WAREHOUSE_SUPERVISOR_H
