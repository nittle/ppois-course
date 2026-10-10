#ifndef DEANOFFICE_DOCENT_H
#define DEANOFFICE_DOCENT_H

#include "deanoffice/common/types.h"
#include "deanoffice/teacher.h"

namespace deanoffice {

class Exam;
class Lesson;

class Docent : public Teacher {
public:
    Docent();

    void deliverSeminar(Lesson* lesson);
    void developMethodology(const std::string& name);
    void reviewThesis(const std::string& title);
    void conductExam(Exam* exam);

private:
    double teachingLoad;
    int methodicalWorks;
    int coursesCount;
    std::string category;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_DOCENT_H
