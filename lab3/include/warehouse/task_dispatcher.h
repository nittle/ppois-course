#ifndef WAREHOUSE_TASK_DISPATCHER_H
#define WAREHOUSE_TASK_DISPATCHER_H

#include <string>
#include <vector>

#include "warehouse/common/types.h"

namespace warehouse {

class Task;
class Employee;

class TaskDispatcher {
public:
    TaskDispatcher();

    void dispatch();
    void cancelTask(Task* task);
    void prioritize(Task* task, TaskPriority priority);
    std::vector<Task*> getPending() const;
    void assignWorker(Employee* worker);
    std::string getStats() const;
    void enqueue(Task* task);

private:
    Id dispatcherId;
    std::vector<Task*> queue;
    std::vector<Task*> activeTasks;
    std::vector<Employee*> workers;
};

}  // namespace warehouse

#endif  // WAREHOUSE_TASK_DISPATCHER_H
