#include "warehouse/warehouse.h"

#include "warehouse/storage_zone.h"

#include "warehouse/exceptions.h"

namespace warehouse {

Warehouse::Warehouse()
    : warehouseId(),
      name(),
      address(),
      zones(),
      docks(),
      staff(),
      capacityKg()
{}

void Warehouse::addZone(StorageZone* zone) {
    if (zone == nullptr) {
        throw WarehouseException("Cannot add a null storage zone to warehouse " + name);
    }
    for (StorageZone* existing : zones) {
        if (existing == zone) {
            throw WarehouseException("Storage zone " + zone->getName() +
                                     " is already registered in warehouse " + name);
        }
    }
    zones.push_back(zone);
}

void Warehouse::removeZone(StorageZone* zone) {
    if (zone == nullptr) {
        throw WarehouseException("Cannot remove a null storage zone from warehouse " + name);
    }
    for (auto it = zones.begin(); it != zones.end(); ++it) {
        if (*it == zone) {
            zones.erase(it);
            return;
        }
    }
}

void Warehouse::addDock(Dock* dock) {
    if (dock == nullptr) {
        throw WarehouseException("Cannot add a null dock to warehouse " + name);
    }
    for (Dock* existing : docks) {
        if (existing == dock) {
            throw WarehouseException("Dock is already attached to warehouse " + name);
        }
    }
    docks.push_back(dock);
}

void Warehouse::addEmployee(Employee* worker) {
    if (worker == nullptr) {
        throw WarehouseException("Cannot add a null employee to warehouse " + name);
    }
    for (Employee* existing : staff) {
        if (existing == worker) {
            throw WarehouseException("Employee is already on the staff of warehouse " + name);
        }
    }
    staff.push_back(worker);
}

double Warehouse::getUtilization() const {
    if (zones.empty()) {
        return 0.0;
    }
    double total = 0.0;
    for (StorageZone* zone : zones) {
        if (zone != nullptr) {
            total += zone->getUtilization();
        }
    }
    return total / static_cast<double>(zones.size());
}

bool Warehouse::isFull() const {
    return getUtilization() >= 1.0;
}

StorageZone* Warehouse::findZone(const std::string& zoneName) const {
    if (zoneName.empty()) {
        return nullptr;
    }
    for (StorageZone* zone : zones) {
        if (zone != nullptr && zone->getName() == zoneName) {
            return zone;
        }
    }
    return nullptr;
}

std::string Warehouse::getName() const {
    return name;
}

}  // namespace warehouse
