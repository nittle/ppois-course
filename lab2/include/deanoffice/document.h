#ifndef DEANOFFICE_DOCUMENT_H
#define DEANOFFICE_DOCUMENT_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class Employee;

class Document {
public:
    Document();

    void sign(Employee* author);
    void archive();
    bool validate();
    std::string getSummary();
    Document* copy();

private:
    Id documentId;
    std::string number;
    std::string type;
    Date creationDate;
    Employee* author;
    DocumentStatus status;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_DOCUMENT_H
