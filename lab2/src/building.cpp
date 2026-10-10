#include "deanoffice/building.h"
#include "deanoffice/address.h"
#include "deanoffice/classroom.h"

namespace deanoffice {

Building::Building()
    : buildingId(),
      address(),
      floors(),
      rooms()
{}

void Building::addRoom(Classroom* room) {
    (void)room;
}

Classroom* Building::findRoom(const std::string& number) {
    (void)number;
    return {};
}

int Building::countRooms() {
    return {};
}

}  // namespace deanoffice
