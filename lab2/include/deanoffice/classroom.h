#ifndef DEANOFFICE_CLASSROOM_H
#define DEANOFFICE_CLASSROOM_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class Building;
class Schedule;

class Classroom {
public:
    Classroom();

    void reserve(const Date& date, const std::string& timeSlot);
    bool isFree(const Date& date, const std::string& timeSlot);
    Schedule* getSchedule();
    bool checkCapacity(int students);

private:
    Id roomId;
    std::string number;
    Building* building;
    int capacity;
    std::string equipment;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_CLASSROOM_H
