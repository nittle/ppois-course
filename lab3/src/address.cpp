#include "warehouse/address.h"

#include "warehouse/exceptions.h"

namespace warehouse {

Address::Address()
    : country(),
      region(),
      city(),
      street(),
      house(),
      postalCode()
{}

std::string Address::format() const {
    std::string result;
    if (!country.empty()) result += country + ", ";
    if (!region.empty()) result += region + ", ";
    result += city + ", " + street + ", " + house;
    if (!postalCode.empty()) result += ", " + postalCode;
    return result;
}

bool Address::sameCity(const Address& other) const {
    return !city.empty() && city == other.city;
}

void Address::relocate(const std::string& newCity, const std::string& newStreet) {
    if (newCity.empty() || newStreet.empty()) {
        throw InvalidAddressException("Cannot relocate to an empty city or street");
    }
    city = newCity;
    street = newStreet;
}

void Address::validate() const {
    if (country.empty() || city.empty() || street.empty() || house.empty()) {
        throw InvalidAddressException("Address is incomplete: " + format());
    }
    if (postalCode.size() > 0 && postalCode.size() != 6) {
        throw InvalidAddressException("Postal code must contain 6 digits");
    }
}

}  // namespace warehouse
