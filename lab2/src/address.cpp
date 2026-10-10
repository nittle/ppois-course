#include "deanoffice/address.h"

namespace deanoffice {

Address::Address()
    : country(),
      region(),
      city(),
      street(),
      house(),
      apartment()
{}

std::string Address::getFormattedAddress() {
    return {};
}

bool Address::matchesCity(const std::string& city) {
    (void)city;
    return {};
}

void Address::relocate(const std::string& newCity) {
    (void)newCity;
}

bool Address::validate() {
    return {};
}

}  // namespace deanoffice
