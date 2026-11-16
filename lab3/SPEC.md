# Спецификация домена «Система управления складом» (lab3)

Пространство имён: `warehouse`. Структура файлов:

- заголовок: `include/warehouse/<snake_case>.h`, guard `WAREHOUSE_<UPPER_SNAKE>_H`
- реализация: `src/<snake_case>.cpp`, первым include — свой заголовок
- общие типы: `warehouse/common/types.h` (`Id`, `Date`, перечисления)
- исключения: `warehouse/exceptions.h`

Правила оформления:

- класс с наследованием объявлен как `class X : public Base`;
- методы — `public`, поля — `private`;
- у каждого класса есть конструктор по умолчанию `X();`, объявленный в заголовке
  и определённый в `.cpp` с полным списком инициализации полей в стиле
  `: field1(), field2()` (поля-указатели инициализируются нулём `= nullptr`
  в списке инициализации либо просто `field()` — как в lab2);
- в заголовке для полей/параметров с типами других классов используйте
  forward-объявления (`class Product;`), включайте полные заголовки других
  классов только в `.cpp`;
- тела методов — **содержательные**: проверки состояния, арифметика,
  переходы статусов, выброс собственных исключений из `warehouse/exceptions.h`
  по смыслу ошибки (не пустые заглушки);
- метод, который ничего не может вернуть по-другому, возвращает
  осмысленное значение (`{}`/`nullptr` допустимо только в «хвостовых»
  случаях вроде поиска без результата).

Описание формата: `### Имя — file` / поля / методы / ассоциации.

---

## Группа 1. Инфраструктура склада

### Address — address.h / address.cpp — УЖЕ ГОТОВ (референс стиля)
- Поля (6): `std::string country`, `std::string region`, `std::string city`,
  `std::string street`, `std::string house`, `std::string postalCode`
- Методы (4): `std::string format() const`,
  `bool sameCity(const Address& other) const`,
  `void relocate(const std::string& newCity, const std::string& newStreet)`,
  `void validate() const` (throws `InvalidAddressException`)
- Ассоциации: —

### Warehouse — warehouse.h / warehouse.cpp
- Поля (7): `Id warehouseId`, `std::string name`, `Address* address`,
  `std::vector<StorageZone*> zones`, `std::vector<Dock*> docks`,
  `std::vector<Employee*> staff`, `double capacityKg`
- Методы (7):
  - `void addZone(StorageZone* zone)` — добавить зону (nullptr игнорировать нельзя: throw `WarehouseException`)
  - `void removeZone(StorageZone* zone)`
  - `void addDock(Dock* dock)`
  - `void addEmployee(Employee* worker)`
  - `double getUtilization() const` — средняя загрузка по зонам (через `StorageZone::getUtilization()`)
  - `bool isFull() const` — утилизация ≥ 100%
  - `StorageZone* findZone(const std::string& zoneName) const`
- Ассоциации: Address, StorageZone, Dock, Employee

### StorageZone — storage_zone.h / storage_zone.cpp
- Поля (7): `Id zoneId`, `std::string name`, `ZoneType zoneType`,
  `std::vector<Rack*> racks`, `double minTemp`, `double maxTemp`,
  `double capacityKg`
- Методы (6):
  - `void addRack(Rack* rack)` (throw `OverCapacityException`, если число стеллажей ≥ 50)
  - `void removeRack(Rack* rack)`
  - `Rack* findRack(const std::string& rackCode) const`
  - `double getUtilization() const` — отношение суммарной массы стеллажей к capacityKg
  - `bool isClimateControlled() const` — zoneType Cold/Frozen
  - `double getFreeCapacity() const`
- Ассоциации: Rack

### Aisle — aisle.h / aisle.cpp
- Поля (5): `Id aisleId`, `std::string letter`, `StorageZone* zone`,
  `std::vector<Rack*> racks`, `double lengthMeters`
- Методы (4): `void addRack(Rack* rack)`, `Rack* getRack(int index) const`,
  `int countRacks() const`, `double getLength() const`
- Ассоциации: StorageZone, Rack

### Rack — rack.h / rack.cpp
- Поля (5): `Id rackId`, `std::string code`, `Aisle* aisle`,
  `std::vector<Shelf*> shelves`, `double maxLoadKg`
- Методы (5):
  - `void addShelf(Shelf* shelf)`
  - `void removeShelf(Shelf* shelf)`
  - `Shelf* getShelf(int level) const`
  - `double getFreeLoad() const` — maxLoadKg − сумма maxWeightKg полок
  - `bool isFull() const`
- Ассоциации: Aisle, Shelf

### Shelf — shelf.h / shelf.cpp
- Поля (5): `Id shelfId`, `Rack* rack`, `int level`, `std::vector<Bin*> bins`,
  `double maxWeightKg`
- Методы (5): `void addBin(Bin* bin)`, `Bin* getBin(int index) const`,
  `int countFreeBins() const`, `bool isFree() const`,
  `double getFreeWeight() const` (maxWeightKg − сумма currentWeightKg ячеек)
- Ассоциации: Rack, Bin

