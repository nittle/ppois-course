#ifndef DEANOFFICE_STATEMENT_H
#define DEANOFFICE_STATEMENT_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class Grade;
class StudentGroup;
class Subject;
class Teacher;

class Statement {
public:
    Statement();

    void fill();
    void sign(Teacher* teacher);
    void close();
    void addGrade(Grade* grade);
    double calculateAverage();
    void exportToFile(const std::string& path);

private:
    Id statementId;
    Subject* subject;
    Teacher* teacher;
    StudentGroup* group;
    std::vector<Grade*> grades;
    bool signedFlag;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_STATEMENT_H
