# Лабораторная работа №3. Объектная модель домена «Система управления складом»

## Предметная область

**Система управления складом (WMS)** — программный контур, который описывает
физическую и операционную деятельность распределительного центра: склад как
совокупность зон, стеллажей, полок и адресных ячеек; номенклатуру товаров
(категории, единицы измерения, штрихкоды, партии, серийные экземпляры,
паллеты); запасы и их учёт (позиции inventory, движения, журнал, инвентаризации);
документы заказов (заказы клиентов, заявки на закупку, приёмки, отгрузки,
возвраты); задачи и планирование (сборка, размещение, перемещение,
пополнение, диспетчеризация, волны); персонал (кладовщики, операторы
погрузчиков, супервайзеры, контролёры инвентаризации, смены); партнёров и
транспорт (поставщики, покупатели, перевозчики, грузовики, водители, маршруты);
оборудование и качество (погрузчики, ТО, входной контроль, дефекты); а также
сервисы и агрегаты (менеджер склада, инвентарный сервис, генератор отчётов,
журнал аудита).

Модель построена на наследовании (`Task`, `Employee`), включении объектов
(ассоциации) и собственной иерархии исключений. Язык реализации — C++
(единый стиль с `lab1`/`lab2`).

### Итоговая статистика

| Показатель | Требуется | Получено |
|---|---|---|
| Классы (без исключений) | ≥ 50 | **60** |
| Поля | ≥ 150 | **361** |
| Поведения (методы) | ≥ 100 | **335** |
| Ассоциации | ≥ 30 | **127** |
| Классы исключений | ≥ 12 | **20** |

## Сводная таблица классов

Формат строки: `Класс | число полей | число методов | связанные классы`.

| Класс | Поля | Методы | Ассоциации (связанные классы) |
|---|---|---|---|
| Address | 6 | 4 | — |
| Aisle | 5 | 4 | Rack, StorageZone |
| AuditEntry | 5 | 4 | Employee |
| AuditLog | 4 | 5 | AuditEntry |
| Barcode | 4 | 4 | — |
| Batch | 7 | 6 | Product |
| Bin | 6 | 7 | Shelf |
| Carrier | 5 | 5 | Shipment, Truck |
| CountLine | 6 | 5 | Bin, InventoryCount |
| Customer | 7 | 5 | Address, WarehouseOrder |
| DefectRecord | 5 | 3 | QualityInspection |
| Dock | 5 | 4 | — |
| Driver | 5 | 5 | Truck |
| Employee | 9 | 7 | Address |
| Forklift | 8 | 6 | ForkliftOperator, MaintenanceRecord |
| ForkliftOperator | 4 | 4 | Forklift |
| GoodsReceipt | 9 | 8 | Dock, Employee, PurchaseOrder, ReceiptLine, Supplier |
| InventoryController | 4 | 4 | InventoryCount, StorageZone |
| InventoryCount | 6 | 8 | CountLine, InventoryController, StorageZone |
| InventoryItem | 9 | 11 | Batch, Bin, Product |
| InventoryService | 4 | 6 | InventoryItem, PriceList, Product, StockLedger |
| MaintenanceRecord | 7 | 3 | Forklift |
| MoveTask | 4 | 3 | Bin, InventoryItem |
| OrderLine | 7 | 7 | Product, WarehouseOrder |
| Pallet | 6 | 5 | InventoryItem, Product |
| PickPath | 4 | 5 | Bin |
| PickTask | 4 | 4 | Pallet, PickPath, ShipmentLine |
| Picker | 4 | 4 | Shift, StorageZone |
| PriceList | 5 | 4 | Product |
| Product | 10 | 7 | Barcode, ProductCategory, UnitOfMeasure |
| ProductCategory | 5 | 5 | — |
| PurchaseLine | 6 | 4 | Product, PurchaseOrder |
| PurchaseOrder | 7 | 6 | PurchaseLine, Supplier, Warehouse |
| PutawayTask | 4 | 4 | Bin, InventoryItem, Pallet |
| QualityInspection | 7 | 5 | DefectRecord, Employee, GoodsReceipt |
| Rack | 5 | 7 | Aisle, Shelf |
| ReceiptLine | 7 | 6 | Batch, GoodsReceipt, Product |
| ReplenishmentTask | 4 | 4 | Bin, Product, StorageZone |
| ReportGenerator | 6 | 5 | Employee, Task, Warehouse |
| ReturnLine | 7 | 5 | Product, ReturnOrder |
| ReturnOrder | 7 | 5 | Customer, ReturnLine |
| Route | 6 | 5 | Address, Driver |
| SerialItem | 6 | 5 | Batch, Product |
| Shelf | 5 | 6 | Bin, Rack |
| Shift | 6 | 5 | Employee |
| Shipment | 10 | 7 | Address, Carrier, Customer, ShipmentLine, Truck |
| ShipmentLine | 6 | 7 | Product, Shipment |
| StockLedger | 3 | 5 | Product, StockMovement |
| StockMovement | 9 | 8 | Bin, Employee, InventoryItem |
| StorageZone | 7 | 7 | Rack |
| Supervisor | 4 | 4 | Employee, InventoryCount, Shift, Task |
| Supplier | 8 | 5 | Address, PurchaseOrder |
| Task | 8 | 11 | Employee |
| TaskDispatcher | 4 | 7 | Employee, Task |
| Truck | 7 | 6 | — |
| UnitOfMeasure | 5 | 4 | — |
| Warehouse | 7 | 8 | Address, Dock, Employee, StorageZone |
| WarehouseManager | 6 | 8 | Customer, Employee, GoodsReceipt, InventoryService, PurchaseOrder, ReportGenerator, Shipment, Supplier, Task, TaskDispatcher, Warehouse, WarehouseOrder |
| WarehouseOrder | 9 | 9 | Customer, OrderLine |
| Wave | 6 | 5 | Employee, Task |

