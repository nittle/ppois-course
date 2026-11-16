#ifndef WAREHOUSE_QUALITY_INSPECTION_H
#define WAREHOUSE_QUALITY_INSPECTION_H

#include <vector>

#include "warehouse/common/types.h"

namespace warehouse {

class GoodsReceipt;
class Employee;
class DefectRecord;

class QualityInspection {
public:
    QualityInspection();

    void start();
    void pass();
    void fail();
    void addDefect(DefectRecord* defect);
    double getPassRate() const;

private:
    Id inspectionId;
    GoodsReceipt* receipt;
    Employee* inspector;
    InspectionStatus status;
    std::vector<DefectRecord*> defects;
    int samplesChecked;
    int passedCount;
};

}  // namespace warehouse

#endif  // WAREHOUSE_QUALITY_INSPECTION_H
