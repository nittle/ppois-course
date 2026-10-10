#ifndef DEANOFFICE_ADDRESS_H
#define DEANOFFICE_ADDRESS_H

#include "deanoffice/common/types.h"

namespace deanoffice {

class Address {
public:
    Address();

    std::string getFormattedAddress();
    bool matchesCity(const std::string& city);
    void relocate(const std::string& newCity);
    bool validate();

private:
    std::string country;
    std::string region;
    std::string city;
    std::string street;
    std::string house;
    std::string apartment;
};

}  // namespace deanoffice

#endif  // DEANOFFICE_ADDRESS_H
