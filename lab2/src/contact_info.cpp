#include "deanoffice/contact_info.h"

namespace deanoffice {

ContactInfo::ContactInfo()
    : phone(),
      email(),
      telegram(),
      emergencyPhone()
{}

void ContactInfo::updatePhone(const std::string& phone) {
    (void)phone;
}

bool ContactInfo::isValidEmail() {
    return {};
}

void ContactInfo::sendMessage(const std::string& text) {
    (void)text;
}

void ContactInfo::notifyEmergencyContact(const std::string& message) {
    (void)message;
}

}  // namespace deanoffice
