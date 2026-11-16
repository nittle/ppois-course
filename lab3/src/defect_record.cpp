#include "warehouse/defect_record.h"

namespace warehouse {

DefectRecord::DefectRecord()
    : defectId(),
      inspection(),
      defectType(),
      severity(),
      resolved()
{}

void DefectRecord::classify(DefectSeverity newSeverity) {
    severity = newSeverity;
}

bool DefectRecord::isCritical() const {
    return severity == DefectSeverity::Critical;
}

void DefectRecord::resolve() {
    resolved = true;  // повторный resolve идемпотентен
}

}  // namespace warehouse
