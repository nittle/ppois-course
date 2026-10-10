#include "deanoffice/notification_service.h"
#include "deanoffice/student_group.h"

namespace deanoffice {

NotificationService::NotificationService()
    : serviceId(),
      queue(),
      sentCount(),
      channel()
{}

void NotificationService::sendEmail(const std::string& address, const std::string& message) {
    (void)address;
    (void)message;
}

void NotificationService::sendSMS(const std::string& phone, const std::string& message) {
    (void)phone;
    (void)message;
}

void NotificationService::notifyGroup(StudentGroup* group, const std::string& message) {
    (void)group;
    (void)message;
}

void NotificationService::clearQueue() {
}

}  // namespace deanoffice
