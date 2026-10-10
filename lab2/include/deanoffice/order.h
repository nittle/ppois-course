#ifndef DEANOFFICE_ORDER_H
#define DEANOFFICE_ORDER_H

#include "deanoffice/common/types.h"
#include "deanoffice/document.h"

namespace deanoffice {

class Employee;
class OrderType;
class Student;

class Order : public Document {
public:
    Order();

    void execute();
    void cancel();
    void publish();
    void addStudent(Student* student);
    void sign(Employee* author);
    std::string getType();

private:
    Id orderId;
    OrderType* orderType;
    std::string number;
    Date date;
    std::vector<Student*> students;
    std::string content;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_ORDER_H
