#ifndef DEANOFFICE_STUDY_CONTRACT_H
#define DEANOFFICE_STUDY_CONTRACT_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class Payment;
class Student;

class StudyContract {
public:
    StudyContract();

    void sign();
    void registerPayment(Payment* payment);
    double calculateDebt();
    void terminate();
    void renew(const Date& newEndDate);

private:
    Id contractId;
    Student* student;
    double amount;
    Date startDate;
    Date endDate;
    double paid;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_STUDY_CONTRACT_H
