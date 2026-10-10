#include "deanoffice/person.h"
#include "deanoffice/address.h"
#include "deanoffice/contact_info.h"

namespace deanoffice {

Person::Person()
    : firstName(),
      lastName(),
      middleName(),
      birthDate(),
      gender(),
      passportNumber(),
      address(),
      contactInfo()
{}

std::string Person::getFullName() {
    return {};
}

int Person::calculateAge() {
    return {};
}

bool Person::isAdult() {
    return {};
}

bool Person::validateIdentity() {
    return {};
}

void Person::changeName(const std::string& first, const std::string& last) {
    (void)first;
    (void)last;
}

void Person::updateContactInfo(ContactInfo* info) {
    (void)info;
}

}  // namespace deanoffice