## Иерархия наследования

```
Task (абстрактный)
├── PickTask
├── PutawayTask
├── MoveTask
└── ReplenishmentTask

Employee
├── Picker
├── ForkliftOperator
├── Supervisor
└── InventoryController
```

## Детальное описание классов

### Группа 1. Инфраструктура склада

**Address** — почтовый адрес (поставщика, покупателя, склада, маршрута).
- Поля (6): `country`, `region`, `city`, `street`, `house`, `postalCode`.
- Методы (4): `format()` — отформатированная строка адреса; `sameCity()` —
  сравнить город с другим адресом; `relocate()` — перенести в другой
  город/улицу; `validate()` — проверить обязательные части (иначе
  `InvalidAddressException`).

**Warehouse** — склад: главный физический агрегат с зонами, доками и штатом.
- Поля (7): `warehouseId`, `name`, `address`, `zones`, `docks`, `staff`,
  `capacityKg`.
- Методы (8): `addZone()` — добавить зону; `removeZone()` — убрать зону;
  `addDock()` — добавить док; `addEmployee()` — зачислить работника в штат;
  `getUtilization()` — средняя загрузка по зонам; `isFull()` — утилизация
  ≥ 100 %; `findZone()` — найти зону по имени; `getName()` — геттер `name`.

**StorageZone** — зона хранения (сухая/скоропортящаяся/опасная и т. д.).
- Поля (7): `zoneId`, `name`, `zoneType`, `racks`, `minTemp`, `maxTemp`,
  `capacityKg`.
- Методы (7): `addRack()` — добавить стеллаж (иначе `OverCapacityException`);
  `removeRack()` — удалить стеллаж; `findRack()` — найти стеллаж по коду;
  `getUtilization()` — отношение суммарной массы стеллажей к `capacityKg`;
  `isClimateControlled()` — зона с холодом/заморозкой; `getFreeCapacity()` —
  свободная вместимость; `getName()` — геттер `name`.

**Aisle** — проход (ряд) между стеллажами в зоне.
- Поля (5): `aisleId`, `letter`, `zone`, `racks`, `lengthMeters`.
- Методы (4): `addRack()` — добавить стеллаж в проход; `getRack()` — стеллаж
  по индексу; `countRacks()` — число стеллажей; `getLength()` — длина прохода.

**Rack** — стеллаж с уровнями-полками.
- Поля (5): `rackId`, `code`, `aisle`, `shelves`, `maxLoadKg`.
- Методы (7): `addShelf()` — добавить полку; `removeShelf()` — удалить полку;
  `getShelf()` — полка по уровню; `getFreeLoad()` — свободная нагрузка
  (`maxLoadKg` − сумма предельных весов полок); `isFull()` — полок хватило
  на весь предел; `getCode()` — геттер `code`; `getMaxLoad()` — геттер
  `maxLoadKg`.

**Shelf** — полка стеллажа, ярус ячеек.
- Поля (5): `shelfId`, `rack`, `level`, `bins`, `maxWeightKg`.
- Методы (6): `addBin()` — добавить ячейку; `getBin()` — ячейка по индексу;
  `countFreeBins()` — число свободных ячеек; `isFree()` — есть ли свободная
  ячейка; `getFreeWeight()` — свободный вес полки; `getMaxWeight()` —
  геттер `maxWeightKg`.

**Bin** — адресная ячейка хранения (место размещения позиции).
- Поля (6): `binId`, `code`, `shelf`, `occupied`, `currentWeightKg`,
  `maxWeightKg`.
- Методы (7): `occupy()` — занять ячейку с заданным весом (иначе
  `LocationNotAvailableException`); `release()` — освободить; `canHold()` —
  влезет ли вес; `getFreeCapacity()` — свободная грузоподъёмность;
  `isAvailable()` — свободна ли; `getMaxWeight()` — геттер `maxWeightKg`;
  `getId()` — геттер `binId`.

**Dock** — погрузочно-разгрузочный док.
- Поля (5): `dockId`, `number`, `dockType`, `busy`, `scheduledArrivals`.
- Методы (4): `book()` — занять док (иначе `LocationNotAvailableException`);
  `release()` — освободить; `isAvailable()` — свободен ли; `scheduleArrival()` —
  заявить прибытие (перебор > 10 — `OverCapacityException`).

### Группа 2. Номенклатура и товары

**ProductCategory** — иерархическая категория товаров с классом опасности.
- Поля (5): `categoryId`, `name`, `parent`, `children`, `hazardClass`.
- Методы (5): `addSubcategory()` — добавить подкатегорию; `isHazardous()` —
  опасный ли класс; `getPath()` — путь «Родитель/Дочерняя»; `hasChildren()` —
  есть ли подкатегории; `contains()` — входит ли категория в поддерево.

