#include "warehouse/shelf.h"

#include "warehouse/bin.h"

#include "warehouse/exceptions.h"

namespace warehouse {

Shelf::Shelf()
    : shelfId(),
      rack(),
      level(),
      bins(),
      maxWeightKg()
{}

void Shelf::addBin(Bin* bin) {
    if (bin == nullptr) {
        throw WarehouseException("Cannot add a null bin to a shelf");
    }
    for (Bin* existing : bins) {
        if (existing == bin) {
            throw WarehouseException("Bin is already attached to this shelf");
        }
    }
    bins.push_back(bin);
}

Bin* Shelf::getBin(int index) const {
    if (index < 0 || static_cast<std::size_t>(index) >= bins.size()) {
        return nullptr;
    }
    return bins[static_cast<std::size_t>(index)];
}

int Shelf::countFreeBins() const {
    int freeCount = 0;
    for (Bin* bin : bins) {
        if (bin != nullptr && bin->isAvailable()) {
            ++freeCount;
        }
    }
    return freeCount;
}

bool Shelf::isFree() const {
    return countFreeBins() > 0;
}

double Shelf::getFreeWeight() const {
    double usedKg = 0.0;
    for (Bin* bin : bins) {
        if (bin != nullptr) {
            usedKg += bin->getMaxWeight() - bin->getFreeCapacity();
        }
    }
    return maxWeightKg - usedKg;
}

double Shelf::getMaxWeight() const {
    return maxWeightKg;
}

}  // namespace warehouse
