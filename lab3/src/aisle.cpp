#include "warehouse/aisle.h"

#include "warehouse/rack.h"

#include "warehouse/exceptions.h"

namespace warehouse {

Aisle::Aisle()
    : aisleId(),
      letter(),
      zone(),
      racks(),
      lengthMeters()
{}

void Aisle::addRack(Rack* rack) {
    if (rack == nullptr) {
        throw WarehouseException("Cannot add a null rack to aisle " + letter);
    }
    for (Rack* existing : racks) {
        if (existing == rack) {
            throw WarehouseException("Rack is already attached to aisle " + letter);
        }
    }
    racks.push_back(rack);
}

Rack* Aisle::getRack(int index) const {
    if (index < 0 || static_cast<std::size_t>(index) >= racks.size()) {
        return nullptr;
    }
    return racks[static_cast<std::size_t>(index)];
}

int Aisle::countRacks() const {
    return static_cast<int>(racks.size());
}

double Aisle::getLength() const {
    return lengthMeters > 0.0 ? lengthMeters : 0.0;
}

}  // namespace warehouse
