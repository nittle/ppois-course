#include "warehouse/carrier.h"

#include "warehouse/shipment.h"
#include "warehouse/truck.h"

#include "warehouse/exceptions.h"

namespace warehouse {

Carrier::Carrier()
    : carrierId(),
      name(),
      rating(),
      contractEnd(),
      trucks()
{}

void Carrier::assignTruck(Truck* truck) {
    if (truck == nullptr) {
        return;  // null-грузовик не добавляется в автопарк
    }
    trucks.push_back(truck);
}

void Carrier::assignShipment(Shipment* shipment) {
    if (shipment == nullptr) {
        throw InvalidShipmentException("Cannot assign a null shipment to carrier " + name);
    }
    if (!shipment->isReady()) {
        throw InvalidShipmentException("Shipment is not ready for carrier " + name);
    }
}

double Carrier::calculateCost(double distanceKm) const {
    // Базовый тариф 30 ₽/км плюс 500 ₽ за каждый грузовик автопарка
    return 30.0 * distanceKm + 500.0 * static_cast<double>(trucks.size());
}

bool Carrier::isAvailable() const {
    for (Truck* truck : trucks) {
        if (truck != nullptr && truck->getStatus() == TruckStatus::Empty) {
            return true;
        }
    }
    return false;
}

void Carrier::renewContract(const Date& newEnd) {
    contractEnd = newEnd;
}

}  // namespace warehouse
