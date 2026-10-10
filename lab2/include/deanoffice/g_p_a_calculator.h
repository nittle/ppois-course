#ifndef DEANOFFICE_G_P_A_CALCULATOR_H
#define DEANOFFICE_G_P_A_CALCULATOR_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class Grade;

class GPACalculator {
public:
    GPACalculator();

    double calculate();
    double toECTS(double grade);
    double getScholarshipGPA();
    void reset();

private:
    std::vector<Grade*> grades;
    int scale;
    std::vector<double> weights;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_G_P_A_CALCULATOR_H
