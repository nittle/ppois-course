#include "warehouse/shipment.h"

#include <string>

#include "warehouse/address.h"
#include "warehouse/customer.h"
#include "warehouse/product.h"
#include "warehouse/shipment_line.h"
#include "warehouse/truck.h"

#include "warehouse/exceptions.h"

namespace warehouse {

Shipment::Shipment()
    : shipmentId(),
      number(),
      customer(),
      carrier(),
      lines(),
      status(),
      shipDate(),
      destination(),
      totalWeight(),
      truck()
{}

void Shipment::addLine(ShipmentLine* line) {
    if (line == nullptr) {
        throw InvalidShipmentException("Cannot add a null line to shipment " + number);
    }
    if (status != ShipmentStatus::Draft) {
        throw InvalidShipmentException("Lines can only be added to a DRAFT shipment " + number);
    }
    lines.push_back(line);
}

void Shipment::dispatch() {
    if (status == ShipmentStatus::Cancelled) {
        throw InvalidShipmentException("Cancelled shipment " + number + " cannot be dispatched");
    }
    if (status == ShipmentStatus::Dispatched || status == ShipmentStatus::Delivered) {
        throw InvalidShipmentException("Shipment " + number + " is already dispatched");
    }
    if (!isReady()) {
        throw InvalidShipmentException("Shipment " + number + " is not fully picked and cannot be dispatched");
    }
    status = ShipmentStatus::Dispatched;
}

void Shipment::cancel() {
    if (status == ShipmentStatus::Dispatched || status == ShipmentStatus::Delivered) {
        throw InvalidShipmentException("Dispatched shipment " + number + " cannot be cancelled");
    }
    if (status == ShipmentStatus::Cancelled) {
        throw InvalidShipmentException("Shipment " + number + " is already cancelled");
    }
    status = ShipmentStatus::Cancelled;
}

double Shipment::calculateWeight() const {
    double weight = 0.0;
    for (const ShipmentLine* line : lines) {
        if (line == nullptr || line->getProduct() == nullptr) {
            continue;
        }
        weight += line->getProduct()->getWeightKg() * line->getQuantity();
    }
    return weight;
}

bool Shipment::isReady() const {
    if (lines.empty()) {
        return false;
    }
    for (const ShipmentLine* line : lines) {
        if (line == nullptr || !line->isPicked()) {
            return false;
        }
    }
    return true;
}

void Shipment::loadTruck() {
    if (truck == nullptr) {
        throw InvalidShipmentException("Shipment " + number + " has no truck assigned");
    }
    // OverCapacityException из Truck::load пробрасывается как есть.
    truck->load(calculateWeight());
    totalWeight = calculateWeight();
    status = ShipmentStatus::Loaded;
}

std::string Shipment::printManifest() const {
    std::string manifest = "Shipment " + number + " dated " + shipDate.toString() + "\n";
    if (customer != nullptr) {
        manifest += "Customer: " + customer->getSummary() + "\n";
    }
    if (destination != nullptr) {
        manifest += "Destination: " + destination->format() + "\n";
    }
    manifest += "Lines: " + std::to_string(lines.size()) + "\n";
    for (const ShipmentLine* line : lines) {
        if (line == nullptr) {
            continue;
        }
        manifest += "  - ";
        manifest += line->getProduct() != nullptr ? line->getProduct()->describe() : "unknown product";
        manifest += " x " + std::to_string(line->getQuantity()) + "\n";
    }
    manifest += "Total weight: " + std::to_string(calculateWeight()) + " kg\n";
    return manifest;
}

}  // namespace warehouse
