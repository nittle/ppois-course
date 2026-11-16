#include "warehouse/report_generator.h"

#include "warehouse/employee.h"
#include "warehouse/task.h"
#include "warehouse/warehouse.h"

#include "warehouse/exceptions.h"

namespace warehouse {

ReportGenerator::ReportGenerator()
    : reportId(),
      title(),
      periodStart(),
      periodEnd(),
      generatedBy(),
      rows()
{}

std::string ReportGenerator::generateStockReport(Warehouse* warehouse) {
    if (warehouse == nullptr) {
        throw WarehouseException("Cannot build a stock report for a null warehouse");
    }
    std::string report = "Stock report: " + warehouse->getName();
    report += "\nUtilization: " + std::to_string(warehouse->getUtilization());
    report += "\nIs full: ";
    report += warehouse->isFull() ? "yes" : "no";
    ++rows;
    return report;
}

std::string ReportGenerator::generateTaskReport(const std::vector<Task*>& tasks) {
    const Date today{2026, 1, 1};
    std::string report = "Task report (" + std::to_string(tasks.size()) + " tasks)";
    for (const Task* task : tasks) {
        if (task == nullptr) {
            continue;
        }
        report += "\n" + task->getStatusText();
        report += task->isOverdue(today) ? " [overdue]" : " [on time]";
    }
    rows += static_cast<int>(tasks.size());
    return report;
}

std::string ReportGenerator::exportCsv(const std::vector<std::string>& header) const {
    std::string csv;
    for (std::size_t i = 0; i < header.size(); ++i) {
        if (i > 0) {
            csv += ",";
        }
        csv += header[i];
    }
    return csv;
}

std::string ReportGenerator::summarize() const {
    std::string summary = "Report \"" + title + "\"";
    summary += " [" + periodStart.toString() + " - " + periodEnd.toString() + "]";
    summary += ", rows: " + std::to_string(rows);
    if (generatedBy != nullptr) {
        summary += ", signed by " + generatedBy->getFullName();
    }
    return summary;
}

void ReportGenerator::signOff(Employee* signer) {
    if (signer == nullptr) {
        throw WorkerNotAvailableException("Report cannot be signed off without an employee");
    }
    generatedBy = signer;
}

}  // namespace warehouse
