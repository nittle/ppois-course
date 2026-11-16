#include "warehouse/serial_item.h"

#include "warehouse/exceptions.h"

namespace warehouse {

SerialItem::SerialItem()
    : serialId(),
      product(),
      batch(),
      serialNumber(),
      status(),
      registeredAt()
{}

void SerialItem::registerItem() {
    if (serialNumber.empty()) {
        throw InvalidProductDataException("Cannot register a serial item without a serial number");
    }
    // Регистрация вводит единицу в оборот: она становится доступной на складе.
    status = SerialStatus::InStock;
}

void SerialItem::deactivate() {
    status = SerialStatus::Deactivated;
}

bool SerialItem::isAvailable() const {
    return status == SerialStatus::InStock;
}

void SerialItem::setStatus(SerialStatus newStatus) {
    status = newStatus;
}

std::string SerialItem::getSerial() const {
    return serialNumber;
}

}  // namespace warehouse
