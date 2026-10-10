#ifndef DEANOFFICE_ARCHIVE_H
#define DEANOFFICE_ARCHIVE_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class Document;

class Archive {
public:
    Archive();

    void store(Document* document);
    Document* retrieve(const std::string& number);
    std::vector<Document*> search(const std::string& query);
    void purgeOld(const Date& before);
    int countDocuments();

private:
    Id archiveId;
    std::vector<Document*> files;
    int capacity;
    int currentSize;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_ARCHIVE_H
