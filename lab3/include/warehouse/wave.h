#ifndef WAREHOUSE_WAVE_H
#define WAREHOUSE_WAVE_H

#include <string>
#include <vector>

#include "warehouse/common/types.h"

namespace warehouse {

class Task;
class Employee;

class Wave {
public:
    Wave();

    void open();
    void close();
    void addTask(Task* task);
    int countTasks() const;
    bool isClosed() const;

private:
    Id waveId;
    std::string number;
    std::vector<Task*> tasks;
    WaveStatus status;
    int cutoffHour;
    std::vector<Employee*> pickers;
};

}  // namespace warehouse

#endif  // WAREHOUSE_WAVE_H
