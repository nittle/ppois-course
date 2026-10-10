#ifndef DEANOFFICE_ASSISTANT_H
#define DEANOFFICE_ASSISTANT_H

#include "deanoffice/common/types.h"
#include "deanoffice/teacher.h"

namespace deanoffice {

class Lesson;
class StudentGroup;

class Assistant : public Teacher {
public:
    Assistant();

    void conductPractice(Lesson* lesson);
    int checkLabs(StudentGroup* group);
    void assistProfessor(Teacher* professor, Lesson* lesson);

private:
    int practiceHours;
    std::string labSkills;
    Teacher* mentor;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_ASSISTANT_H
