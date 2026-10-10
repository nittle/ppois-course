#ifndef DEANOFFICE_PAYMENT_H
#define DEANOFFICE_PAYMENT_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class StudyContract;

class Payment {
public:
    Payment();

    void process();
    void refund(double amount);
    bool validate();
    std::string getReceipt();
    std::vector<Payment*> split(double amount);

private:
    Id paymentId;
    StudyContract* contract;
    double amount;
    Date date;
    PaymentMethod method;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_PAYMENT_H
