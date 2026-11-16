#include "warehouse/picker.h"

#include "warehouse/exceptions.h"
#include "warehouse/shift.h"
#include "warehouse/storage_zone.h"

namespace warehouse {

Picker::Picker()
    : Employee(),
      efficiency(),
      assignedZone(),
      tasksCompleted(),
      shift()
{}

void Picker::completeTask() {
    if (!isActive()) {
        throw WorkerNotAvailableException("Inactive picker cannot complete tasks");
    }
    ++tasksCompleted;
}

double Picker::getEfficiency() const {
    return efficiency;
}

void Picker::assignZone(StorageZone* zone) {
    assignedZone = zone;
}

void Picker::resetCounter() {
    tasksCompleted = 0;
}

}  // namespace warehouse
