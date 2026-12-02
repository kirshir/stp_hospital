#pragma once

#include <string>

class Patient {
public:
    Patient(long long id, std::string fullName, std::string phone, std::string email);

    long long id() const;
    const std::string& fullName() const;
    const std::string& phone() const;
    const std::string& email() const;

    void updateProfile(std::string fullName, std::string phone, std::string email);

private:
    long long id_;
    std::string fullName_;
    std::string phone_;
    std::string email_;
};