### Bin — bin.h / bin.cpp
- Поля (6): `Id binId`, `std::string code`, `Shelf* shelf`, `bool occupied`,
  `double currentWeightKg`, `double maxWeightKg`
- Методы (5):
  - `void occupy(double weightKg)` — throw `LocationNotAvailableException`, если занята или вес больше свободного
  - `void release()`
  - `bool canHold(double weightKg) const`
  - `double getFreeCapacity() const`
  - `bool isAvailable() const`
- Ассоциации: Shelf

### Dock — dock.h / dock.cpp
- Поля (5): `Id dockId`, `int number`, `DockType dockType`, `bool busy`,
  `int scheduledArrivals`
- Методы (4): `void book()` (throw `LocationNotAvailableException`, если уже занят),
  `void release()`, `bool isAvailable() const`, `void scheduleArrival()`
  (throw `OverCapacityException` при > 10 заявках)
- Ассоциации: —

---

## Группа 2. Номенклатура и товары

### ProductCategory — product_category.h / product_category.cpp
- Поля (5): `Id categoryId`, `std::string name`, `ProductCategory* parent`,
  `std::vector<ProductCategory*> children`, `HazardClass hazardClass`
- Методы (5): `void addSubcategory(ProductCategory* child)`,
  `bool isHazardous() const`, `std::string getPath() const` (путь «Родитель/Дочерняя»),
  `bool hasChildren() const`, `bool contains(const ProductCategory* child) const`
- Ассоциации: ProductCategory (самосвязь)

### UnitOfMeasure — unit_of_measure.h / unit_of_measure.cpp
- Поля (5): `Id unitId`, `std::string symbol`, `std::string name`,
  `UnitOfMeasure* baseUnit`, `double factor`
- Методы (4): `double convert(double value, const UnitOfMeasure& target) const`
  (throw `InvalidProductDataException` при разных базовых единицах),
  `bool isBase() const`, `bool sameAs(const UnitOfMeasure& other) const`,
  `std::string formatQuantity(double value) const`
- Ассоциации: UnitOfMeasure (самосвязь через baseUnit)

### Barcode — barcode.h / barcode.cpp
- Поля (4): `Id barcodeId`, `std::string value`, `std::string symbology`,
  `int checkDigit`
- Методы (4): `bool isValid() const` (13–14 цифр),
  `int checksum() const` (сумма чередующихся цифр),
  `bool matches(const std::string& candidate) const`,
  `void encode(const std::string& rawValue)` (вычисляет checkDigit)
- Ассоциации: —

### Product — product.h / product.cpp
- Поля (10): `Id productId`, `std::string sku`, `std::string name`,
  `ProductCategory* category`, `UnitOfMeasure* unit`, `Barcode* barcode`,
  `double weightKg`, `double volumeM3`, `int shelfLifeDays`, `bool requiresSerial`
- Методы (6): `bool matchesBarcode(const std::string& value) const`,
  `bool hasSerial() const`, `bool isValidSku() const` (sku.size() >= 4),
  `void changeCategory(ProductCategory* newCategory)`,
  `bool isPerishable() const` (shelfLifeDays > 0), `std::string describe() const`
- Ассоциации: ProductCategory, UnitOfMeasure, Barcode

### Batch — batch.h / batch.cpp
- Поля (7): `Id batchId`, `Product* product`, `std::string supplierLot`,
  `Date productionDate`, `Date expirationDate`, `double quantity`,
  `std::string traceCode`
- Методы (6): `bool isExpired(const Date& today) const`,
  `int daysToExpiry(const Date& today) const`,
  `void take(double amount)` (throw `InsufficientStockException`),
  `void merge(const Batch& other)` (throw `InvalidProductDataException` при другом товаре),
  `bool isPerishable() const`, `double getRemaining() const`
- Ассоциации: Product

### SerialItem — serial_item.h / serial_item.cpp
- Поля (6): `Id serialId`, `Product* product`, `Batch* batch`,
  `std::string serialNumber`, `SerialStatus status`, `Date registeredAt`
- Методы (5): `void registerItem()` (throw `InvalidProductDataException`, если пустой серийный номер),
  `void deactivate()`, `bool isAvailable() const`,
  `void setStatus(SerialStatus newStatus)`, `std::string getSerial() const`
- Ассоциации: Product, Batch

### Pallet — pallet.h / pallet.cpp
- Поля (6): `Id palletId`, `std::string code`, `double maxWeightKg`,
  `std::vector<InventoryItem*> items`, `double currentWeightKg`,
  `PalletFormat format`
- Методы (5): `void load(InventoryItem* item)` (throw `OverCapacityException`),
  `void unload(InventoryItem* item)`, `double getFreeWeight() const`,
  `bool isFull() const`, `bool containsProduct(Product* product) const`
- Ассоциации: InventoryItem, Product

---

## Группа 3. Запасы и учёт

### InventoryItem — inventory_item.h / inventory_item.cpp
- Поля (9): `Id itemId`, `Product* product`, `Batch* batch`, `Bin* bin`,
  `double quantity`, `double reservedQuantity`, `double unitCost`,
  `ItemStatus status`, `Date receivedDate`
