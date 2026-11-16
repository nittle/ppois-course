#include "warehouse/warehouse_manager.h"

#include "warehouse/employee.h"
#include "warehouse/goods_receipt.h"
#include "warehouse/report_generator.h"
#include "warehouse/shipment.h"
#include "warehouse/task_dispatcher.h"
#include "warehouse/warehouse_order.h"

#include "warehouse/exceptions.h"

namespace warehouse {

WarehouseManager::WarehouseManager()
    : managerId(),
      warehouse(),
      employees(),
      dispatcher(),
      inventory(),
      reports()
{}

GoodsReceipt* WarehouseManager::receiveGoods(Supplier* supplier, PurchaseOrder* purchaseOrder) {
    if (supplier == nullptr) {
        throw SupplierNotFoundException("Cannot receive goods without a supplier");
    }
    if (purchaseOrder == nullptr) {
        throw InvalidOrderException("Cannot receive goods without a purchase order");
    }
    GoodsReceipt* receipt = new GoodsReceipt();
    receipt->setSupplier(supplier);
    receipt->setPurchaseOrder(purchaseOrder);
    return receipt;
}

WarehouseOrder* WarehouseManager::registerOrder(Customer* customer) {
    if (customer == nullptr) {
        throw InvalidOrderException("Cannot register an order without a customer");
    }
    WarehouseOrder* order = new WarehouseOrder();
    order->setCustomer(customer);
    return order;
}

void WarehouseManager::shipOrder(Shipment* shipment) {
    if (shipment == nullptr) {
        throw InvalidShipmentException("Cannot ship a null shipment");
    }
    if (!shipment->isReady()) {
        throw InvalidShipmentException("Shipment is not ready to be dispatched");
    }
    shipment->dispatch();
}

void WarehouseManager::assignTask(Task* task) {
    if (task == nullptr) {
        throw TaskNotFoundException("Cannot assign a null task");
    }
    if (dispatcher == nullptr) {
        throw WarehouseException("Task dispatcher is not configured");
    }
    dispatcher->enqueue(task);
}

std::string WarehouseManager::generateReport(ReportType type) {
    if (reports == nullptr) {
        throw WarehouseException("Report generator is not configured");
    }
    switch (type) {
        case ReportType::Stock:
            return reports->generateStockReport(warehouse);
        case ReportType::Tasks:
            return reports->generateTaskReport(
                dispatcher != nullptr ? dispatcher->getPending() : std::vector<Task*>{});
        case ReportType::Shipments:
            return reports->exportCsv({"Shipment"});
        case ReportType::Audit:
            return reports->exportCsv({"Audit"});
        case ReportType::Financial:
        default:
            return reports->summarize();
    }
}

Employee* WarehouseManager::findEmployee(Id employeeId) const {
    for (Employee* employee : employees) {
        if (employee == nullptr) {
            continue;
        }
        if (employee->getEmployeeId() == employeeId) {
            return employee;
        }
    }
    return nullptr;
}

void WarehouseManager::addEmployee(Employee* employee) {
    if (employee == nullptr) {
        return;
    }
    employees.push_back(employee);
}

void WarehouseManager::configure(Warehouse* newWarehouse, TaskDispatcher* newDispatcher,
                                 InventoryService* newInventory, ReportGenerator* newReports) {
    warehouse = newWarehouse;
    dispatcher = newDispatcher;
    inventory = newInventory;
    reports = newReports;
}

}  // namespace warehouse
