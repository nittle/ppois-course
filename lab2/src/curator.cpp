#include "deanoffice/curator.h"
#include "deanoffice/student.h"
#include "deanoffice/student_group.h"

namespace deanoffice {

Curator::Curator()
    : group(),
      studentsCount(),
      meetingsHeld(),
      contactHours()
{}

void Curator::holdMeeting(const std::string& topic) {
    (void)topic;
}

void Curator::monitorProgress(Student* student) {
    (void)student;
}

void Curator::helpStudent(Student* student, const std::string& issue) {
    (void)student;
    (void)issue;
}

void Curator::contactParents(Student* student, const std::string& message) {
    (void)student;
    (void)message;
}

void Curator::organizeEvent(const std::string& name) {
    (void)name;
}

}  // namespace deanoffice