- Методы (7): `void reserve(double amount)` (throw `InsufficientStockException`),
  `void release(double amount)`, `void increase(double amount)`,
  `void decrease(double amount)` (throw `InsufficientStockException`),
  `double getAvailable() const`, `bool isDepleted() const`, `double getValue() const`
- Ассоциации: Product, Batch, Bin

### StockMovement — stock_movement.h / stock_movement.cpp
- Поля (9): `Id movementId`, `InventoryItem* item`, `MovementType movementType`,
  `double quantity`, `Bin* fromBin`, `Bin* toBin`, `Date timestamp`,
  `Employee* performer`, `std::string reason`
- Методы (5): `void validate() const` (throw `InvalidMovementException`:
  quantity <= 0 либо нет ни fromBin, ни toBin),
  `bool isIncoming() const`, `bool isOutgoing() const`,
  `std::string describe() const`, `MovementType getOpposite() const`
- Ассоциации: InventoryItem, Bin, Employee

### StockLedger — stock_ledger.h / stock_ledger.cpp
- Поля (3): `Id ledgerId`, `std::vector<StockMovement*> entries`,
  `std::string title`
- Методы (5): `void append(StockMovement* movement)`,
  `int countEntries() const`,
  `double getBalance(Product* product) const` (+ входящие − исходящие),
  `std::vector<StockMovement*> getPeriodEntries(const Date& from, const Date& to) const`,
  `std::string summarize() const`
- Ассоциации: StockMovement, Product

### InventoryCount — inventory_count.h / inventory_count.cpp
- Поля (6): `Id countId`, `StorageZone* zone`, `std::vector<CountLine*> lines`,
  `CountStatus status`, `Date plannedDate`, `InventoryController* controller`
- Методы (6): `void addLine(CountLine* line)`, `void start()` (throw
  `CountAlreadyClosedException`, если уже закрыт), `void close()`,
  `double calculateDelta() const`, `bool hasDiscrepancy() const`,
  `bool isClosed() const`
- Ассоциации: StorageZone, CountLine, InventoryController

### CountLine — count_line.h / count_line.cpp
- Поля (6): `Id lineId`, `InventoryCount* count`, `Bin* bin`,
  `double expectedQuantity`, `double actualQuantity`, `std::string comment`
- Методы (5): `void setActual(double value)`, `double getDelta() const`,
  `bool isMatch() const`, `void addComment(const std::string& note)`,
  `void clearComment()`
- Ассоциации: InventoryCount, Bin

### PriceList — price_list.h / price_list.cpp
- Поля (5): `Id priceListId`, `std::string currency`, `Date updatedAt`,
  `double discountPercent`, `std::vector<std::pair<Product*, double>> entries`
- Методы (4): `double getPrice(Product* product) const` (throw `ProductNotFoundException`),
  `void updatePrice(Product* product, double price)` (throw `InvalidProductDataException`
  при отрицательной цене), `void applyDiscount(double percent)`,
  `double calculateCost(Product* product, double quantity) const`
- Ассоциации: Product

---

## Группа 4. Документы заказов

### WarehouseOrder — warehouse_order.h / warehouse_order.cpp
- Поля (9): `Id orderId`, `std::string number`, `OrderType orderType`,
  `Customer* customer`, `std::vector<OrderLine*> lines`, `OrderStatus status`,
  `Date createdAt`, `TaskPriority priority`, `Date dueDate`
- Методы (8): `void addLine(OrderLine* line)`, `void removeOrderLine(OrderLine* line)` —
  НАЗВАНИЕ МЕТОДА РОВНО `removeOrderLine` (нельзя путать с addLine),
  `void confirm()` (throw `InvalidOrderException`, если статус не New),
  `void cancel()`, `double getTotalWeight() const`, `double calculateTotal() const`,
  `bool isReady() const` (все строки Shipped/Done), `void changePriority(TaskPriority newPriority)`
- Ассоциации: Customer, OrderLine

### OrderLine — order_line.h / order_line.cpp
- Поля (7): `Id lineId`, `WarehouseOrder* order`, `Product* product`,
  `double quantity`, `double shippedQuantity`, `double unitPrice`,
  `OrderLineStatus status`
- Методы (5): `void ship(double amount)` (throw `InvalidShipmentException`,
  если больше остатка), `void cancel()`, `double getRemaining() const`,
  `bool isFullyShipped() const`, `double getSum() const`
- Ассоциации: WarehouseOrder, Product

### PurchaseOrder — purchase_order.h / purchase_order.cpp
- Поля (7): `Id purchaseId`, `std::string number`, `Supplier* supplier`,
  `std::vector<PurchaseLine*> lines`, `Date expectedDate`,
  `PurchaseStatus status`, `Warehouse* warehouse`
- Методы (6): `void addLine(PurchaseLine* line)`, `void confirm()`
  (throw `InvalidOrderException`, если уже Cancelled/Received), `void cancel()`,
  `double getCost() const`, `bool isOpen() const`, `void receiveAll()`
