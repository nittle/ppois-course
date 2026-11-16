#ifndef WAREHOUSE_SHIPMENT_LINE_H
#define WAREHOUSE_SHIPMENT_LINE_H

#include "warehouse/common/types.h"

namespace warehouse {

class Shipment;
class Product;

class ShipmentLine {
public:
    ShipmentLine();

    void pick(double amount);
    void pack();
    void cancel();
    double getRemaining() const;
    bool isPicked() const;
    Product* getProduct() const;
    double getQuantity() const;

private:
    Id lineId;
    Shipment* shipment;
    Product* product;
    double quantity;
    double pickedQuantity;
    bool packed;
};

}  // namespace warehouse

#endif  // WAREHOUSE_SHIPMENT_LINE_H
