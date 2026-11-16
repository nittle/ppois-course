#include "warehouse/shift.h"

#include <algorithm>

#include "warehouse/employee.h"
#include "warehouse/exceptions.h"

namespace warehouse {

Shift::Shift()
    : shiftId(),
      name(),
      startHour(),
      endHour(),
      workers(),
      workDays()
{}

void Shift::addWorker(Employee* worker) {
    if (worker == nullptr) {
        throw WarehouseException("Cannot add a null worker to shift " + std::to_string(shiftId));
    }
    workers.push_back(worker);
}

void Shift::removeWorker(Employee* worker) {
    if (worker == nullptr) {
        return;
    }
    workers.erase(std::remove(workers.begin(), workers.end(), worker), workers.end());
}

double Shift::getHours() const {
    if (endHour > startHour) {
        return static_cast<double>(endHour - startHour);
    }
    // end <= start: the shift crosses midnight (end == start spans a full day)
    return static_cast<double>(24 - startHour + endHour);
}

bool Shift::overlaps(const Shift& other) const {
    auto covers = [](int start, int end, int hour) {
        if (end > start) {
            return hour >= start && hour < end;
        }
        return hour >= start || hour < end;
    };
    for (int hour = 0; hour < 24; ++hour) {
        if (covers(startHour, endHour, hour) && covers(other.startHour, other.endHour, hour)) {
            return true;
        }
    }
    return false;
}

bool Shift::isNightShift() const {
    return startHour >= 22 || endHour <= 6;
}

}  // namespace warehouse