**UnitOfMeasure** — единица измерения с коэффициентом к базовой.
- Поля (5): `unitId`, `symbol`, `name`, `baseUnit`, `factor`.
- Методы (4): `convert()` — перевести в другую единицу (иначе
  `InvalidProductDataException`); `isBase()` — базовая ли единица; `sameAs()` —
  совпадает ли с другой единицей; `formatQuantity()` — отформатировать
  количество.

**Barcode** — штрихкод товара.
- Поля (4): `barcodeId`, `value`, `symbology`, `checkDigit`.
- Методы (4): `isValid()` — корректность длины и checkDigit; `checksum()` —
  сумма чередующихся цифр; `matches()` — совпадает ли с кандидатом; `encode()` —
  закодировать значение и вычислить checkDigit.

**Product** — карточка товара (SKU, единица, штрихкод, вес, объём, срок годности).
- Поля (10): `productId`, `sku`, `name`, `category`, `unit`, `barcode`,
  `weightKg`, `volumeM3`, `shelfLifeDays`, `requiresSerial`.
- Методы (7): `matchesBarcode()` — совпадение со штрихкодом; `hasSerial()` —
  серийный ли товар; `isValidSku()` — корректность SKU; `changeCategory()` —
  сменить категорию; `isPerishable()` — скоропортящийся ли; `describe()` —
  описание для отчётов; `getWeightKg()` — геттер `weightKg`.

**Batch** — партия товара с датами выработки и годности.
- Поля (7): `batchId`, `product`, `supplierLot`, `productionDate`,
  `expirationDate`, `quantity`, `traceCode`.
- Методы (6): `isExpired()` — просрочена ли на заданную дату; `daysToExpiry()` —
  дней до истечения; `take()` — списать количество (иначе
  `InsufficientStockException`); `merge()` — слить с другой партией того же
  товара; `isPerishable()` — у товара ли есть срок годности; `getRemaining()` —
  остаток партии.

**SerialItem** — серийный экземпляр товара.
- Поля (6): `serialId`, `product`, `batch`, `serialNumber`, `status`,
  `registeredAt`.
- Методы (5): `registerItem()` — зарегистрировать (пустой номер —
  `InvalidProductDataException`); `deactivate()` — вывести из оборота;
  `isAvailable()` — доступен ли; `setStatus()` — установить статус;
  `getSerial()` — геттер `serialNumber`.

**Pallet** — паллета (лоток) для сбора позиций.
- Поля (6): `palletId`, `code`, `maxWeightKg`, `items`, `currentWeightKg`,
  `format`.
- Методы (5): `load()` — положить позицию (перебор — `OverCapacityException`);
  `unload()` — снять позицию; `getFreeWeight()` — свободный вес; `isFull()` —
  заполнена ли; `containsProduct()` — содержит ли позиции товара.

### Группа 3. Запасы и учёт

**InventoryItem** — позиция запаса: товар в конкретной ячейке/партии.
- Поля (9): `itemId`, `product`, `batch`, `bin`, `quantity`,
  `reservedQuantity`, `unitCost`, `status`, `receivedDate`.
- Методы (11): `reserve()` — зарезервировать (иначе
  `InsufficientStockException`); `release()` — снять резерв; `increase()` —
  приход; `decrease()` — расход (иначе `InsufficientStockException`);
  `getAvailable()` — доступный остаток; `isDepleted()` — исчерпана ли;
  `getValue()` — суммарная стоимость; `getProduct()` — геттер `product`;
  `moveTo()` — перенести в другую ячейку; `getWeight()` — вес позиции;
  `getId()` — геттер `itemId`.

**StockMovement** — движение запаса (приход/расход/перемещение).
- Поля (9): `movementId`, `item`, `movementType`, `quantity`, `fromBin`,
  `toBin`, `timestamp`, `performer`, `reason`.
- Методы (8): `validate()` — корректность движения (иначе
  `InvalidMovementException`); `isIncoming()` — входящее ли; `isOutgoing()` —
  исходящее ли; `describe()` — текстовое описание; `getOpposite()` —
  противоположный тип движения; `getItem()` — геттер `item`; `getQuantity()` —
  геттер `quantity`; `getTimestamp()` — геттер `timestamp`.

**StockLedger** — журнал движений запасов.
- Поля (3): `ledgerId`, `entries`, `title`.
- Методы (5): `append()` — добавить движение; `countEntries()` — число
  записей; `getBalance()` — баланс по товару (входящие − исходящие);
  `getPeriodEntries()` — записи за период; `summarize()` — сводка журнала.

**InventoryCount** — инвентаризация зоны со строками подсчёта.
- Поля (6): `countId`, `zone`, `lines`, `status`, `plannedDate`, `controller`.
- Методы (8): `addLine()` — добавить строку; `start()` — начать (закрытая —
  `CountAlreadyClosedException`); `close()` — закрыть; `calculateDelta()` —
  суммарное расхождение; `hasDiscrepancy()` — есть ли расхождения; `isClosed()` —
  закрыта ли; `attachController()` — прикрепить контролёра; `getPlannedDate()` —
  геттер `plannedDate`.

**CountLine** — строка инвентаризации (ожидание/факт по ячейке).
- Поля (6): `lineId`, `count`, `bin`, `expectedQuantity`, `actualQuantity`,
  `comment`.
- Методы (5): `setActual()` — внести факт; `getDelta()` — расхождение;
  `isMatch()` — совпало ли; `addComment()` — добавить комментарий;
  `clearComment()` — очистить комментарий.

