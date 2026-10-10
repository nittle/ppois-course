#include "deanoffice/document_registry.h"
#include "deanoffice/document.h"

namespace deanoffice {

DocumentRegistry::DocumentRegistry()
    : registryId(),
      documents(),
      lastNumber(),
      year()
{}

void DocumentRegistry::registerDocument(Document* document) {
    (void)document;
}

Document* DocumentRegistry::find(const std::string& number) {
    (void)number;
    return {};
}

int DocumentRegistry::count() {
    return {};
}

int DocumentRegistry::getNextNumber() {
    return {};
}

void DocumentRegistry::archiveOld(const Date& before) {
    (void)before;
}

}  // namespace deanoffice
