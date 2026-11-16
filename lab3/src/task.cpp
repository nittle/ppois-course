#include "warehouse/task.h"

#include "warehouse/employee.h"
#include "warehouse/exceptions.h"

namespace warehouse {

Task::Task()
    : taskId(),
      taskType(),
      status(),
      priority(),
      assignee(),
      createdDate(),
      deadline(),
      description()
{}

Task::~Task() {}

void Task::start() {
    if (assignee == nullptr) {
        throw WorkerNotAvailableException("Cannot start task " + std::to_string(taskId) + ": no worker assigned");
    }
    if (status == TaskStatus::Done || status == TaskStatus::Cancelled) {
        throw WarehouseException("Cannot start task " + std::to_string(taskId) + " in terminal state: " + getStatusText());
    }
    status = TaskStatus::InProgress;
}

void Task::complete() {
    if (status == TaskStatus::Cancelled) {
        throw WarehouseException("Cannot complete cancelled task " + std::to_string(taskId));
    }
    if (status == TaskStatus::Done) {
        return;
    }
    status = TaskStatus::Done;
}

void Task::cancel() {
    if (status == TaskStatus::Done) {
        throw WarehouseException("Cannot cancel completed task " + std::to_string(taskId));
    }
    status = TaskStatus::Cancelled;
}

void Task::assign(Employee* worker) {
    if (worker == nullptr || !worker->isActive()) {
        throw WorkerNotAvailableException("Cannot assign task " + std::to_string(taskId) + ": worker is missing or inactive");
    }
    assignee = worker;
    if (status == TaskStatus::Pending) {
        status = TaskStatus::Assigned;
    }
}

bool Task::isOverdue(const Date& today) const {
    if (status == TaskStatus::Done || status == TaskStatus::Cancelled) {
        return false;
    }
    return deadline < today;
}

void Task::reschedule(const Date& newDeadline) {
    deadline = newDeadline;
}

void Task::setPriority(TaskPriority newPriority) {
    priority = newPriority;
}

std::string Task::getStatusText() const {
    switch (status) {
        case TaskStatus::Pending: return "Pending";
        case TaskStatus::Assigned: return "Assigned";
        case TaskStatus::InProgress: return "InProgress";
        case TaskStatus::Done: return "Done";
        case TaskStatus::Cancelled: return "Cancelled";
        case TaskStatus::Failed: return "Failed";
    }
    return "Unknown";
}

void Task::setStatus(TaskStatus newStatus) {
    status = newStatus;
}

TaskStatus Task::getStatus() const {
    return status;
}

}  // namespace warehouse
