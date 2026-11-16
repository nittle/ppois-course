#include "warehouse/forklift_operator.h"

#include "warehouse/exceptions.h"
#include "warehouse/forklift.h"

namespace warehouse {

ForkliftOperator::ForkliftOperator()
    : Employee(),
      licenseNumber(),
      certifiedUntil(),
      forklift(),
      loadsHandled()
{}

void ForkliftOperator::operateForklift(Forklift* machine) {
    if (machine == nullptr) {
        throw EquipmentUnavailableException("Cannot operate a null forklift");
    }
    if (!machine->isAvailable()) {
        throw EquipmentUnavailableException("Forklift is unavailable or already assigned to another operator");
    }
    forklift = machine;
    machine->assignOperator(this);
}

void ForkliftOperator::renewCertification(const Date& newDate) {
    certifiedUntil = newDate;
}

bool ForkliftOperator::isCertified(const Date& today) const {
    return !(certifiedUntil < today);
}

void ForkliftOperator::handleLoad() {
    ++loadsHandled;
}

}  // namespace warehouse
