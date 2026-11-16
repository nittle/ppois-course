#ifndef WAREHOUSE_DEFECT_RECORD_H
#define WAREHOUSE_DEFECT_RECORD_H

#include <string>

#include "warehouse/common/types.h"

namespace warehouse {

class QualityInspection;

class DefectRecord {
public:
    DefectRecord();

    void classify(DefectSeverity newSeverity);
    bool isCritical() const;
    void resolve();

private:
    Id defectId;
    QualityInspection* inspection;
    std::string defectType;
    DefectSeverity severity;
    bool resolved;
};

}  // namespace warehouse

#endif  // WAREHOUSE_DEFECT_RECORD_H
