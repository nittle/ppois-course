#include "deanoffice/study_contract.h"
#include "deanoffice/payment.h"
#include "deanoffice/student.h"

namespace deanoffice {

StudyContract::StudyContract()
    : contractId(),
      student(),
      amount(),
      startDate(),
      endDate(),
      paid()
{}

void StudyContract::sign() {
}

void StudyContract::registerPayment(Payment* payment) {
    (void)payment;
}

double StudyContract::calculateDebt() {
    return {};
}

void StudyContract::terminate() {
}

void StudyContract::renew(const Date& newEndDate) {
    (void)newEndDate;
}

}  // namespace deanoffice
