#ifndef WAREHOUSE_BARCODE_H
#define WAREHOUSE_BARCODE_H

#include <string>

#include "warehouse/common/types.h"

namespace warehouse {

class Barcode {
public:
    Barcode();

    bool isValid() const;
    int checksum() const;
    bool matches(const std::string& candidate) const;
    void encode(const std::string& rawValue);

private:
    Id barcodeId;
    std::string value;
    std::string symbology;
    int checkDigit;
};

}  // namespace warehouse

#endif  // WAREHOUSE_BARCODE_H
