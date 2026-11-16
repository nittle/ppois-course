#include "warehouse/forklift.h"

#include "warehouse/exceptions.h"

namespace warehouse {

Forklift::Forklift()
    : forkliftId(),
      model(),
      serialNumber(),
      maxCapacityKg(),
      status(),
      hoursWorked(),
      assignedOperator(),
      maintenance()
{}

bool Forklift::lift(double weightKg) {
    if (status != EquipmentStatus::Idle) {
        throw EquipmentUnavailableException(
            "Forklift is not idle (breakdown or work in progress) and cannot lift a load");
    }
    if (weightKg <= 0.0 || weightKg > maxCapacityKg) {
        return false;  // вес выходит за грузоподъёмность — груз не поднимается
    }
    status = EquipmentStatus::Working;
    return true;
}

bool Forklift::isAvailable() const {
    return status == EquipmentStatus::Idle;
}

void Forklift::reportBreakdown() {
    status = EquipmentStatus::Broken;
}

void Forklift::addHours(double hours) {
    if (hours <= 0.0) {
        return;  // неположительный наработка не учитывается
    }
    hoursWorked += hours;
}

void Forklift::assignOperator(ForkliftOperator* op) {
    assignedOperator = op;  // nullptr означает снятие оператора с погрузчика
}

void Forklift::addMaintenanceRecord(MaintenanceRecord* record) {
    if (record == nullptr) {
        return;  // null-запись ТО не добавляется
    }
    maintenance.push_back(record);
}

}  // namespace warehouse
