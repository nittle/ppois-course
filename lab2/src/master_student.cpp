#include "deanoffice/master_student.h"
#include "deanoffice/teacher.h"

namespace deanoffice {

MasterStudent::MasterStudent()
    : masterProgram(),
      supervisor(),
      researchTopic(),
      defenseDate()
{}

void MasterStudent::submitResearch(const std::string& topic) {
    (void)topic;
}

bool MasterStudent::defendMaster() {
    return {};
}

void MasterStudent::applyForPhD() {
}

void MasterStudent::chooseSupervisor(Teacher* teacher) {
    (void)teacher;
}

}  // namespace deanoffice
