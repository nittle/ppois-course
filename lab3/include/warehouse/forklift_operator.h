#ifndef WAREHOUSE_FORKLIFT_OPERATOR_H
#define WAREHOUSE_FORKLIFT_OPERATOR_H

#include <string>

#include "warehouse/common/types.h"
#include "warehouse/employee.h"

namespace warehouse {

class Forklift;

class ForkliftOperator : public Employee {
public:
    ForkliftOperator();

    void operateForklift(Forklift* machine);
    void renewCertification(const Date& newDate);
    bool isCertified(const Date& today) const;
    void handleLoad();

private:
    std::string licenseNumber;
    Date certifiedUntil;
    Forklift* forklift;
    int loadsHandled;
};

}  // namespace warehouse

#endif  // WAREHOUSE_FORKLIFT_OPERATOR_H
