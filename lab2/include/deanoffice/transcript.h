#ifndef DEANOFFICE_TRANSCRIPT_H
#define DEANOFFICE_TRANSCRIPT_H

#include "deanoffice/common/types.h"
#include "deanoffice/document.h"

namespace deanoffice {

class Employee;
class Grade;
class Student;

class Transcript : public Document {
public:
    Transcript();

    void generate();
    void addGrade(Grade* grade);
    double calculateAverage();
    void sign(Employee* author);
    void exportToFile(const std::string& path);

private:
    Id transcriptId;
    Student* student;
    std::vector<Grade*> grades;
    double averageMark;
    Date issueDate;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_TRANSCRIPT_H
