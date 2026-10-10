#ifndef DEANOFFICE_REPORT_H
#define DEANOFFICE_REPORT_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class Employee;

class Report {
public:
    Report();

    void generate();
    void exportToFile(const std::string& path);
    void print();
    void sign(Employee* author);
    std::string summarize();

private:
    Id reportId;
    std::string type;
    std::string period;
    std::string data;
    Employee* author;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_REPORT_H
