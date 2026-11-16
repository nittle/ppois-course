#include "warehouse/wms.h"

#include <iostream>

int main() {
    using namespace warehouse;

    Address address;
    address.relocate("Минск", "Улица Складская");
    std::cout << "Адрес склада: " << address.format() << '\n';

    try {
        address.validate();  // дом не заполнен -> исключение
    } catch (const WarehouseException& ex) {
        std::cout << "Ожидаемая ошибка домена: " << ex.what() << '\n';
    }

    Bin bin;
    bin.release();
    std::cout << "Ячейка свободна: " << std::boolalpha << bin.isAvailable() << '\n';

    try {
        InventoryItem item;
        item.reserve(5.0);  // количество по умолчанию 0 -> исключение
    } catch (const WarehouseException& ex) {
        std::cout << "Ожидаемая ошибка домена: " << ex.what() << '\n';
    }

    try {
        PickTask task;
        task.pick(1.0);  // строка отгрузки не назначена -> исключение
    } catch (const WarehouseException& ex) {
        std::cout << "Ожидаемая ошибка домена: " << ex.what() << '\n';
    }

    Warehouse warehouse;
    StorageZone zone;
    warehouse.addZone(&zone);
    std::cout << "Загрузка склада: " << warehouse.getUtilization() << '\n';

    std::cout << "WarehouseMS skeleton built successfully.\n";
    return 0;
}
