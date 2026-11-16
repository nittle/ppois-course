#include "warehouse/rack.h"

#include "warehouse/shelf.h"

#include "warehouse/exceptions.h"

namespace warehouse {

Rack::Rack()
    : rackId(),
      code(),
      aisle(),
      shelves(),
      maxLoadKg()
{}

void Rack::addShelf(Shelf* shelf) {
    if (shelf == nullptr) {
        throw WarehouseException("Cannot add a null shelf to rack " + code);
    }
    for (Shelf* existing : shelves) {
        if (existing == shelf) {
            throw WarehouseException("Shelf is already attached to rack " + code);
        }
    }
    shelves.push_back(shelf);
}

void Rack::removeShelf(Shelf* shelf) {
    if (shelf == nullptr) {
        throw WarehouseException("Cannot remove a null shelf from rack " + code);
    }
    for (auto it = shelves.begin(); it != shelves.end(); ++it) {
        if (*it == shelf) {
            shelves.erase(it);
            return;
        }
    }
}

Shelf* Rack::getShelf(int level) const {
    if (level < 0 || static_cast<std::size_t>(level) >= shelves.size()) {
        return nullptr;
    }
    return shelves[static_cast<std::size_t>(level)];
}

double Rack::getFreeLoad() const {
    double reservedKg = 0.0;
    for (Shelf* shelf : shelves) {
        if (shelf != nullptr) {
            reservedKg += shelf->getMaxWeight();
        }
    }
    return maxLoadKg - reservedKg;
}

bool Rack::isFull() const {
    return getFreeLoad() <= 0.0;
}

std::string Rack::getCode() const {
    return code;
}

double Rack::getMaxLoad() const {
    return maxLoadKg;
}

}  // namespace warehouse
