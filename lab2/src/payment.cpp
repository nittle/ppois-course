#include "deanoffice/payment.h"
#include "deanoffice/study_contract.h"

namespace deanoffice {

Payment::Payment()
    : paymentId(),
      contract(),
      amount(),
      date(),
      method()
{}

void Payment::process() {
}

void Payment::refund(double amount) {
    (void)amount;
}

bool Payment::validate() {
    return {};
}

std::string Payment::getReceipt() {
    return {};
}

std::vector<Payment*> Payment::split(double amount) {
    (void)amount;
    return {};
}

}  // namespace deanoffice
