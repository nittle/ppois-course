#include "warehouse/wave.h"

#include "warehouse/exceptions.h"
#include "warehouse/task.h"

namespace warehouse {

Wave::Wave()
    : waveId(),
      number(),
      tasks(),
      status(),
      cutoffHour(),
      pickers()
{}

void Wave::open() {
    if (status == WaveStatus::Closed) {
        throw InvalidOrderException("Cannot open wave " + std::to_string(waveId) + ": it is already closed");
    }
    status = WaveStatus::Open;
}

void Wave::close() {
    status = WaveStatus::Closed;
}

void Wave::addTask(Task* task) {
    if (task == nullptr) {
        throw WarehouseException("Cannot add a null task to wave " + std::to_string(waveId));
    }
    tasks.push_back(task);
}

int Wave::countTasks() const {
    return static_cast<int>(tasks.size());
}

bool Wave::isClosed() const {
    return status == WaveStatus::Closed;
}

}  // namespace warehouse