- Ассоциации: Supplier, PurchaseLine, Warehouse

### PurchaseLine — purchase_line.h / purchase_line.cpp
- Поля (6): `Id lineId`, `PurchaseOrder* purchaseOrder`, `Product* product`,
  `double orderedQuantity`, `double receivedQuantity`, `double unitPrice`
- Методы (4): `void receive(double amount)` (throw `InvalidOrderException`
  при превышении заказанного), `double getRemaining() const`,
  `bool isComplete() const`, `double getSum() const`
- Ассоциации: PurchaseOrder, Product

### GoodsReceipt — goods_receipt.h / goods_receipt.cpp
- Поля (9): `Id receiptId`, `std::string number`, `Supplier* supplier`,
  `PurchaseOrder* purchaseOrder`, `std::vector<ReceiptLine*> lines`,
  `ReceiptStatus status`, `Date arrivedDate`, `Dock* dock`, `Employee* inspector`
- Методы (6): `void start()`, `void complete()` (throw
  `QualityInspectionFailedException`, если есть строки с повреждениями),
  `void addLine(ReceiptLine* line)`, `void reject()`,
  `double getReceivedQuantity() const`, `bool isFinished() const`
- Ассоциации: Supplier, PurchaseOrder, ReceiptLine, Dock, Employee

### ReceiptLine — receipt_line.h / receipt_line.cpp
- Поля (7): `Id lineId`, `GoodsReceipt* receipt`, `Product* product`,
  `double expectedQuantity`, `double receivedQuantity`, `double damagedQuantity`,
  `Batch* batch`
- Методы (5): `void accept(double amount)`, `void reject(double amount)`,
  `double getDelta() const`, `bool isMatch() const`, `bool hasDamage() const`
- Ассоциации: GoodsReceipt, Product, Batch

### Shipment — shipment.h / shipment.cpp
- Поля (10): `Id shipmentId`, `std::string number`, `Customer* customer`,
  `Carrier* carrier`, `std::vector<ShipmentLine*> lines`, `ShipmentStatus status`,
  `Date shipDate`, `Address* destination`, `double totalWeight`, `Truck* truck`
- Методы (7): `void addLine(ShipmentLine* line)`,
  `void dispatch()` (throw `InvalidShipmentException`, если !isReady),
  `void cancel()`, `double calculateWeight() const`, `bool isReady() const`
  (все строки полностью собраны), `void loadTruck()` (throw `InvalidShipmentException`,
  если нет грузовика или превышена грузоподъёмность — через `Truck::load`),
  `std::string printManifest() const`
- Ассоциации: Customer, Carrier, ShipmentLine, Address, Truck

### ShipmentLine — shipment_line.h / shipment_line.cpp
- Поля (6): `Id lineId`, `Shipment* shipment`, `Product* product`,
  `double quantity`, `double pickedQuantity`, `bool packed`
- Методы (5): `void pick(double amount)` (throw `InvalidShipmentException`),
  `void pack()`, `void cancel()`, `double getRemaining() const`,
  `bool isPicked() const`
- Ассоциации: Shipment, Product

### ReturnOrder — return_order.h / return_order.cpp
- Поля (7): `Id returnId`, `std::string number`, `Customer* customer`,
  `std::string reason`, `std::vector<ReturnLine*> lines`, `ReturnStatus status`,
  `double refundAmount`
- Методы (5): `void addLine(ReturnLine* line)`,
  `void approve()` (throw `InvalidOrderException`, если не Requested),
  `void reject()`, `void restock()` (возвращает в продажу пригодные строки),
  `double calculateRefund()`
- Ассоциации: Customer, ReturnLine

### ReturnLine — return_line.h / return_line.cpp
- Поля (6): `Id lineId`, `ReturnOrder* returnOrder`, `Product* product`,
  `double quantity`, `ReturnCondition condition`, `bool restocked`
- Методы (4): `void inspect(ReturnCondition newCondition)`, `void restock()`
  (throw `InvalidProductDataException`, если состояние непригодно),
  `void writeOff()`, `bool isRestockable() const`
- Ассоциации: ReturnOrder, Product

---

## Группа 5. Задачи и планирование

### Task (абстрактный) — task.h / task.cpp
- Наследование: базовый для PickTask, PutawayTask, MoveTask, ReplenishmentTask.
  Метод `execute()` — чисто виртуальный (`virtual void execute() = 0;`),
  определение в Task.cpp не нужно; в наследниках — с квалификатором `override`
- Поля (8): `Id taskId`, `TaskType taskType`, `TaskStatus status`,
  `TaskPriority priority`, `Employee* assignee`, `Date createdDate`,
  `Date deadline`, `std::string description`
- Методы (7): `virtual void execute()` (базовая реализация — перевод в InProgress),
  `void start()` (throw `WorkerNotAvailableException`, если не назначен),
  `void complete()`, `void cancel()`,
  `void assign(Employee* worker)` (throw `WorkerNotAvailableException`,
  если worker == nullptr или !worker->isActive()),
  `bool isOverdue(const Date& today) const`, `void reschedule(const Date& newDeadline)`
