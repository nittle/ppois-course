#ifndef DEANOFFICE_PERSON_H
#define DEANOFFICE_PERSON_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class Address;
class ContactInfo;

class Person {
public:
    Person();

    std::string getFullName();
    int calculateAge();
    bool isAdult();
    bool validateIdentity();
    void changeName(const std::string& first, const std::string& last);
    void updateContactInfo(ContactInfo* info);

private:
    std::string firstName;
    std::string lastName;
    std::string middleName;
    Date birthDate;
    Gender gender;
    std::string passportNumber;
    Address* address;
    ContactInfo* contactInfo;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_PERSON_H
