#include "deanoffice/report.h"
#include "deanoffice/employee.h"

namespace deanoffice {

Report::Report()
    : reportId(),
      type(),
      period(),
      data(),
      author()
{}

void Report::generate() {
}

void Report::exportToFile(const std::string& path) {
    (void)path;
}

void Report::print() {
}

void Report::sign(Employee* author) {
    (void)author;
}

std::string Report::summarize() {
    return {};
}

}  // namespace deanoffice
