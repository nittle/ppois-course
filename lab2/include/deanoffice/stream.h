#ifndef DEANOFFICE_STREAM_H
#define DEANOFFICE_STREAM_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class Lesson;
class Semester;
class StudentGroup;

class Stream {
public:
    Stream();

    void addGroup(StudentGroup* group);
    int countStudents();
    void scheduleLesson(Lesson* lesson);
    void mergeGroups(StudentGroup* a, StudentGroup* b);

private:
    Id streamId;
    std::string name;
    std::vector<StudentGroup*> groups;
    Semester* semester;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_STREAM_H