- Ассоциации: Employee

### PickTask — pick_task.h / pick_task.cpp (`class PickTask : public Task`)
- Поля (4): `ShipmentLine* shipmentLine`, `PickPath* pickPath`,
  `double pickedQuantity`, `Pallet* pallet`
- Методы (4): `void execute()` (переопределение), `void pick(double amount)`
  (throw `InsufficientStockException`, если больше остатка строки),
  `double getProgress() const`, `bool verify() const` (собрано ровно столько, сколько нужно)
- Ассоциации: ShipmentLine, PickPath, Pallet

### PutawayTask — putaway_task.h / putaway_task.cpp (`class PutawayTask : public Task`)
- Поля (4): `InventoryItem* item`, `Bin* targetBin`, `PutawayStrategy strategy`,
  `Pallet* sourcePallet`
- Методы (4): `void execute()` (переопределение: item->bin = targetBin),
  `Bin* chooseBin(const std::vector<Bin*>& candidates)`
  (throw `LocationNotAvailableException`, если свободных нет),
  `void confirm()` (целевая ячейка занята через `Bin::occupy`),
  `bool isDone() const`
- Ассоциации: InventoryItem, Bin, Pallet

### MoveTask — move_task.h / move_task.cpp (`class MoveTask : public Task`)
- Поля (4): `InventoryItem* item`, `Bin* fromBin`, `Bin* toBin`,
  `std::string reason`
- Методы (3): `void execute()` (переопределение), `void validate() const`
  (throw `InvalidMovementException` при nullptr или совпадении ячеек),
  `bool isSameLocation() const`
- Ассоциации: InventoryItem, Bin

### ReplenishmentTask — replenishment_task.h / replenishment_task.cpp (`class ReplenishmentTask : public Task`)
- Поля (4): `Product* product`, `Bin* sourceBin`, `StorageZone* targetZone`,
  `double targetQuantity`
- Методы (4): `void execute()` (переопределение),
  `double calculateDeficit(double currentQuantity) const`,
  `bool isNeeded(double currentQuantity) const`, `void confirm()`
- Ассоциации: Product, Bin, StorageZone

### TaskDispatcher — task_dispatcher.h / task_dispatcher.cpp
- Поля (4): `Id dispatcherId`, `std::vector<Task*> queue`,
  `std::vector<Task*> activeTasks`, `std::vector<Employee*> workers`
- Методы (6): `void dispatch()` (берёт первую задачу из очереди и назначает
  доступного работника, иначе throw `WorkerNotAvailableException`),
  `void cancelTask(Task* task)` (throw `TaskNotFoundException`),
  `void prioritize(Task* task, TaskPriority priority)` (throw `TaskNotFoundException`),
  `std::vector<Task*> getPending() const`,
  `void assignWorker(Employee* worker)` (throw `WorkerNotAvailableException`),
  `std::string getStats() const`
- Ассоциации: Task, Employee

### Wave — wave.h / wave.cpp
- Поля (6): `Id waveId`, `std::string number`, `std::vector<Task*> tasks`,
  `WaveStatus status`, `int cutoffHour`, `std::vector<Employee*> pickers`
- Методы (5): `void open()` (throw `InvalidOrderException`, если уже Closed),
  `void close()`, `void addTask(Task* task)`, `int countTasks() const`,
  `bool isClosed() const`
- Ассоциации: Task, Employee

### PickPath — pick_path.h / pick_path.cpp
- Поля (4): `Id pathId`, `std::vector<Bin*> stops`, `double distanceMeters`,
  `std::string algorithm`
- Методы (5): `void addStop(Bin* bin)`,
  `double getTotalDistance() const` (расстояние между соседними ячейками:
  |binId| × 1.5 м), `void optimize()` (сортировка по коду ячейки),
  `void reverse()`, `bool containsBin(const Bin* bin) const`
- Ассоциации: Bin

---

## Группа 6. Персонал

### Employee — employee.h / employee.cpp
- Поля (9): `Id employeeId`, `std::string firstName`, `std::string lastName`,
  `Date hireDate`, `std::string position`, `double salary`,
  `std::string phone`, `bool active`, `Address* homeAddress`
- Методы (6): `std::string getFullName() const`, `void deactivate()`,
  `void changePhone(const std::string& newPhone)`,
  `int yearsOfWork(const Date& today) const`, `std::string getInitials() const`,
  `bool isActive() const`
- Ассоциации: Address

### Picker — picker.h / picker.cpp (`class Picker : public Employee`)
- Поля (4): `double efficiency`, `StorageZone* assignedZone`,
  `int tasksCompleted`, `Shift* shift`
- Методы (4): `void completeTask()`, `double getEfficiency() const`,
  `void assignZone(StorageZone* zone)`, `void resetCounter()`
- Ассоциации: StorageZone, Shift (плюс Employee)

### ForkliftOperator — forklift_operator.h / forklift_operator.cpp (`class ForkliftOperator : public Employee`)
- Поля (4): `std::string licenseNumber`, `Date certifiedUntil`,
  `Forklift* forklift`, `int loadsHandled`
