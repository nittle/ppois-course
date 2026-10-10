#include "deanoffice/student_group.h"
#include "deanoffice/curator.h"
#include "deanoffice/specialty.h"
#include "deanoffice/student.h"

namespace deanoffice {

StudentGroup::StudentGroup()
    : groupId(),
      name(),
      courseNumber(),
      curator(),
      students(),
      specialty()
{}

void StudentGroup::addStudent(Student* student) {
    (void)student;
}

void StudentGroup::removeStudent(Student* student) {
    (void)student;
}

Student* StudentGroup::getHeadman() {
    return {};
}

int StudentGroup::countStudents() {
    return {};
}

void StudentGroup::promoteToNextCourse() {
}

void StudentGroup::expelMember(Student* student) {
    (void)student;
}

void StudentGroup::transferMember(Student* student, StudentGroup* target) {
    (void)student;
    (void)target;
}

}  // namespace deanoffice
