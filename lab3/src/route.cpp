#include "warehouse/route.h"

#include "warehouse/address.h"

namespace warehouse {

Route::Route()
    : routeId(),
      name(),
      stops(),
      distanceKm(),
      estimatedHours(),
      driver()
{}

void Route::addStop(Address* stop) {
    if (stop == nullptr) {
        return;  // null-адрес в маршрут не добавляется
    }
    stops.push_back(stop);
}

double Route::getTotalDistance() const {
    if (stops.size() < 2) {
        return 0.0;
    }
    // Базовая дистанция плюс 12 км на каждую лишнюю точку маршрута
    return distanceKm + 12.0 * static_cast<double>(stops.size() - 2);
}

double Route::estimateTime(double speedKmh) const {
    if (speedKmh <= 0.0) {
        return 0.0;  // при нулевой или отрицательной скорости время не считается
    }
    return getTotalDistance() / speedKmh;
}

void Route::optimize() {
    // Дедупликация: из маршрута убираются null-остановки и повторы
    // с одинаковым форматированным адресом (Address::format()).
    std::vector<Address*> uniqueStops;
    for (Address* stop : stops) {
        if (stop == nullptr) {
            continue;
        }
        bool duplicate = false;
        for (Address* existing : uniqueStops) {
            if (existing->format() == stop->format()) {
                duplicate = true;
                break;
            }
        }
        if (!duplicate) {
            uniqueStops.push_back(stop);
        }
    }
    stops.swap(uniqueStops);
}

void Route::assignDriver(Driver* newDriver) {
    driver = newDriver;
}

}  // namespace warehouse
