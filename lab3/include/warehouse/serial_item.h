#ifndef WAREHOUSE_SERIAL_ITEM_H
#define WAREHOUSE_SERIAL_ITEM_H

#include <string>

#include "warehouse/common/types.h"

namespace warehouse {

class Product;
class Batch;

class SerialItem {
public:
    SerialItem();

    void registerItem();
    void deactivate();
    bool isAvailable() const;
    void setStatus(SerialStatus newStatus);
    std::string getSerial() const;

private:
    Id serialId;
    Product* product;
    Batch* batch;
    std::string serialNumber;
    SerialStatus status;
    Date registeredAt;
};

}  // namespace warehouse

#endif  // WAREHOUSE_SERIAL_ITEM_H
