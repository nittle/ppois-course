#include "warehouse/supervisor.h"

#include <algorithm>

#include "warehouse/exceptions.h"
#include "warehouse/inventory_count.h"
#include "warehouse/task.h"

namespace warehouse {

Supervisor::Supervisor()
    : Employee(),
      team(),
      shift(),
      overrideCount(),
      permissionLevel()
{}

void Supervisor::approveOverride() {
    ++overrideCount;
}

void Supervisor::assignTask(Task* task, Employee* worker) {
    if (task == nullptr) {
        throw TaskNotFoundException("Cannot assign a null task");
    }
    task->assign(worker);
}

bool Supervisor::reviewCount(InventoryCount* count) {
    if (count == nullptr) {
        return false;
    }
    return !count->hasDiscrepancy();
}

void Supervisor::addTeamMember(Employee* member) {
    if (member == nullptr) {
        throw WarehouseException("Cannot add a null team member");
    }
    if (std::find(team.begin(), team.end(), member) == team.end()) {
        team.push_back(member);
    }
}

}  // namespace warehouse
