#include "warehouse/batch.h"

#include "warehouse/exceptions.h"
#include "warehouse/product.h"

namespace warehouse {

namespace {

// Календарные дни от эпохи (алгоритм days_from_civil, Говард Хиннант).
long long daysFromCivil(int y, int m, int d) {
    y -= (m <= 2);
    const long long era = (y >= 0 ? y : y - 399) / 400;
    const unsigned yoe = static_cast<unsigned>(y - era * 400);
    const unsigned doy =
        (153u * static_cast<unsigned>(m + (m > 2 ? -3 : 9)) + 2u) / 5u + static_cast<unsigned>(d) - 1u;
    const unsigned doe = yoe * 365u + yoe / 4u - yoe / 100u + doy;
    return era * 146097LL + static_cast<long long>(doe) - 719468LL;
}

}  // namespace

Batch::Batch()
    : batchId(),
      product(),
      supplierLot(),
      productionDate(),
      expirationDate(),
      quantity(),
      traceCode()
{}

bool Batch::isExpired(const Date& today) const {
    return expirationDate < today;
}

int Batch::daysToExpiry(const Date& today) const {
    const long long days = daysFromCivil(expirationDate.year, expirationDate.month, expirationDate.day) -
                           daysFromCivil(today.year, today.month, today.day);
    return static_cast<int>(days);
}

void Batch::take(double amount) {
    if (amount <= 0.0) {
        throw InsufficientStockException("Amount to take from batch #" + std::to_string(batchId) +
                                         " must be positive");
    }
    if (amount > quantity) {
        throw InsufficientStockException("Batch #" + std::to_string(batchId) + " holds only " +
                                         std::to_string(quantity) + ", cannot take " + std::to_string(amount));
    }
    quantity -= amount;
}

void Batch::merge(const Batch& other) {
    if (product != other.product) {
        throw InvalidProductDataException("Cannot merge batches of different products");
    }
    quantity += other.quantity;
    if (supplierLot.empty()) {
        supplierLot = other.supplierLot;
    }
    if (traceCode.empty()) {
        traceCode = other.traceCode;
    }
    // Смешанный остаток хранится до самой ранней даты выработки
    // и до самого раннего срока годности.
    if (other.productionDate < productionDate) {
        productionDate = other.productionDate;
    }
    if (other.expirationDate < expirationDate) {
        expirationDate = other.expirationDate;
    }
}

bool Batch::isPerishable() const {
    if (product != nullptr) {
        return product->isPerishable();
    }
    return productionDate < expirationDate;
}

double Batch::getRemaining() const {
    return quantity;
}

}  // namespace warehouse
