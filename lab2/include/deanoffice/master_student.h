#ifndef DEANOFFICE_MASTER_STUDENT_H
#define DEANOFFICE_MASTER_STUDENT_H

#include "deanoffice/common/types.h"
#include "deanoffice/student.h"

namespace deanoffice {

class Teacher;

class MasterStudent : public Student {
public:
    MasterStudent();

    void submitResearch(const std::string& topic);
    bool defendMaster();
    void applyForPhD();
    void chooseSupervisor(Teacher* teacher);

private:
    std::string masterProgram;
    Teacher* supervisor;
    std::string researchTopic;
    Date defenseDate;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_MASTER_STUDENT_H
