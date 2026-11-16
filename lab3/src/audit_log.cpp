#include "warehouse/audit_log.h"

#include "warehouse/audit_entry.h"

#include "warehouse/exceptions.h"

namespace warehouse {

AuditLog::AuditLog()
    : logId(),
      entries(),
      active(true),
      maxEntries(100)
{}

void AuditLog::record(AuditEntry* entry) {
    if (!active) {
        throw WarehouseException("Audit log is not active and cannot record entries");
    }
    if (static_cast<int>(entries.size()) >= maxEntries) {
        throw OverCapacityException("Audit log reached its maximum number of entries");
    }
    if (entry == nullptr) {
        throw WarehouseException("Cannot record a null audit entry");
    }
    entries.push_back(entry);
}

std::vector<AuditEntry*> AuditLog::search(const std::string& query) const {
    std::vector<AuditEntry*> found;
    for (AuditEntry* entry : entries) {
        if (entry == nullptr) {
            continue;
        }
        if (entry->describe().find(query) != std::string::npos) {
            found.push_back(entry);
        }
    }
    return found;
}

void AuditLog::clear() {
    entries.clear();
}

int AuditLog::countEntries() const {
    return static_cast<int>(entries.size());
}

std::string AuditLog::exportEntries() const {
    std::string output;
    for (const AuditEntry* entry : entries) {
        if (entry == nullptr) {
            continue;
        }
        if (!output.empty()) {
            output += "\n";
        }
        output += entry->describe();
    }
    return output;
}

}  // namespace warehouse