- Методы (4): `void operateForklift(Forklift* machine)`
  (throw `EquipmentUnavailableException`, если !machine->isAvailable()),
  `void renewCertification(const Date& newDate)`,
  `bool isCertified(const Date& today) const`, `void handleLoad()`
- Ассоциации: Forklift (плюс Employee)

### Supervisor — supervisor.h / supervisor.cpp (`class Supervisor : public Employee`)
- Поля (4): `std::vector<Employee*> team`, `Shift* shift`,
  `int overrideCount`, `int permissionLevel`
- Методы (4): `void approveOverride()`,
  `void assignTask(Task* task, Employee* worker)`
  (throw `TaskNotFoundException` / `WorkerNotAvailableException`),
  `bool reviewCount(InventoryCount* count)` (true, если без расхождений),
  `void addTeamMember(Employee* member)`
- Ассоциации: Employee, Shift, Task, InventoryCount (плюс Employee)

### InventoryController — inventory_controller.h / inventory_controller.cpp (`class InventoryController : public Employee`)
- Поля (4): `Date lastCountDate`, `double accuracy`, `int countsDone`,
  `StorageZone* assignedZone`
- Методы (4): `void planCount(InventoryCount* count)`,
  `void recordCount(InventoryCount* count)` (обновляет lastCountDate,
  увеличивает countsDone), `double getAccuracy() const`,
  `void assignZone(StorageZone* zone)`
- Ассоциации: InventoryCount, StorageZone (плюс Employee)

### Shift — shift.h / shift.cpp
- Поля (6): `Id shiftId`, `std::string name`, `int startHour`, `int endHour`,
  `std::vector<Employee*> workers`, `int workDays`
- Методы (5): `void addWorker(Employee* worker)`,
  `void removeWorker(Employee* worker)`, `double getHours() const`
  (учитывая переход через полночь), `bool overlaps(const Shift& other) const`,
  `bool isNightShift() const`
- Ассоциации: Employee

---

## Группа 7. Партнёры и транспорт

### Supplier — supplier.h / supplier.cpp
- Поля (8): `Id supplierId`, `std::string name`, `Address* address`,
  `std::string phone`, `double rating`, `int leadTimeDays`,
  `int contractsCount`, `std::vector<PurchaseOrder*> orders`
- Методы (5): `void rate(double newRating)` (throw `InvalidProductDataException`
  вне диапазона 0..5), `int getLeadTime() const`, `bool isReliable() const`
  (rating >= 4.0 && leadTimeDays <= 14),
  `void addOrder(PurchaseOrder* order)`, `std::string getSummary() const`
- Ассоциации: Address, PurchaseOrder

### Customer — customer.h / customer.cpp
- Поля (7): `Id customerId`, `std::string name`, `Address* address`,
  `std::string phone`, `int ordersCount`, `double discountPercent`,
  `CustomerLevel level`
- Методы (5): `void addOrder(WarehouseOrder* order)` (увеличивает ordersCount,
  повышает level при 10/25/50 заказах), `void applyDiscount(double percent)`
  (throw `InvalidProductDataException`, если < 0 или > 50),
  `bool isVip() const`, `void upgradeLevel()`, `std::string getSummary() const`
- Ассоциации: Address, WarehouseOrder

### Carrier — carrier.h / carrier.cpp
- Поля (5): `Id carrierId`, `std::string name`, `double rating`,
  `Date contractEnd`, `std::vector<Truck*> trucks`
- Методы (5): `void assignTruck(Truck* truck)`,
  `void assignShipment(Shipment* shipment)` (throw `InvalidShipmentException`,
  если !shipment->isReady()), `double calculateCost(double distanceKm) const`
  (базовый тариф 30 ₽/км), `bool isAvailable() const`,
  `void renewContract(const Date& newEnd)`
- Ассоциации: Truck, Shipment

### Truck — truck.h / truck.cpp
- Поля (7): `Id truckId`, `std::string plateNumber`, `double capacityKg`,
  `double volumeM3`, `TruckStatus status`, `double mileageKm`,
  `double currentLoadKg`
- Методы (5): `void load(double weightKg)` (throw `OverCapacityException`),
  `void unload(double weightKg)` (throw `InvalidShipmentException`, если больше загруженного),
  `bool isOverloaded() const`, `void addMileage(double km)`,
  `bool needsService() const` (пробег ≥ 100000 км)
- Ассоциации: —

### Driver — driver.h / driver.cpp
- Поля (5): `std::string licenseClass`, `int experienceYears`, `Truck* truck`,
  `int routesDone`, `bool available`
- Методы (5): `void drive()` (throw `WorkerNotAvailableException`, если недоступен
  или без грузовика), `void assignTruck(Truck* newTruck)`, `void addRoute()`,
  `bool isAvailable() const`, `int getExperience() const`
- Ассоциации: Truck

### Route — route.h / route.cpp
- Поля (6): `Id routeId`, `std::string name`, `std::vector<Address*> stops`,
  `double distanceKm`, `double estimatedHours`, `Driver* driver`
