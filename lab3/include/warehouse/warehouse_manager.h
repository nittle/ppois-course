#ifndef WAREHOUSE_WAREHOUSE_MANAGER_H
#define WAREHOUSE_WAREHOUSE_MANAGER_H

#include <string>
#include <vector>

#include "warehouse/common/types.h"

namespace warehouse {

class Warehouse;
class Employee;
class TaskDispatcher;
class InventoryService;
class ReportGenerator;
class Supplier;
class PurchaseOrder;
class Customer;
class WarehouseOrder;
class Shipment;
class Task;
class GoodsReceipt;

class WarehouseManager {
public:
    WarehouseManager();

    GoodsReceipt* receiveGoods(Supplier* supplier, PurchaseOrder* purchaseOrder);
    WarehouseOrder* registerOrder(Customer* customer);
    void shipOrder(Shipment* shipment);
    void assignTask(Task* task);
    std::string generateReport(ReportType type);
    Employee* findEmployee(Id employeeId) const;
    void addEmployee(Employee* employee);
    void configure(Warehouse* newWarehouse, TaskDispatcher* newDispatcher,
                   InventoryService* newInventory, ReportGenerator* newReports);

private:
    Id managerId;
    Warehouse* warehouse;
    std::vector<Employee*> employees;
    TaskDispatcher* dispatcher;
    InventoryService* inventory;
    ReportGenerator* reports;
};

}  // namespace warehouse

#endif  // WAREHOUSE_WAREHOUSE_MANAGER_H
