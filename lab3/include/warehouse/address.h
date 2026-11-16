#ifndef WAREHOUSE_ADDRESS_H
#define WAREHOUSE_ADDRESS_H

#include <string>

namespace warehouse {

class Address {
public:
    Address();

    std::string format() const;
    bool sameCity(const Address& other) const;
    void relocate(const std::string& newCity, const std::string& newStreet);
    void validate() const;

private:
    std::string country;
    std::string region;
    std::string city;
    std::string street;
    std::string house;
    std::string postalCode;
};

}  // namespace warehouse

#endif  // WAREHOUSE_ADDRESS_H
