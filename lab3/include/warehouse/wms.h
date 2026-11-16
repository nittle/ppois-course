#ifndef WAREHOUSE_WMS_H
#define WAREHOUSE_WMS_H

// Агрегирующий заголовок системы управления складом:
// включает все классы предметной области и собственные исключения.

#include "warehouse/common/types.h"
#include "warehouse/exceptions.h"

// Инфраструктура склада
#include "warehouse/address.h"
#include "warehouse/warehouse.h"
#include "warehouse/storage_zone.h"
#include "warehouse/aisle.h"
#include "warehouse/rack.h"
#include "warehouse/shelf.h"
#include "warehouse/bin.h"
#include "warehouse/dock.h"

// Номенклатура и товары
#include "warehouse/product_category.h"
#include "warehouse/unit_of_measure.h"
#include "warehouse/barcode.h"
#include "warehouse/product.h"
#include "warehouse/batch.h"
#include "warehouse/serial_item.h"
#include "warehouse/pallet.h"

// Запасы и учёт
#include "warehouse/inventory_item.h"
#include "warehouse/stock_movement.h"
#include "warehouse/stock_ledger.h"
#include "warehouse/inventory_count.h"
#include "warehouse/count_line.h"
#include "warehouse/price_list.h"

// Документы заказов
#include "warehouse/warehouse_order.h"
#include "warehouse/order_line.h"
#include "warehouse/purchase_order.h"
#include "warehouse/purchase_line.h"
#include "warehouse/goods_receipt.h"
#include "warehouse/receipt_line.h"
#include "warehouse/shipment.h"
#include "warehouse/shipment_line.h"
#include "warehouse/return_order.h"
#include "warehouse/return_line.h"

// Задачи и планирование
#include "warehouse/task.h"
#include "warehouse/pick_task.h"
#include "warehouse/putaway_task.h"
#include "warehouse/move_task.h"
#include "warehouse/replenishment_task.h"
#include "warehouse/task_dispatcher.h"
#include "warehouse/wave.h"
#include "warehouse/pick_path.h"

// Персонал
#include "warehouse/employee.h"
#include "warehouse/picker.h"
#include "warehouse/forklift_operator.h"
#include "warehouse/supervisor.h"
#include "warehouse/inventory_controller.h"
#include "warehouse/shift.h"

// Партнёры и транспорт
#include "warehouse/supplier.h"
#include "warehouse/customer.h"
#include "warehouse/carrier.h"
#include "warehouse/truck.h"
#include "warehouse/driver.h"
#include "warehouse/route.h"

// Оборудование и качество
#include "warehouse/forklift.h"
#include "warehouse/maintenance_record.h"
#include "warehouse/quality_inspection.h"
#include "warehouse/defect_record.h"

// Сервисы и агрегаты
#include "warehouse/warehouse_manager.h"
#include "warehouse/inventory_service.h"
#include "warehouse/report_generator.h"
#include "warehouse/audit_log.h"
#include "warehouse/audit_entry.h"

#endif  // WAREHOUSE_WMS_H
