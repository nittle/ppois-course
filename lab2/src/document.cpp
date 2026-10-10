#include "deanoffice/document.h"
#include "deanoffice/employee.h"

namespace deanoffice {

Document::Document()
    : documentId(),
      number(),
      type(),
      creationDate(),
      author(),
      status()
{}

void Document::sign(Employee* author) {
    (void)author;
}

void Document::archive() {
}

bool Document::validate() {
    return {};
}

std::string Document::getSummary() {
    return {};
}

Document* Document::copy() {
    return {};
}

}  // namespace deanoffice
