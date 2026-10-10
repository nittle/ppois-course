#ifndef DEANOFFICE_BUILDING_H
#define DEANOFFICE_BUILDING_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class Address;
class Classroom;

class Building {
public:
    Building();

    void addRoom(Classroom* room);
    Classroom* findRoom(const std::string& number);
    int countRooms();

private:
    Id buildingId;
    Address* address;
    int floors;
    std::vector<Classroom*> rooms;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_BUILDING_H
