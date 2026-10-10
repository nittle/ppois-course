#ifndef DEANOFFICE_CONTACT_INFO_H
#define DEANOFFICE_CONTACT_INFO_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class ContactInfo {
public:
    ContactInfo();

    void updatePhone(const std::string& phone);
    bool isValidEmail();
    void sendMessage(const std::string& text);
    void notifyEmergencyContact(const std::string& message);

private:
    std::string phone;
    std::string email;
    std::string telegram;
    std::string emergencyPhone;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_CONTACT_INFO_H
