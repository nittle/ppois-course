#ifndef DEANOFFICE_PERSONAL_FILE_H
#define DEANOFFICE_PERSONAL_FILE_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class Document;
class Student;

class PersonalFile {
public:
    PersonalFile();

    void addDocument(Document* document);
    Document* findDocument(const std::string& number);
    void close();
    void reopen();
    std::string getFullHistory();
    void archiveFile();

private:
    Id fileId;
    Student* student;
    std::vector<Document*> documents;
    Date createdDate;
    std::string status;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_PERSONAL_FILE_H
