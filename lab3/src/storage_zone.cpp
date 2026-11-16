#include "warehouse/storage_zone.h"

#include "warehouse/rack.h"

#include "warehouse/exceptions.h"

namespace warehouse {

namespace {

constexpr int kMaxRacksPerZone = 50;

}  // namespace

StorageZone::StorageZone()
    : zoneId(),
      name(),
      zoneType(),
      racks(),
      minTemp(),
      maxTemp(),
      capacityKg()
{}

void StorageZone::addRack(Rack* rack) {
    if (rack == nullptr) {
        throw WarehouseException("Cannot add a null rack to storage zone " + name);
    }
    if (static_cast<int>(racks.size()) >= kMaxRacksPerZone) {
        throw OverCapacityException("Storage zone " + name + " already holds the maximum of " +
                                    std::to_string(kMaxRacksPerZone) + " racks");
    }
    for (Rack* existing : racks) {
        if (existing == rack) {
            throw WarehouseException("Rack " + rack->getCode() +
                                     " is already attached to storage zone " + name);
        }
    }
    racks.push_back(rack);
}

void StorageZone::removeRack(Rack* rack) {
    if (rack == nullptr) {
        throw WarehouseException("Cannot remove a null rack from storage zone " + name);
    }
    for (auto it = racks.begin(); it != racks.end(); ++it) {
        if (*it == rack) {
            racks.erase(it);
            return;
        }
    }
}

Rack* StorageZone::findRack(const std::string& rackCode) const {
    if (rackCode.empty()) {
        return nullptr;
    }
    for (Rack* rack : racks) {
        if (rack != nullptr && rack->getCode() == rackCode) {
            return rack;
        }
    }
    return nullptr;
}

double StorageZone::getUtilization() const {
    if (capacityKg <= 0.0) {
        return 0.0;
    }
    double usedKg = 0.0;
    for (Rack* rack : racks) {
        if (rack != nullptr) {
            usedKg += rack->getMaxLoad() - rack->getFreeLoad();
        }
    }
    return usedKg / capacityKg;
}

bool StorageZone::isClimateControlled() const {
    return zoneType == ZoneType::Cold || zoneType == ZoneType::Frozen;
}

double StorageZone::getFreeCapacity() const {
    double usedKg = 0.0;
    for (Rack* rack : racks) {
        if (rack != nullptr) {
            usedKg += rack->getMaxLoad() - rack->getFreeLoad();
        }
    }
    double freeKg = capacityKg - usedKg;
    return freeKg > 0.0 ? freeKg : 0.0;
}

std::string StorageZone::getName() const {
    return name;
}

}  // namespace warehouse
