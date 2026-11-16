#include "warehouse/quality_inspection.h"

#include "warehouse/exceptions.h"

namespace warehouse {

QualityInspection::QualityInspection()
    : inspectionId(),
      receipt(),
      inspector(),
      status(),
      defects(),
      samplesChecked(),
      passedCount()
{}

void QualityInspection::start() {
    if (status == InspectionStatus::Passed || status == InspectionStatus::Failed) {
        throw WarehouseException("Quality inspection has already been finished");
    }
    status = InspectionStatus::Pending;  // (пере)запуск проверки
}

void QualityInspection::pass() {
    status = InspectionStatus::Passed;
}

void QualityInspection::fail() {
    if (defects.empty()) {
        throw QualityInspectionFailedException(
            "Cannot fail an inspection that has no recorded defects");
    }
    status = InspectionStatus::Failed;
}

void QualityInspection::addDefect(DefectRecord* defect) {
    if (defect == nullptr) {
        return;  // null-дефект не регистрируется
    }
    defects.push_back(defect);
}

double QualityInspection::getPassRate() const {
    if (samplesChecked <= 0) {
        return 0.0;  // нет проверенных выборок — pass rate нулевой
    }
    return static_cast<double>(passedCount) / static_cast<double>(samplesChecked);
}

}  // namespace warehouse