- Методы (5): `void addStop(Address* stop)`, `double getTotalDistance() const`
  (0, если меньше 2 точек; иначе distanceKm + 12 на каждую лишнюю точку),
  `double estimateTime(double speedKmh) const`,
  `void optimize()` (дедупликация одинаковых адресов), `void assignDriver(Driver* newDriver)`
- Ассоциации: Address, Driver

---

## Группа 8. Оборудование и качество

### Forklift — forklift.h / forklift.cpp
- Поля (8): `Id forkliftId`, `std::string model`, `std::string serialNumber`,
  `double maxCapacityKg`, `EquipmentStatus status`, `double hoursWorked`,
  `ForkliftOperator* assignedOperator`, `std::vector<MaintenanceRecord*> maintenance`
- Методы (6): `bool lift(double weightKg)` (throw `EquipmentUnavailableException`,
  если не Idle; false при превышении грузоподъёмности),
  `bool isAvailable() const`, `void reportBreakdown()`,
  `void addHours(double hours)`, `void assignOperator(ForkliftOperator* op)`,
  `void addMaintenanceRecord(MaintenanceRecord* record)`
- Ассоциации: ForkliftOperator, MaintenanceRecord

### MaintenanceRecord — maintenance_record.h / maintenance_record.cpp
- Поля (7): `Id recordId`, `Forklift* forklift`, `Date maintenanceDate`,
  `MaintenanceType maintenanceType`, `double cost`, `std::string technicianName`,
  `double downtimeHours`
- Методы (3): `void close()` (проверка technicianName непустое — иначе
  throw `EquipmentUnavailableException`), `double getCost() const`,
  `bool isEmergency() const`
- Ассоциации: Forklift

### QualityInspection — quality_inspection.h / quality_inspection.cpp
- Поля (7): `Id inspectionId`, `GoodsReceipt* receipt`, `Employee* inspector`,
  `InspectionStatus status`, `std::vector<DefectRecord*> defects`,
  `int samplesChecked`, `int passedCount`
- Методы (5): `void start()`, `void pass()`,
  `void fail()` (throw `QualityInspectionFailedException`, если дефектов нет),
  `void addDefect(DefectRecord* defect)`, `double getPassRate() const`
- Ассоциации: GoodsReceipt, Employee, DefectRecord

### DefectRecord — defect_record.h / defect_record.cpp
- Поля (5): `Id defectId`, `QualityInspection* inspection`,
  `std::string defectType`, `DefectSeverity severity`, `bool resolved`
- Методы (3): `void classify(DefectSeverity newSeverity)`,
  `bool isCritical() const`, `void resolve()`
- Ассоциации: QualityInspection

---

## Группа 9. Сервисы и агрегаты

### WarehouseManager — warehouse_manager.h / warehouse_manager.cpp
- Поля (6): `Id managerId`, `Warehouse* warehouse`,
  `std::vector<Employee*> employees`, `TaskDispatcher* dispatcher`,
  `InventoryService* inventory`, `ReportGenerator* reports`
- Методы (6): `GoodsReceipt* receiveGoods(Supplier* supplier, PurchaseOrder* purchaseOrder)`
  (throw `SupplierNotFoundException` при nullptr), `WarehouseOrder* registerOrder(Customer* customer)`
  (throw `InvalidOrderException` при nullptr), `void shipOrder(Shipment* shipment)`
  (throw `InvalidShipmentException`, если не готова), `void assignTask(Task* task)`,
  `std::string generateReport(ReportType type)`, `Employee* findEmployee(Id employeeId) const`
- Ассоциации: Warehouse, Employee, TaskDispatcher, InventoryService,
  ReportGenerator, Supplier, PurchaseOrder, Customer, WarehouseOrder, Shipment, Task

### InventoryService — inventory_service.h / inventory_service.cpp
- Поля (4): `Id serviceId`, `std::vector<InventoryItem*> items`,
  `StockLedger* ledger`, `PriceList* prices`
- Методы (6): `void addItem(InventoryItem* item)`,
  `InventoryItem* findItem(Id itemId) const`,
  `double getTotalValue() const`,
  `void reserveStock(Product* product, double amount)`
  (throw `ProductNotFoundException` / `InsufficientStockException`),
  `void releaseStock(Product* product, double amount)`,
  `void removeItem(InventoryItem* item)`
- Ассоциации: InventoryItem, StockLedger, PriceList, Product

### ReportGenerator — report_generator.h / report_generator.cpp
- Поля (6): `Id reportId`, `std::string title`, `Date periodStart`,
  `Date periodEnd`, `Employee* generatedBy`, `int rows`
- Методы (5): `std::string generateStockReport(Warehouse* warehouse)`,
  `std::string generateTaskReport(const std::vector<Task*>& tasks)`,
  `std::string exportCsv(const std::vector<std::string>& header) const`,
  `std::string summarize() const`, `void signOff(Employee* signer)`
- Ассоциации: Warehouse, Task, Employee

### AuditLog — audit_log.h / audit_log.cpp
- Поля (4): `Id logId`, `std::vector<AuditEntry*> entries`, `bool active`,
  `int maxEntries`