**PriceList** — прайс-лист с валютой и скидкой.
- Поля (5): `priceListId`, `currency`, `updatedAt`, `discountPercent`,
  `entries`.
- Методы (4): `getPrice()` — цена товара (нет товара —
  `ProductNotFoundException`); `updatePrice()` — обновить цену (отрицательная —
  `InvalidProductDataException`); `applyDiscount()` — применить скидку;
  `calculateCost()` — стоимость количества товара.

### Группа 4. Документы заказов

**WarehouseOrder** — заказ клиента (отгрузочное требование).
- Поля (9): `orderId`, `number`, `orderType`, `customer`, `lines`, `status`,
  `createdAt`, `priority`, `dueDate`.
- Методы (9): `addLine()` — добавить строку; `removeOrderLine()` — удалить
  строку; `confirm()` — подтвердить (не New — `InvalidOrderException`);
  `cancel()` — отменить; `getTotalWeight()` — суммарный вес; `calculateTotal()` —
  сумма по строкам; `isReady()` — все строки отгружены; `changePriority()` —
  сменить приоритет; `setCustomer()` — установить покупателя.

**OrderLine** — строка заказа клиента.
- Поля (7): `lineId`, `order`, `product`, `quantity`, `shippedQuantity`,
  `unitPrice`, `status`.
- Методы (7): `ship()` — отгрузить количество (перебор остатка —
  `InvalidShipmentException`); `cancel()` — отменить строку; `getRemaining()` —
  остаток к отгрузке; `isFullyShipped()` — отгружена ли полностью;
  `getSum()` — сумма строки; `getProduct()` — геттер `product`;
  `getQuantity()` — геттер `quantity`.

**PurchaseOrder** — заявка на закупку поставщику.
- Поля (7): `purchaseId`, `number`, `supplier`, `lines`, `expectedDate`,
  `status`, `warehouse`.
- Методы (6): `addLine()` — добавить строку; `confirm()` — подтвердить
  (Cancelled/Received — `InvalidOrderException`); `cancel()` — отменить;
  `getCost()` — суммарная стоимость; `isOpen()` — открыта ли; `receiveAll()` —
  принять всё заказанное.

**PurchaseLine** — строка закупочной заявки.
- Поля (6): `lineId`, `purchaseOrder`, `product`, `orderedQuantity`,
  `receivedQuantity`, `unitPrice`.
- Методы (4): `receive()` — принять поступление (перебор заказанного —
  `InvalidOrderException`); `getRemaining()` — остаток к приёмке;
  `isComplete()` — принято ли всё; `getSum()` — сумма строки.

**GoodsReceipt** — приёмка товара на склад (по доку и заявке).
- Поля (9): `receiptId`, `number`, `supplier`, `purchaseOrder`, `lines`,
  `status`, `arrivedDate`, `dock`, `inspector`.
- Методы (8): `start()` — начать приёмку; `complete()` — завершить (строки с
  повреждениями — `QualityInspectionFailedException`); `addLine()` — добавить
  строку; `reject()` — отклонить; `getReceivedQuantity()` — суммарно принято;
  `isFinished()` — завершена ли; `setSupplier()` — установить поставщика;
  `setPurchaseOrder()` — установить заявку.

**ReceiptLine** — строка приёмки (ожидание/приём/повреждение).
- Поля (7): `lineId`, `receipt`, `product`, `expectedQuantity`,
  `receivedQuantity`, `damagedQuantity`, `batch`.
- Методы (6): `accept()` — принять количество; `reject()` — отклонить
  количество; `getDelta()` — расхождение с ожиданием; `isMatch()` — совпало ли;
  `hasDamage()` — есть ли повреждения; `getReceivedQuantity()` — геттер
  `receivedQuantity`.

**Shipment** — отгрузка заказа клиенту.
- Поля (10): `shipmentId`, `number`, `customer`, `carrier`, `lines`, `status`,
  `shipDate`, `destination`, `totalWeight`, `truck`.
- Методы (7): `addLine()` — добавить строку; `dispatch()` — отправить (не
  готова — `InvalidShipmentException`); `cancel()` — отменить;
  `calculateWeight()` — пересчитать вес; `isReady()` — все строки собраны;
  `loadTruck()` — погрузить в грузовик (нет грузовика —
  `InvalidShipmentException`); `printManifest()` — печатный манифест.

**ShipmentLine** — строка отгрузки (сборка и упаковка).
- Поля (6): `lineId`, `shipment`, `product`, `quantity`, `pickedQuantity`,
  `packed`.
- Методы (7): `pick()` — собрать количество (перебор —
  `InvalidShipmentException`); `pack()` — упаковать; `cancel()` — отменить;
  `getRemaining()` — остаток к сборке; `isPicked()` — собрана ли;
  `getProduct()` — геттер `product`; `getQuantity()` — геттер `quantity`.

**ReturnOrder** — возврат от клиента.
- Поля (7): `returnId`, `number`, `customer`, `reason`, `lines`, `status`,
  `refundAmount`.
- Методы (5): `addLine()` — добавить строку возврата; `approve()` — одобрить
  (не Requested — `InvalidOrderException`); `reject()` — отклонить;
  `restock()` — вернуть пригодные строки в продажу; `calculateRefund()` —
  сумма возврата.

**ReturnLine** — строка возврата с оценкой состояния.
- Поля (7): `lineId`, `returnOrder`, `product`, `quantity`, `unitPrice`,
  `condition`, `restocked`.
