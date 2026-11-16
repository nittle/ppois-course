#ifndef WAREHOUSE_WAREHOUSE_H
#define WAREHOUSE_WAREHOUSE_H

#include <string>
#include <vector>

#include "warehouse/common/types.h"

namespace warehouse {

class Address;
class StorageZone;
class Dock;
class Employee;

class Warehouse {
public:
    Warehouse();

    void addZone(StorageZone* zone);
    void removeZone(StorageZone* zone);
    void addDock(Dock* dock);
    void addEmployee(Employee* worker);
    double getUtilization() const;
    bool isFull() const;
    StorageZone* findZone(const std::string& zoneName) const;
    std::string getName() const;

private:
    Id warehouseId;
    std::string name;
    Address* address;
    std::vector<StorageZone*> zones;
    std::vector<Dock*> docks;
    std::vector<Employee*> staff;
    double capacityKg;
};

}  // namespace warehouse

#endif  // WAREHOUSE_WAREHOUSE_H
