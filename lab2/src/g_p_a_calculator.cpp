#include "deanoffice/g_p_a_calculator.h"
#include "deanoffice/grade.h"

namespace deanoffice {

GPACalculator::GPACalculator()
    : grades(),
      scale(),
      weights()
{}

double GPACalculator::calculate() {
    return {};
}

double GPACalculator::toECTS(double grade) {
    (void)grade;
    return {};
}

double GPACalculator::getScholarshipGPA() {
    return {};
}

void GPACalculator::reset() {
}

}  // namespace deanoffice
