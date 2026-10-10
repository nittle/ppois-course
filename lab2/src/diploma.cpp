#include "deanoffice/diploma.h"
#include "deanoffice/document.h"
#include "deanoffice/student.h"

namespace deanoffice {

Diploma::Diploma()
    : diplomaId(),
      student(),
      qualification(),
      thesisTitle(),
      issueDate(),
      honors()
{}

void Diploma::issue() {
}

void Diploma::registerDiploma() {
}

bool Diploma::verify(const std::string& number) {
    (void)number;
    return {};
}

Document* Diploma::getSupplement() {
    return {};
}

void Diploma::annul() {
}

}  // namespace deanoffice
