#ifndef WAREHOUSE_RACK_H
#define WAREHOUSE_RACK_H

#include <string>
#include <vector>

#include "warehouse/common/types.h"

namespace warehouse {

class Aisle;
class Shelf;

class Rack {
public:
    Rack();

    void addShelf(Shelf* shelf);
    void removeShelf(Shelf* shelf);
    Shelf* getShelf(int level) const;
    double getFreeLoad() const;
    bool isFull() const;
    std::string getCode() const;
    double getMaxLoad() const;

private:
    Id rackId;
    std::string code;
    Aisle* aisle;
    std::vector<Shelf*> shelves;
    double maxLoadKg;
};

}  // namespace warehouse

#endif  // WAREHOUSE_RACK_H
