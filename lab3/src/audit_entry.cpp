#include "warehouse/audit_entry.h"

namespace warehouse {

AuditEntry::AuditEntry()
    : entryId(),
      timestamp(),
      actor(),
      action(),
      details()
{}

std::string AuditEntry::describe() const {
    return timestamp.toString() + " | " + action + " | " + details;
}

bool AuditEntry::belongsTo(const Employee* employee) const {
    // Сопоставление по указателю: запись принадлежит именно этому
    // работнику (в том числе nullptr == nullptr для записи без автора).
    return actor == employee;
}

bool AuditEntry::isSameDay(const Date& other) const {
    return timestamp == other;
}

Employee* AuditEntry::getActor() const {
    return actor;
}

}  // namespace warehouse
