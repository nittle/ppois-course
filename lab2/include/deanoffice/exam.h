#ifndef DEANOFFICE_EXAM_H
#define DEANOFFICE_EXAM_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class Classroom;
class Statement;
class Student;
class Subject;
class Teacher;

class Exam {
public:
    Exam();

    void conduct();
    void gradeStudent(Student* student, int value);
    void registerAbsence(Student* student);
    void publishResults();
    Statement* createStatement(Teacher* teacher);

private:
    Id examId;
    Subject* subject;
    Date date;
    Classroom* classroom;
    Teacher* examiner;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_EXAM_H
