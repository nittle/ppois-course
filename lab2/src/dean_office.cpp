#include "deanoffice/dean_office.h"
#include "deanoffice/academic_year.h"
#include "deanoffice/certificate.h"
#include "deanoffice/dean.h"
#include "deanoffice/document.h"
#include "deanoffice/employee.h"
#include "deanoffice/faculty.h"
#include "deanoffice/order.h"
#include "deanoffice/order_type.h"
#include "deanoffice/report.h"
#include "deanoffice/student.h"
#include "deanoffice/student_group.h"

namespace deanoffice {

DeanOffice::DeanOffice()
    : officeId(),
      faculty(),
      dean(),
      employees(),
      documents(),
      studentsCount(),
      academicYear()
{}

void DeanOffice::admitStudent(Student* student) {
    (void)student;
}

void DeanOffice::expelStudent(Student* student) {
    (void)student;
}

Student* DeanOffice::findStudent(const std::string& studentId) {
    (void)studentId;
    return {};
}

Order* DeanOffice::registerOrder(OrderType* type, const std::string& content) {
    (void)type;
    (void)content;
    return {};
}

Certificate* DeanOffice::issueCertificate(Student* student, const std::string& purpose) {
    (void)student;
    (void)purpose;
    return {};
}

void DeanOffice::assignGroup(Student* student, StudentGroup* group) {
    (void)student;
    (void)group;
}

Report* DeanOffice::generateReport(const std::string& period) {
    (void)period;
    return {};
}

void DeanOffice::transferStudent(Student* student, StudentGroup* target) {
    (void)student;
    (void)target;
}

}  // namespace deanoffice