- Методы (5): `void record(AuditEntry* entry)` (throw `OverCapacityException`
  при переполнении, `WarehouseException` при неактивном журнале),
  `std::vector<AuditEntry*> search(const std::string& query) const`,
  `void clear()`, `int countEntries() const`, `std::string exportEntries() const`
- Ассоциации: AuditEntry

### AuditEntry — audit_entry.h / audit_entry.cpp
- Поля (5): `Id entryId`, `Date timestamp`, `Employee* actor`,
  `std::string action`, `std::string details`
- Методы (3): `std::string describe() const`,
  `bool belongsTo(const Employee* employee) const`,
  `bool isSameDay(const Date& other) const`
- Ассоциации: Employee

---

## Дополнительные доступы (добавлены после проектирования)

Геттеры/сеттеры, необходимые, чтобы методы одного класса могли читать
состояние ассоциированного класса (его поля private):

| Класс | Добавлено | Зачем |
|---|---|---|
| StorageZone | `std::string getName() const` | `Warehouse::findZone` |
| Rack | `std::string getCode() const`, `double getMaxLoad() const` | `StorageZone::findRack`, `StorageZone::getUtilization` |
| Shelf | `double getMaxWeight() const` | `Rack::getFreeLoad` |
| Bin | `double getMaxWeight() const`, `Id getId() const` | `Shelf::getFreeWeight`, `PickPath::getTotalDistance/optimize` |
| Product | `double getWeightKg() const` | `WarehouseOrder::getTotalWeight`, `Shipment::calculateWeight`, `InventoryItem::getWeight` |
| OrderLine | `Product* getProduct() const` | `WarehouseOrder::getTotalWeight` |
| ShipmentLine | `Product* getProduct() const`, `double getQuantity() const` | `Shipment::calculateWeight/printManifest` |
| ReturnLine | поле `double unitPrice`, `double getSum() const` | `ReturnOrder::calculateRefund` |
| InventoryItem | `Product* getProduct() const`, `void moveTo(Bin*)`, `double getWeight() const` | `InventoryService::reserveStock`, `Putaway/MoveTask::execute` |
| StockMovement | `InventoryItem* getItem() const`, `double getQuantity() const` | `StockLedger::getBalance` |
| ReceiptLine | `double getReceivedQuantity() const` | `GoodsReceipt::getReceivedQuantity` |
| Task | public `std::string getStatusText() const`; protected `void setStatus(TaskStatus)`, `TaskStatus getStatus() const` | отчёт `ReportGenerator`, статусы в наследниках |
| TaskDispatcher | `void enqueue(Task* task)` | `WarehouseManager::assignTask` |
| AuditEntry | `Employee* getActor() const` | `AuditLog::search` |
| Warehouse | `std::string getName() const` | `ReportGenerator::generateStockReport` |
| InventoryCount | `void attachController(InventoryController*)`, `Date getPlannedDate() const` | `InventoryController::planCount/recordCount` |

## Семантика реализации (договорённости для методов)

- `PickTask::pick(amount)` — throw `InvalidShipmentException`, если `amount`
  больше `shipmentLine->getRemaining()`; увеличивает `pickedQuantity` и
  прокидывает `shipmentLine->pick(amount)`.
- `PickTask::getProgress()` — `pickedQuantity / (pickedQuantity + remaining)`,
  0 при нулевом знаменателе; `verify()` — строка отгрузки полностью собрана.
- `PutawayTask::execute()` — `item->moveTo(targetBin)`;
  `confirm()` — `targetBin->occupy(item->getWeight())`.
- `MoveTask::execute()` — `fromBin->release()`, `toBin->occupy(item->getWeight())`,
  `item->moveTo(toBin)`.
- `Shipment::loadTruck()` — throw `InvalidShipmentException`, если `truck == nullptr`;
  ошибку грузоподъёмности (`OverCapacityException`) из `Truck::load` пробрасывать как есть.
- `TaskDispatcher::dispatch()` — назначает первого доступного (`isActive()`)
  работника на первые задачи очереди через `assign()` + `start()`.
- `Task::start()` — throw `WorkerNotAvailableException` при отсутствии
  `assignee`; throw `WarehouseException` для завершённых/отменённых задач.
- `StorageZone::getUtilization()` — `Σ(rack->getMaxLoad() − rack->getFreeLoad()) / capacityKg`.
- `Shelf::getFreeWeight()` — `maxWeightKg − Σ(maxWeight ячейки − её свободный ресурс)`.
- `StockLedger::getBalance(product)` — `Σ quantity` для входящих − для исходящих
  по позициям этого товара.
- `InventoryController::planCount(count)` — `count->attachController(this)`;
  `recordCount(count)` — `lastCountDate = count->getPlannedDate()`, `countsDone++`.
- `Customer::addOrder(order)` — `ordersCount++`, повышение уровня при
  10/25/50 заказах.
- Синтаксическая проверка каждого файла:
  `g++ -std=c++17 -fsyntax-only -Iinclude src/<имя>.cpp`
