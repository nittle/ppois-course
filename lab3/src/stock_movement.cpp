#include "warehouse/stock_movement.h"

#include <iomanip>
#include <sstream>

#include "warehouse/bin.h"
#include "warehouse/employee.h"
#include "warehouse/exceptions.h"

namespace warehouse {

namespace {

const char* movementTypeName(MovementType type) {
    switch (type) {
        case MovementType::Receipt: return "Receipt";
        case MovementType::Shipment: return "Shipment";
        case MovementType::Transfer: return "Transfer";
        case MovementType::Adjustment: return "Adjustment";
        case MovementType::Return: return "Return";
    }
    return "Unknown";
}

}  // namespace

StockMovement::StockMovement()
    : movementId(),
      item(),
      movementType(),
      quantity(),
      fromBin(),
      toBin(),
      timestamp(),
      performer(),
      reason()
{}

void StockMovement::validate() const {
    if (quantity <= 0.0) {
        throw InvalidMovementException("Movement #" + std::to_string(movementId) +
                                       " must have a positive quantity, got " + std::to_string(quantity));
    }
    if (fromBin == nullptr && toBin == nullptr) {
        throw InvalidMovementException("Movement #" + std::to_string(movementId) +
                                       " must specify a source or a destination bin");
    }
}

bool StockMovement::isIncoming() const {
    return movementType == MovementType::Receipt || movementType == MovementType::Return;
}

bool StockMovement::isOutgoing() const {
    return movementType == MovementType::Shipment;
}

std::string StockMovement::describe() const {
    std::ostringstream out;
    out << movementTypeName(movementType) << " #" << movementId;
    out << ": " << std::fixed << std::setprecision(2) << quantity << " units";
    if (fromBin != nullptr) {
        out << " from bin #" << fromBin->getId();
    } else {
        out << " from <none>";
    }
    if (toBin != nullptr) {
        out << " to bin #" << toBin->getId();
    } else {
        out << " to <none>";
    }
    out << " on " << timestamp.toString();
    if (!reason.empty()) {
        out << " (" << reason << ")";
    }
    if (performer != nullptr) {
        out << " by " << performer->getFullName();
    }
    return out.str();
}

MovementType StockMovement::getOpposite() const {
    switch (movementType) {
        case MovementType::Receipt: return MovementType::Shipment;
        case MovementType::Shipment: return MovementType::Receipt;
        case MovementType::Return: return MovementType::Shipment;
        default: return movementType;  // Transfer и Adjustment противоположности не имеют
    }
}

InventoryItem* StockMovement::getItem() const {
    return item;
}

double StockMovement::getQuantity() const {
    return quantity;
}

Date StockMovement::getTimestamp() const {
    return timestamp;
}

}  // namespace warehouse
