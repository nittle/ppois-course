#include "deanoffice/deanoffice.h"

#include <iostream>

int main() {
    deanoffice::DeanOffice office;
    deanoffice::Student student;

    student.enroll();
    office.admitStudent(&student);

    std::cout << "DeanOffice skeleton built successfully.\n";
    return 0;
}
