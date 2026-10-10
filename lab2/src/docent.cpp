#include "deanoffice/docent.h"
#include "deanoffice/exam.h"
#include "deanoffice/lesson.h"

namespace deanoffice {

Docent::Docent()
    : teachingLoad(),
      methodicalWorks(),
      coursesCount(),
      category()
{}

void Docent::deliverSeminar(Lesson* lesson) {
    (void)lesson;
}

void Docent::developMethodology(const std::string& name) {
    (void)name;
}

void Docent::reviewThesis(const std::string& title) {
    (void)title;
}

void Docent::conductExam(Exam* exam) {
    (void)exam;
}

}  // namespace deanoffice
