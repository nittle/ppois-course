#ifndef WAREHOUSE_AUDIT_LOG_H
#define WAREHOUSE_AUDIT_LOG_H

#include <string>
#include <vector>

#include "warehouse/common/types.h"

namespace warehouse {

class AuditEntry;

class AuditLog {
public:
    AuditLog();

    void record(AuditEntry* entry);
    std::vector<AuditEntry*> search(const std::string& query) const;
    void clear();
    int countEntries() const;
    std::string exportEntries() const;

private:
    Id logId;
    std::vector<AuditEntry*> entries;
    bool active;
    int maxEntries;
};

}  // namespace warehouse

#endif  // WAREHOUSE_AUDIT_LOG_H
