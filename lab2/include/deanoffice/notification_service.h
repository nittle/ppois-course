#ifndef DEANOFFICE_NOTIFICATION_SERVICE_H
#define DEANOFFICE_NOTIFICATION_SERVICE_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class StudentGroup;

class NotificationService {
public:
    NotificationService();

    void sendEmail(const std::string& address, const std::string& message);
    void sendSMS(const std::string& phone, const std::string& message);
    void notifyGroup(StudentGroup* group, const std::string& message);
    void clearQueue();

private:
    Id serviceId;
    std::vector<std::string> queue;
    int sentCount;
    std::string channel;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_NOTIFICATION_SERVICE_H
