#ifndef WAREHOUSE_SHIFT_H
#define WAREHOUSE_SHIFT_H

#include <string>
#include <vector>

#include "warehouse/common/types.h"

namespace warehouse {

class Employee;

class Shift {
public:
    Shift();

    void addWorker(Employee* worker);
    void removeWorker(Employee* worker);
    double getHours() const;
    bool overlaps(const Shift& other) const;
    bool isNightShift() const;

private:
    Id shiftId;
    std::string name;
    int startHour;
    int endHour;
    std::vector<Employee*> workers;
    int workDays;
};

}  // namespace warehouse

#endif  // WAREHOUSE_SHIFT_H
