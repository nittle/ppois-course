#ifndef WAREHOUSE_PICKER_H
#define WAREHOUSE_PICKER_H

#include "warehouse/employee.h"

namespace warehouse {

class StorageZone;
class Shift;

class Picker : public Employee {
public:
    Picker();

    void completeTask();
    double getEfficiency() const;
    void assignZone(StorageZone* zone);
    void resetCounter();

private:
    double efficiency;
    StorageZone* assignedZone;
    int tasksCompleted;
    Shift* shift;
};

}  // namespace warehouse

#endif  // WAREHOUSE_PICKER_H
