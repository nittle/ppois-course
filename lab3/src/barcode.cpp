#include "warehouse/barcode.h"

#include "warehouse/exceptions.h"

namespace warehouse {

Barcode::Barcode()
    : barcodeId(),
      value(),
      symbology(),
      checkDigit()
{}

bool Barcode::isValid() const {
    if (value.size() != 13 && value.size() != 14) {
        return false;
    }
    for (char ch : value) {
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
    return true;
}

int Barcode::checksum() const {
    // Взвешенная сумма чередующихся цифр: чётные позиции (с нуля слева)
    // умножаются на 1, нечётные — на 3 (схема EAN-13).
    int sum = 0;
    int position = 0;
    for (char ch : value) {
        if (ch < '0' || ch > '9') {
            continue;
        }
        const int digit = ch - '0';
        sum += (position % 2 == 0) ? digit : digit * 3;
        ++position;
    }
    return sum;
}

bool Barcode::matches(const std::string& candidate) const {
    if (candidate.empty() || value.empty()) {
        return false;
    }
    if (candidate == value) {
        return true;
    }
    // Сверка с контрольной цифрой: значение хранится как 13 знаков либо
    // как 14-й знак с уже вычисленным checkDigit.
    if (value.size() == 13 && candidate == value + std::to_string(checkDigit)) {
        return true;
    }
    if (value.size() == 14 && candidate == value.substr(0, 13)) {
        return true;
    }
    return false;
}

void Barcode::encode(const std::string& rawValue) {
    if (rawValue.size() != 13) {
        throw InvalidProductDataException(
            "Barcode payload must contain exactly 13 digits, got " + std::to_string(rawValue.size()));
    }
    for (char ch : rawValue) {
        if (ch < '0' || ch > '9') {
            throw InvalidProductDataException("Barcode payload must contain digits only");
        }
    }
    value = rawValue;
    checkDigit = (10 - checksum() % 10) % 10;
}

}  // namespace warehouse
