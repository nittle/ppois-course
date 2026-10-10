#ifndef DEANOFFICE_COMMON_TYPES_H
#define DEANOFFICE_COMMON_TYPES_H

#include <string>
#include <vector>

namespace deanoffice {

using Id = std::string;
using Date = std::string;

enum class Gender { Male, Female, Other };
enum class StudentStatus { Enrolled, OnLeave, Expelled, Graduated };
enum class ControlForm { Exam, Credit, DifferentiatedCredit, CourseWork };
enum class DocumentStatus { Draft, Signed, Archived, Cancelled };
enum class PaymentMethod { Cash, Card, BankTransfer };
enum class AttendanceStatus { Present, Absent, Late, Excused };
enum class DegreeLevel { Bachelor, Master, PhD };

}  // namespace deanoffice

#endif  // DEANOFFICE_COMMON_TYPES_H