- Методы (5): `inspect()` — оценить состояние; `restock()` — вернуть в продажу
  (непригодно — `InvalidProductDataException`); `writeOff()` — списать;
  `isRestockable()` — пригодна ли к возврату; `getSum()` — сумма строки.

### Группа 5. Задачи и планирование

**Task** — абстрактная складская задача (база для четырёх типов).
- Поля (8): `taskId`, `taskType`, `status`, `priority`, `assignee`,
  `createdDate`, `deadline`, `description`.
- Методы (11): `execute()` — чисто виртуальное выполнение; `start()` —
  запустить (нет исполнителя — `WorkerNotAvailableException`); `complete()` —
  завершить; `cancel()` — отменить; `assign()` — назначить исполнителя
  (nullptr/неактивен — `WorkerNotAvailableException`); `isOverdue()` — просрочена
  ли на дату; `reschedule()` — перенести срок; `getStatusText()` — текстовое
  описание статуса; `setPriority()` — установить приоритет; `setStatus()` —
  установить статус (protected-доступ для наследников); `getStatus()` —
  прочитать статус (protected).

**PickTask** — задача сборки (комплектования) строки отгрузки.
- Поля (4): `shipmentLine`, `pickPath`, `pickedQuantity`, `pallet`.
- Методы (4): `execute()` — переопределённое выполнение; `pick()` — собрать
  количество (перебор остатка — `InsufficientStockException`); `getProgress()` —
  доля собранного; `verify()` — собрано ровно столько, сколько нужно.

**PutawayTask** — задача размещения позиции в ячейку.
- Поля (4): `item`, `targetBin`, `strategy`, `sourcePallet`.
- Методы (4): `execute()` — переопределённое выполнение (перенос в целевую
  ячейку); `chooseBin()` — выбор ячейки по стратегии (нет свободных —
  `LocationNotAvailableException`); `confirm()` — занять целевую ячейку;
  `isDone()` — выполнена ли.

**MoveTask** — задача перемещения между ячейками.
- Поля (4): `item`, `fromBin`, `toBin`, `reason`.
- Методы (3): `execute()` — переопределённое выполнение; `validate()` —
  проверка корректности (nullptr или совпадение ячеек —
  `InvalidMovementException`); `isSameLocation()` — одна ли ячейка.

**ReplenishmentTask** — задача пополнения зоны из ячейки-источника.
- Поля (4): `product`, `sourceBin`, `targetZone`, `targetQuantity`.
- Методы (4): `execute()` — переопределённое выполнение;
  `calculateDeficit()` — дефицит к целевому количеству; `isNeeded()` —
  нужно ли пополнение; `confirm()` — подтвердить пополнение.

**TaskDispatcher** — диспетчер: очередь задач и пул работников.
- Поля (4): `dispatcherId`, `queue`, `activeTasks`, `workers`.
- Методы (7): `dispatch()` — назначить первую задачу доступному работнику
  (нет — `WorkerNotAvailableException`); `cancelTask()` — отменить задачу
  (нет — `TaskNotFoundException`); `prioritize()` — сменить приоритет
  (нет — `TaskNotFoundException`); `getPending()` — ожидающие задачи;
  `assignWorker()` — добавить работника (неактивен —
  `WorkerNotAvailableException`); `getStats()` — статистика диспетчера;
  `enqueue()` — поставить задачу в очередь.

**Wave** — волна сборки: пакет задач, закрываемый по дедлайну.
- Поля (6): `waveId`, `number`, `tasks`, `status`, `cutoffHour`, `pickers`.
- Методы (5): `open()` — открыть волну (уже Closed — `InvalidOrderException`);
  `close()` — закрыть; `addTask()` — добавить задачу; `countTasks()` — число
  задач; `isClosed()` — закрыта ли.

**PickPath** — маршрут сборки по ячейкам.
- Поля (4): `pathId`, `stops`, `distanceMeters`, `algorithm`.
- Методы (5): `addStop()` — добавить точку; `getTotalDistance()` — суммарное
  расстояние; `optimize()` — оптимизация порядка обхода; `reverse()` —
  развернуть маршрут; `containsBin()` — входит ли ячейка в маршрут.

### Группа 6. Персонал

**Employee** — сотрудник склада (база для специализированных ролей).
- Поля (9): `employeeId`, `firstName`, `lastName`, `hireDate`, `position`,
  `salary`, `phone`, `active`, `homeAddress`.
- Методы (7): `getFullName()` — ФИО; `deactivate()` — уволить/отключить;
  `changePhone()` — сменить телефон; `yearsOfWork()` — стаж на дату;
  `getInitials()` — инициалы; `isActive()` — активен ли; `getEmployeeId()` —
  геттер `employeeId`.

**Picker** — кладовщик-сборщик (наследник `Employee`).
- Поля (4): `efficiency`, `assignedZone`, `tasksCompleted`, `shift`.
- Методы (4): `completeTask()` — засчитать выполненную задачу;
  `getEfficiency()` — эффективность; `assignZone()` — назначить зону;
  `resetCounter()` — обнулить счётчик задач.

**ForkliftOperator** — оператор погрузчика (наследник `Employee`).
- Поля (4): `licenseNumber`, `certifiedUntil`, `forklift`, `loadsHandled`.
- Методы (4): `operateForklift()` — приступить к работе (машина недоступна —
  `EquipmentUnavailableException`); `renewCertification()` — продлить
  удостоверение; `isCertified()` — действует ли удостоверение на дату;
  `handleLoad()` — засчитать обработанный груз.

