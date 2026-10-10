#ifndef DEANOFFICE_PH_D_STUDENT_H
#define DEANOFFICE_PH_D_STUDENT_H

#include "deanoffice/common/types.h"
#include "deanoffice/student.h"

namespace deanoffice {

class Teacher;

class PhDStudent : public Student {
public:
    PhDStudent();

    void publishArticle(const std::string& title);
    bool passCandidateExam(const std::string& subject);
    bool defendDissertation();
    void submitAbstract(const std::string& text);
    std::string getDegree();

private:
    std::string dissertationTopic;
    Teacher* supervisor;
    int publicationsCount;
    Date defenseDate;
    std::string scientificDegree;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_PH_D_STUDENT_H
