#ifndef DEANOFFICE_DOCUMENT_REGISTRY_H
#define DEANOFFICE_DOCUMENT_REGISTRY_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class Document;

class DocumentRegistry {
public:
    DocumentRegistry();

    void registerDocument(Document* document);
    Document* find(const std::string& number);
    int count();
    int getNextNumber();
    void archiveOld(const Date& before);

private:
    Id registryId;
    std::vector<Document*> documents;
    int lastNumber;
    int year;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_DOCUMENT_REGISTRY_H