**Supervisor** — супервайзер смены (наследник `Employee`).
- Поля (4): `team`, `shift`, `overrideCount`, `permissionLevel`.
- Методы (4): `approveOverride()` — согласовать перекрытие полномочий;
  `assignTask()` — назначить задачу работнику (нет задачи —
  `TaskNotFoundException`, работник недоступен — `WorkerNotAvailableException`);
  `reviewCount()` — проверить инвентаризация (true — без расхождений);
  `addTeamMember()` — добавить в команду.

**InventoryController** — контролёр инвентаризаций (наследник `Employee`).
- Поля (4): `lastCountDate`, `accuracy`, `countsDone`, `assignedZone`.
- Методы (4): `planCount()` — запланировать подсчёт; `recordCount()` —
  учесть проведённый подсчёт; `getAccuracy()` — точность подсчётов;
  `assignZone()` — закрепить зону.

**Shift** — смена (часы, дни, состав работников).
- Поля (6): `shiftId`, `name`, `startHour`, `endHour`, `workers`, `workDays`.
- Методы (5): `addWorker()` — добавить в смену; `removeWorker()` — убрать из
  смены; `getHours()` — продолжительность с учётом перехода через полночь;
  `overlaps()` — пересекается ли с другой сменой; `isNightShift()` — ночная ли.

### Группа 7. Партнёры и транспорт

**Supplier** — поставщик.
- Поля (8): `supplierId`, `name`, `address`, `phone`, `rating`,
  `leadTimeDays`, `contractsCount`, `orders`.
- Методы (5): `rate()` — оценить поставщика (вне 0..5 —
  `InvalidProductDataException`); `getLeadTime()` — срок поставки;
  `isReliable()` — надёжен ли (рейтинг ≥ 4.0 и срок ≤ 14 дней);
  `addOrder()` — добавить заявку; `getSummary()` — краткая сводка.

**Customer** — покупатель со скидкой и уровнем лояльности.
- Поля (7): `customerId`, `name`, `address`, `phone`, `ordersCount`,
  `discountPercent`, `level`.
- Методы (5): `addOrder()` — учесть заказ (повышение уровня при 10/25/50
  заказах); `applyDiscount()` — установить скидку (не в 0..50 —
  `InvalidProductDataException`); `isVip()` — VIP ли; `upgradeLevel()` —
  повысить уровень; `getSummary()` — краткая сводка.

**Carrier** — перевозчик.
- Поля (5): `carrierId`, `name`, `rating`, `contractEnd`, `trucks`.
- Методы (5): `assignTruck()` — закрепить грузовик; `assignShipment()` —
  назначить отгрузку (не готова — `InvalidShipmentException`);
  `calculateCost()` — стоимость доставки по расстоянию; `isAvailable()` —
  доступен ли; `renewContract()` — продлить контракт.

**Truck** — грузовик.
- Поля (7): `truckId`, `plateNumber`, `capacityKg`, `volumeM3`, `status`,
  `mileageKm`, `currentLoadKg`.
- Методы (6): `load()` — загрузить (перебор — `OverCapacityException`);
  `unload()` — разгрузить (больше загруженного — `InvalidShipmentException`);
  `isOverloaded()` — перегружен ли; `addMileage()` — добавить пробег;
  `needsService()` — требует ли ТО; `getStatus()` — геттер `status`.

**Driver** — водитель.
- Поля (5): `licenseClass`, `experienceYears`, `truck`, `routesDone`,
  `available`.
- Методы (5): `drive()` — выехать (недоступен или без грузовика —
  `WorkerNotAvailableException`); `assignTruck()` — закрепить грузовик;
  `addRoute()` — засчитать маршрут; `isAvailable()` — доступен ли;
  `getExperience()` — стаж.

**Route** — маршрут доставки.
- Поля (6): `routeId`, `name`, `stops`, `distanceKm`, `estimatedHours`,
  `driver`.
- Методы (5): `addStop()` — добавить точку; `getTotalDistance()` — суммарное
  расстояние; `estimateTime()` — оценка времени по скорости; `optimize()` —
  убрать дубли адресов; `assignDriver()` — закрепить водителя.

### Группа 8. Оборудование и качество

**Forklift** — погрузчик.
- Поля (8): `forkliftId`, `model`, `serialNumber`, `maxCapacityKg`, `status`,
  `hoursWorked`, `assignedOperator`, `maintenance`.
- Методы (6): `lift()` — поднять груз (не Idle —
  `EquipmentUnavailableException`; перебор — false); `isAvailable()` — доступен
  ли; `reportBreakdown()` — зафиксировать поломку; `addHours()` — добавить
  моточасы; `assignOperator()` — закрепить оператора; `addMaintenanceRecord()` —
  добавить запись ТО.

**MaintenanceRecord** — запись о техническом обслуживании.
- Поля (7): `recordId`, `forklift`, `maintenanceDate`, `maintenanceType`,
  `cost`, `technicianName`, `downtimeHours`.
- Методы (3): `close()` — закрыть запись (пустой техник —
  `EquipmentUnavailableException`); `getCost()` — стоимость ТО; `isEmergency()` —
  аварийное ли.

**QualityInspection** — входной контроль приёмки.
- Поля (7): `inspectionId`, `receipt`, `inspector`, `status`, `defects`,
  `samplesChecked`, `passedCount`.
