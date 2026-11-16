#ifndef WAREHOUSE_FORKLIFT_H
#define WAREHOUSE_FORKLIFT_H

#include <string>
#include <vector>

#include "warehouse/common/types.h"

namespace warehouse {

class ForkliftOperator;
class MaintenanceRecord;

class Forklift {
public:
    Forklift();

    bool lift(double weightKg);
    bool isAvailable() const;
    void reportBreakdown();
    void addHours(double hours);
    void assignOperator(ForkliftOperator* op);
    void addMaintenanceRecord(MaintenanceRecord* record);

private:
    Id forkliftId;
    std::string model;
    std::string serialNumber;
    double maxCapacityKg;
    EquipmentStatus status;
    double hoursWorked;
    ForkliftOperator* assignedOperator;
    std::vector<MaintenanceRecord*> maintenance;
};

}  // namespace warehouse

#endif  // WAREHOUSE_FORKLIFT_H
