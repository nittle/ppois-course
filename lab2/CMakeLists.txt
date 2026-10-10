cmake_minimum_required(VERSION 3.10)
project(Lab2)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(DeanOffice STATIC
    src/academic_debt.cpp
    src/academic_year.cpp
    src/address.cpp
    src/admission_committee.cpp
    src/application.cpp
    src/archive.cpp
    src/assistant.cpp
    src/attendance.cpp
    src/attendance_record.cpp
    src/bachelor_student.cpp
    src/building.cpp
    src/certificate.cpp
    src/classroom.cpp
    src/contact_info.cpp
    src/credit.cpp
    src/curator.cpp
    src/curriculum.cpp
    src/curriculum_item.cpp
    src/dean.cpp
    src/dean_office.cpp
    src/department.cpp
    src/deputy_dean.cpp
    src/diploma.cpp
    src/docent.cpp
    src/document.cpp
    src/document_registry.cpp
    src/employee.cpp
    src/exam.cpp
    src/faculty.cpp
    src/g_p_a_calculator.cpp
    src/grade.cpp
    src/lesson.cpp
    src/master_student.cpp
    src/methodist.cpp
    src/notification_service.cpp
    src/order.cpp
    src/order_type.cpp
    src/payment.cpp
    src/person.cpp
    src/personal_file.cpp
    src/ph_d_student.cpp
    src/professor.cpp
    src/rating.cpp
    src/report.cpp
    src/schedule.cpp
    src/scholarship.cpp
    src/scholarship_calculator.cpp
    src/scholarship_type.cpp
    src/secretary.cpp
    src/semester.cpp
    src/session.cpp
    src/session_scheduler.cpp
    src/specialty.cpp
    src/statement.cpp
    src/stream.cpp
    src/student.cpp
    src/student_group.cpp
    src/study_contract.cpp
    src/study_direction.cpp
    src/subject.cpp
    src/teacher.cpp
    src/transcript.cpp
)

target_include_directories(DeanOffice PUBLIC include)

add_executable(cli main.cpp)
target_link_libraries(cli PRIVATE DeanOffice)
