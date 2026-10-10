#ifndef DEANOFFICE_DIPLOMA_H
#define DEANOFFICE_DIPLOMA_H

#include "deanoffice/common/types.h"
#include "deanoffice/document.h"

namespace deanoffice {

class Student;

class Diploma : public Document {
public:
    Diploma();

    void issue();
    void registerDiploma();
    bool verify(const std::string& number);
    Document* getSupplement();
    void annul();

private:
    Id diplomaId;
    Student* student;
    std::string qualification;
    std::string thesisTitle;
    Date issueDate;
    bool honors;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_DIPLOMA_H
