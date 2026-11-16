#ifndef WAREHOUSE_MAINTENANCE_RECORD_H
#define WAREHOUSE_MAINTENANCE_RECORD_H

#include <string>

#include "warehouse/common/types.h"

namespace warehouse {

class Forklift;

class MaintenanceRecord {
public:
    MaintenanceRecord();

    void close();
    double getCost() const;
    bool isEmergency() const;

private:
    Id recordId;
    Forklift* forklift;
    Date maintenanceDate;
    MaintenanceType maintenanceType;
    double cost;
    std::string technicianName;
    double downtimeHours;
};

}  // namespace warehouse

#endif  // WAREHOUSE_MAINTENANCE_RECORD_H
