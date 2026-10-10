#ifndef DEANOFFICE_EXCEPTIONS_H
#define DEANOFFICE_EXCEPTIONS_H

#include <stdexcept>
#include <string>

namespace deanoffice {

class DeanOfficeException : public std::runtime_error {
public:
    explicit DeanOfficeException(const std::string& message = "Dean office domain error")
        : std::runtime_error(message) {}
};

class StudentNotFoundException : public DeanOfficeException {
public:
    explicit StudentNotFoundException(const std::string& message = "Student not found")
        : DeanOfficeException(message) {}
};

class InvalidStudentDataException : public DeanOfficeException {
public:
    explicit InvalidStudentDataException(const std::string& message = "Invalid student data")
        : DeanOfficeException(message) {}
};

class DuplicateStudentException : public DeanOfficeException {
public:
    explicit DuplicateStudentException(const std::string& message = "Duplicate student")
        : DeanOfficeException(message) {}
};

class GroupOverflowException : public DeanOfficeException {
public:
    explicit GroupOverflowException(const std::string& message = "Group capacity exceeded")
        : DeanOfficeException(message) {}
};

class InvalidGradeException : public DeanOfficeException {
public:
    explicit InvalidGradeException(const std::string& message = "Invalid grade value")
        : DeanOfficeException(message) {}
};

class GradeAlreadyExistsException : public DeanOfficeException {
public:
    explicit GradeAlreadyExistsException(const std::string& message = "Grade already exists")
        : DeanOfficeException(message) {}
};

class CurriculumMismatchException : public DeanOfficeException {
public:
    explicit CurriculumMismatchException(const std::string& message = "Curriculum mismatch")
        : DeanOfficeException(message) {}
};

class ScholarshipNotAvailableException : public DeanOfficeException {
public:
    explicit ScholarshipNotAvailableException(const std::string& message = "Scholarship not available")
        : DeanOfficeException(message) {}
};

class InvalidApplicationException : public DeanOfficeException {
public:
    explicit InvalidApplicationException(const std::string& message = "Invalid application")
        : DeanOfficeException(message) {}
};

class OrderNotFoundException : public DeanOfficeException {
public:
    explicit OrderNotFoundException(const std::string& message = "Order not found")
        : DeanOfficeException(message) {}
};

class AcademicDebtException : public DeanOfficeException {
public:
    explicit AcademicDebtException(const std::string& message = "Academic debt present")
        : DeanOfficeException(message) {}
};

class InvalidPaymentException : public DeanOfficeException {
public:
    explicit InvalidPaymentException(const std::string& message = "Invalid payment")
        : DeanOfficeException(message) {}
};

class PrerequisiteNotMetException : public DeanOfficeException {
public:
    explicit PrerequisiteNotMetException(const std::string& message = "Prerequisite not met")
        : DeanOfficeException(message) {}
};

class ScheduleConflictException : public DeanOfficeException {
public:
    explicit ScheduleConflictException(const std::string& message = "Schedule conflict")
        : DeanOfficeException(message) {}
};

}  // namespace deanoffice

#endif  // DEANOFFICE_EXCEPTIONS_H
