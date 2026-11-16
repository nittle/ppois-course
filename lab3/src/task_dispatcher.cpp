#include "warehouse/task_dispatcher.h"

#include <algorithm>

#include "warehouse/employee.h"
#include "warehouse/exceptions.h"
#include "warehouse/task.h"

namespace warehouse {

TaskDispatcher::TaskDispatcher()
    : dispatcherId(),
      queue(),
      activeTasks(),
      workers()
{}

void TaskDispatcher::dispatch() {
    if (queue.empty() && workers.empty()) {
        throw WorkerNotAvailableException("Cannot dispatch: task queue and worker pool are both empty");
    }
    if (queue.empty()) {
        return;
    }
    Employee* worker = nullptr;
    for (Employee* candidate : workers) {
        if (candidate != nullptr && candidate->isActive()) {
            worker = candidate;
            break;
        }
    }
    if (worker == nullptr) {
        throw WorkerNotAvailableException("No active worker available to dispatch " +
                                          std::to_string(queue.size()) + " queued task(s)");
    }
    while (!queue.empty()) {
        Task* task = queue.front();
        if (task == nullptr) {
            queue.erase(queue.begin());
            continue;
        }
        task->assign(worker);
        task->start();
        activeTasks.push_back(task);
        queue.erase(queue.begin());
    }
}

void TaskDispatcher::cancelTask(Task* task) {
    if (task == nullptr) {
        throw TaskNotFoundException("Cannot cancel a null task");
    }
    bool queued = std::find(queue.begin(), queue.end(), task) != queue.end();
    bool active = std::find(activeTasks.begin(), activeTasks.end(), task) != activeTasks.end();
    if (!queued && !active) {
        throw TaskNotFoundException("Task is not managed by this dispatcher");
    }
    task->cancel();
    queue.erase(std::remove(queue.begin(), queue.end(), task), queue.end());
    activeTasks.erase(std::remove(activeTasks.begin(), activeTasks.end(), task), activeTasks.end());
}

void TaskDispatcher::prioritize(Task* task, TaskPriority priority) {
    if (task == nullptr) {
        throw TaskNotFoundException("Cannot prioritize a null task");
    }
    auto inQueue = std::find(queue.begin(), queue.end(), task);
    if (inQueue != queue.end()) {
        task->setPriority(priority);
        queue.erase(inQueue);
        queue.insert(queue.begin(), task);
        return;
    }
    if (std::find(activeTasks.begin(), activeTasks.end(), task) != activeTasks.end()) {
        task->setPriority(priority);
        return;  // already dispatched: reordering no longer applies
    }
    throw TaskNotFoundException("Task is not managed by this dispatcher");
}

std::vector<Task*> TaskDispatcher::getPending() const {
    return queue;
}

void TaskDispatcher::assignWorker(Employee* worker) {
    if (worker == nullptr || !worker->isActive()) {
        throw WorkerNotAvailableException("Cannot add worker to dispatcher: worker is missing or inactive");
    }
    if (std::find(workers.begin(), workers.end(), worker) != workers.end()) {
        return;
    }
    workers.push_back(worker);
}

std::string TaskDispatcher::getStats() const {
    std::string stats = "Dispatcher " + std::to_string(dispatcherId);
    stats += ": queued=" + std::to_string(queue.size());
    stats += ", active=" + std::to_string(activeTasks.size());
    stats += ", workers=" + std::to_string(workers.size());
    return stats;
}

void TaskDispatcher::enqueue(Task* task) {
    if (task == nullptr) {
        throw WarehouseException("Cannot enqueue a null task");
    }
    queue.push_back(task);
}

}  // namespace warehouse
