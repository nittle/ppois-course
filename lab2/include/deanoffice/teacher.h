#ifndef DEANOFFICE_TEACHER_H
#define DEANOFFICE_TEACHER_H

#include "deanoffice/common/types.h"
#include "deanoffice/employee.h"

namespace deanoffice {

class Lesson;
class Statement;
class Student;
class StudentGroup;
class Subject;

class Teacher : public Employee {
public:
    Teacher();

    void conductLesson(Lesson* lesson);
    void gradeStudent(Student* student, Subject* subject, int value);
    Statement* createStatement(Subject* subject, StudentGroup* group);
    void holdConsultation(Student* student, const std::string& topic);
    int checkAttendance(Lesson* lesson);
    void assignCourseWork(StudentGroup* group, const std::string& topic);

private:
    Id teacherId;
    std::string academicDegree;
    std::string academicTitle;
    double rate;
    int weeklyHours;
    std::vector<Subject*> subjects;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_TEACHER_H
