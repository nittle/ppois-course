#include "deanoffice/personal_file.h"
#include "deanoffice/document.h"
#include "deanoffice/student.h"

namespace deanoffice {

PersonalFile::PersonalFile()
    : fileId(),
      student(),
      documents(),
      createdDate(),
      status()
{}

void PersonalFile::addDocument(Document* document) {
    (void)document;
}

Document* PersonalFile::findDocument(const std::string& number) {
    (void)number;
    return {};
}

void PersonalFile::close() {
}

void PersonalFile::reopen() {
}

std::string PersonalFile::getFullHistory() {
    return {};
}

void PersonalFile::archiveFile() {
}

}  // namespace deanoffice
