#include "warehouse/maintenance_record.h"

#include "warehouse/exceptions.h"

namespace warehouse {

MaintenanceRecord::MaintenanceRecord()
    : recordId(),
      forklift(),
      maintenanceDate(),
      maintenanceType(),
      cost(),
      technicianName(),
      downtimeHours()
{}

void MaintenanceRecord::close() {
    // Работу может закрыть только указанный техник: запись без
    // исполнителя считается незавершённой и закрыться не может.
    if (technicianName.empty()) {
        throw EquipmentUnavailableException(
            "Maintenance record cannot be closed without a technician");
    }
}

double MaintenanceRecord::getCost() const {
    return cost;
}

bool MaintenanceRecord::isEmergency() const {
    return maintenanceType == MaintenanceType::Repair;
}

}  // namespace warehouse
