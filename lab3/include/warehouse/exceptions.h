#ifndef WAREHOUSE_EXCEPTIONS_H
#define WAREHOUSE_EXCEPTIONS_H

#include <stdexcept>
#include <string>

namespace warehouse {

class WarehouseException : public std::runtime_error {
public:
    explicit WarehouseException(const std::string& message = "Warehouse domain error")
        : std::runtime_error(message) {}
};

class InvalidAddressException : public WarehouseException {
public:
    explicit InvalidAddressException(const std::string& message = "Invalid address")
        : WarehouseException(message) {}
};

class ProductNotFoundException : public WarehouseException {
public:
    explicit ProductNotFoundException(const std::string& message = "Product not found")
        : WarehouseException(message) {}
};

class InvalidProductDataException : public WarehouseException {
public:
    explicit InvalidProductDataException(const std::string& message = "Invalid product data")
        : WarehouseException(message) {}
};

class DuplicateBarcodeException : public WarehouseException {
public:
    explicit DuplicateBarcodeException(const std::string& message = "Duplicate barcode")
        : WarehouseException(message) {}
};

class LocationNotAvailableException : public WarehouseException {
public:
    explicit LocationNotAvailableException(const std::string& message = "Location not available")
        : WarehouseException(message) {}
};

class InsufficientStockException : public WarehouseException {
public:
    explicit InsufficientStockException(const std::string& message = "Insufficient stock")
        : WarehouseException(message) {}
};

class OverCapacityException : public WarehouseException {
public:
    explicit OverCapacityException(const std::string& message = "Capacity exceeded")
        : WarehouseException(message) {}
};

class ExpiredBatchException : public WarehouseException {
public:
    explicit ExpiredBatchException(const std::string& message = "Batch expired")
        : WarehouseException(message) {}
};

class OrderNotFoundException : public WarehouseException {
public:
    explicit OrderNotFoundException(const std::string& message = "Order not found")
        : WarehouseException(message) {}
};

class InvalidOrderException : public WarehouseException {
public:
    explicit InvalidOrderException(const std::string& message = "Invalid order")
        : WarehouseException(message) {}
};

class InvalidMovementException : public WarehouseException {
public:
    explicit InvalidMovementException(const std::string& message = "Invalid stock movement")
        : WarehouseException(message) {}
};

class TaskNotFoundException : public WarehouseException {
public:
    explicit TaskNotFoundException(const std::string& message = "Task not found")
        : WarehouseException(message) {}
};

class WorkerNotAvailableException : public WarehouseException {
public:
    explicit WorkerNotAvailableException(const std::string& message = "Worker not available")
        : WarehouseException(message) {}
};

class QualityInspectionFailedException : public WarehouseException {
public:
    explicit QualityInspectionFailedException(const std::string& message = "Quality inspection failed")
        : WarehouseException(message) {}
};

class InvalidShipmentException : public WarehouseException {
public:
    explicit InvalidShipmentException(const std::string& message = "Invalid shipment")
        : WarehouseException(message) {}
};

class EquipmentUnavailableException : public WarehouseException {
public:
    explicit EquipmentUnavailableException(const std::string& message = "Equipment unavailable")
        : WarehouseException(message) {}
};

class InventoryDiscrepancyException : public WarehouseException {
public:
    explicit InventoryDiscrepancyException(const std::string& message = "Inventory discrepancy")
        : WarehouseException(message) {}
};

class CountAlreadyClosedException : public WarehouseException {
public:
    explicit CountAlreadyClosedException(const std::string& message = "Inventory count already closed")
        : WarehouseException(message) {}
};

class SupplierNotFoundException : public WarehouseException {
public:
    explicit SupplierNotFoundException(const std::string& message = "Supplier not found")
        : WarehouseException(message) {}
};

}  // namespace warehouse

#endif  // WAREHOUSE_EXCEPTIONS_H
