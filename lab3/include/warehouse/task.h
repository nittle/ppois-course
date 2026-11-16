#ifndef WAREHOUSE_TASK_H
#define WAREHOUSE_TASK_H

#include <string>

#include "warehouse/common/types.h"

namespace warehouse {

class Employee;

class Task {
public:
    virtual ~Task();
    Task();

    virtual void execute() = 0;
    void start();
    void complete();
    void cancel();
    void assign(Employee* worker);
    bool isOverdue(const Date& today) const;
    void reschedule(const Date& newDeadline);
    std::string getStatusText() const;
    void setPriority(TaskPriority newPriority);

protected:
    void setStatus(TaskStatus newStatus);
    TaskStatus getStatus() const;

private:
    Id taskId;
    TaskType taskType;
    TaskStatus status;
    TaskPriority priority;
    Employee* assignee;
    Date createdDate;
    Date deadline;
    std::string description;
};

}  // namespace warehouse

#endif  // WAREHOUSE_TASK_H
