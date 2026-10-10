#include "deanoffice/archive.h"
#include "deanoffice/document.h"

namespace deanoffice {

Archive::Archive()
    : archiveId(),
      files(),
      capacity(),
      currentSize()
{}

void Archive::store(Document* document) {
    (void)document;
}

Document* Archive::retrieve(const std::string& number) {
    (void)number;
    return {};
}

std::vector<Document*> Archive::search(const std::string& query) {
    (void)query;
    return {};
}

void Archive::purgeOld(const Date& before) {
    (void)before;
}

int Archive::countDocuments() {
    return {};
}

}  // namespace deanoffice