- Методы (5): `start()` — начать контроль; `pass()` — признать годным;
  `fail()` — забраковать (дефектов нет — `QualityInspectionFailedException`);
  `addDefect()` — добавить дефект; `getPassRate()` — доля годных проб.

**DefectRecord** — запись о дефекте с оценкой серьёзности.
- Поля (5): `defectId`, `inspection`, `defectType`, `severity`, `resolved`.
- Методы (3): `classify()` — переклассифицировать дефект; `isCritical()` —
  критичный ли; `resolve()` — устранить дефект.

### Группа 9. Сервисы и агрегаты

**WarehouseManager** — фасад: приёмка, заказы, отгрузка, задачи, отчёты.
- Поля (6): `managerId`, `warehouse`, `employees`, `dispatcher`, `inventory`,
  `reports`.
- Методы (8): `receiveGoods()` — оформить приёмку (поставщик не задан —
  `SupplierNotFoundException`); `registerOrder()` — зарегистрировать заказ
  (покупатель не задан — `InvalidOrderException`); `shipOrder()` — отгрузить
  (не готова — `InvalidShipmentException`); `assignTask()` — передать задачу
  диспетчеру; `generateReport()` — отчёт по типу; `findEmployee()` — найти
  работника по id; `addEmployee()` — добавить работника; `configure()` —
  настроить менеджера связями со складом и сервисами.

**InventoryService** — сервис учёта запасов.
- Поля (4): `serviceId`, `items`, `ledger`, `prices`.
- Методы (6): `addItem()` — добавить позицию; `findItem()` — найти позицию по
  id; `getTotalValue()` — суммарная стоимость запасов; `reserveStock()` —
  зарезервировать товар (нет товара — `ProductNotFoundException`, мало —
  `InsufficientStockException`); `releaseStock()` — снять резерв;
  `removeItem()` — убрать позицию.

**ReportGenerator** — генератор отчётов.
- Поля (6): `reportId`, `title`, `periodStart`, `periodEnd`, `generatedBy`,
  `rows`.
- Методы (5): `generateStockReport()` — отчёт по остаткам склада;
  `generateTaskReport()` — отчёт по задачам; `exportCsv()` — экспорт в CSV;
  `summarize()` — сводка отчёта; `signOff()` — подписать отчёт.

**AuditLog** — журнал аудита действий.
- Поля (4): `logId`, `entries`, `active`, `maxEntries`.
- Методы (5): `record()` — записать событие (переполнение —
  `OverCapacityException`, журнал неактивен — `WarehouseException`);
  `search()` — поиск записей; `clear()` — очистить журнал; `countEntries()` —
  число записей; `exportEntries()` — экспорт журнала.

**AuditEntry** — запись журнала аудита.
- Поля (5): `entryId`, `timestamp`, `actor`, `action`, `details`.
- Методы (4): `describe()` — текстовое описание; `belongsTo()` — принадлежит
  ли работнику; `isSameDay()` — та же ли дата; `getActor()` — геттер `actor`.

## Собственные исключения (20)

| Исключение | Когда возникает |
|---|---|
| `WarehouseException` | базовый класс всех исключений домена; также — операции с неактивным журналом аудита, недопустимое состояние задачи |
| `InvalidAddressException` | некорректный адрес (пустые обязательные части) |
| `ProductNotFoundException` | товар не найден в прайсе или инвентарном сервисе |
| `InvalidProductDataException` | некорректные данные товара (отрицательная цена, пустой серийный номер, чужая партия, несовместимые единицы, скидка/рейтинг вне диапазона) |
| `DuplicateBarcodeException` | дублирующийся штрихкод |
| `LocationNotAvailableException` | ячейка или док недоступны (заняты) для размещения |
| `InsufficientStockException` | не хватает остатка (резерв, списание, сборка, партия) |
| `OverCapacityException` | превышение ёмкости (паллета, зона, док, грузовик, журнал) |
| `ExpiredBatchException` | просроченная партия |
| `OrderNotFoundException` | заказ не найден |
| `InvalidOrderException` | недопустимый статус или параметры заказа/закупки/возврата/волны |
| `InvalidMovementException` | некорректное движение запаса (нет ячеек, совпадение ячеек, неверное количество) |
| `TaskNotFoundException` | задача не найдена диспетчером или супервайзером |
| `WorkerNotAvailableException` | работник недоступен/не назначен (старт задачи, назначение, водитель) |
| `QualityInspectionFailedException` | входной контроль не пройден (дефекты, повреждённые строки приёмки) |
| `InvalidShipmentException` | некорректная отгрузка (не готова, перебор сборки/разгрузки, нет грузовика) |
| `EquipmentUnavailableException` | оборудование недоступно (погрузчик, удостоверение оператора, запись ТО) |
| `InventoryDiscrepancyException` | расхождение фактических и учётных количеств при инвентаризации |
| `CountAlreadyClosedException` | попытка запустить уже закрытую инвентаризацию |
| `SupplierNotFoundException` | поставщик не найден/не задан |

## Ассоциации (127)

