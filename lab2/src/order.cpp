#include "deanoffice/order.h"
#include "deanoffice/employee.h"
#include "deanoffice/order_type.h"
#include "deanoffice/student.h"

namespace deanoffice {

Order::Order()
    : orderId(),
      orderType(),
      number(),
      date(),
      students(),
      content()
{}

void Order::execute() {
}

void Order::cancel() {
}

void Order::publish() {
}

void Order::addStudent(Student* student) {
    (void)student;
}

void Order::sign(Employee* author) {
    (void)author;
}

std::string Order::getType() {
    return {};
}

}  // namespace deanoffice
