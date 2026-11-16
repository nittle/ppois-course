#ifndef WAREHOUSE_REPORT_GENERATOR_H
#define WAREHOUSE_REPORT_GENERATOR_H

#include <string>
#include <vector>

#include "warehouse/common/types.h"

namespace warehouse {

class Warehouse;
class Task;
class Employee;

class ReportGenerator {
public:
    ReportGenerator();

    std::string generateStockReport(Warehouse* warehouse);
    std::string generateTaskReport(const std::vector<Task*>& tasks);
    std::string exportCsv(const std::vector<std::string>& header) const;
    std::string summarize() const;
    void signOff(Employee* signer);

private:
    Id reportId;
    std::string title;
    Date periodStart;
    Date periodEnd;
    Employee* generatedBy;
    int rows;
};

}  // namespace warehouse

#endif  // WAREHOUSE_REPORT_GENERATOR_H