- `Address` → —
- `Aisle` → `Rack`, `StorageZone`
- `AuditEntry` → `Employee`
- `AuditLog` → `AuditEntry`
- `Barcode` → —
- `Batch` → `Product`
- `Bin` → `Shelf`
- `Carrier` → `Shipment`, `Truck`
- `CountLine` → `Bin`, `InventoryCount`
- `Customer` → `Address`, `WarehouseOrder`
- `DefectRecord` → `QualityInspection`
- `Dock` → —
- `Driver` → `Truck`
- `Employee` → `Address`
- `Forklift` → `ForkliftOperator`, `MaintenanceRecord`
- `ForkliftOperator` → `Forklift`
- `GoodsReceipt` → `Dock`, `Employee`, `PurchaseOrder`, `ReceiptLine`, `Supplier`
- `InventoryController` → `InventoryCount`, `StorageZone`
- `InventoryCount` → `CountLine`, `InventoryController`, `StorageZone`
- `InventoryItem` → `Batch`, `Bin`, `Product`
- `InventoryService` → `InventoryItem`, `PriceList`, `Product`, `StockLedger`
- `MaintenanceRecord` → `Forklift`
- `MoveTask` → `Bin`, `InventoryItem`
- `OrderLine` → `Product`, `WarehouseOrder`
- `Pallet` → `InventoryItem`, `Product`
- `PickPath` → `Bin`
- `PickTask` → `Pallet`, `PickPath`, `ShipmentLine`
- `Picker` → `Shift`, `StorageZone`
- `PriceList` → `Product`
- `Product` → `Barcode`, `ProductCategory`, `UnitOfMeasure`
- `ProductCategory` → —
- `PurchaseLine` → `Product`, `PurchaseOrder`
- `PurchaseOrder` → `PurchaseLine`, `Supplier`, `Warehouse`
- `PutawayTask` → `Bin`, `InventoryItem`, `Pallet`
- `QualityInspection` → `DefectRecord`, `Employee`, `GoodsReceipt`
- `Rack` → `Aisle`, `Shelf`
- `ReceiptLine` → `Batch`, `GoodsReceipt`, `Product`
- `ReplenishmentTask` → `Bin`, `Product`, `StorageZone`
- `ReportGenerator` → `Employee`, `Task`, `Warehouse`
- `ReturnLine` → `Product`, `ReturnOrder`
- `ReturnOrder` → `Customer`, `ReturnLine`
- `Route` → `Address`, `Driver`
- `SerialItem` → `Batch`, `Product`
- `Shelf` → `Bin`, `Rack`
- `Shift` → `Employee`
- `Shipment` → `Address`, `Carrier`, `Customer`, `ShipmentLine`, `Truck`
- `ShipmentLine` → `Product`, `Shipment`
- `StockLedger` → `Product`, `StockMovement`
- `StockMovement` → `Bin`, `Employee`, `InventoryItem`
- `StorageZone` → `Rack`
- `Supervisor` → `Employee`, `InventoryCount`, `Shift`, `Task`
- `Supplier` → `Address`, `PurchaseOrder`
- `Task` → `Employee`
- `TaskDispatcher` → `Employee`, `Task`
- `Truck` → —
- `UnitOfMeasure` → —
- `Warehouse` → `Address`, `Dock`, `Employee`, `StorageZone`
- `WarehouseManager` → `Customer`, `Employee`, `GoodsReceipt`, `InventoryService`, `PurchaseOrder`, `ReportGenerator`, `Shipment`, `Supplier`, `Task`, `TaskDispatcher`, `Warehouse`, `WarehouseOrder`
- `WarehouseOrder` → `Customer`, `OrderLine`
- `Wave` → `Employee`, `Task`

## Соответствие требованиям

| Требование | Минимум | Факт |
|---|---|---|
| Классов | 50 | 60 (+20 исключений) |
| Полей | 150 | 361 |
| Уникальных поведений | 100 | 335 |
| Ассоциаций | 30 | 127 |
| Собственных исключений | 12 | 20 |

## Структура исходного кода (C++)

```
lab3/
├── CMakeLists.txt              # сборка библиотеки warehouse и демо cli
├── main.cpp                    # небольшой демонстрационный сценарий
├── README.MD
├── SPEC.md                     # дизайн-спецификация домена (группы 1..9)
├── tools/
│   └── stats.py                # парсер заголовков: таблица классов и итоги
├── include/warehouse/
│   ├── common/types.h          # Id, Date и перечисления (ZoneType, TaskType, …)
│   ├── exceptions.h            # 20 собственных исключений
│   ├── wms.h                   # агрегирующий заголовок (включает все классы)
│   └── <класс>.h               # по одному заголовку на каждый из 60 классов
└── src/
    └── <класс>.cpp             # реализация методов (содержательные тела)
```

Каждый заголовок использует include guard (`WAREHOUSE_<КЛАСС>_H`),
пространство имён `warehouse` и содержит объявление методов (`public`)
и полей (`private`). Наследование реализовано через `public`-наследование
(см. схему выше), ассоциации — через указатели и `std::vector<>`,
необходимые типы подключаются через forward-объявления. Тела методов
содержательные: проверки состояния, арифметика, переходы статусов и выброс
собственных исключений по смыслу ошибки.

### Сборка и запуск

```bash
cd lab3
cmake -S . -B build
cmake --build build -j
./build/cli
```

Требования: CMake ≥ 3.10 и компилятор с поддержкой C++17.

### Подсчёт статистики

```bash
python3 tools/stats.py
```

Скрипт парсит заголовки классов в `include/warehouse/`, выводит сводную
таблицу `Класс | Поля | Методы | Ассоциации` и итоговые числа (классы, поля,
методы, ассоциации, исключения), приведённые в разделах выше.
