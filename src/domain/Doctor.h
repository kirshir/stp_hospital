#pragma once

#include <chrono>
#include <string>

class Doctor {
public:
    Doctor(long long id,
           std::string fullName,
           std::string specialization,
           std::string room,
           std::chrono::minutes workStart,
           std::chrono::minutes workEnd);

    long long id() const;
    const std::string& fullName() const;
    const std::string& specialization() const;
    const std::string& room() const;
    std::chrono::minutes workStart() const;
    std::chrono::minutes workEnd() const;

    bool worksAt(std::chrono::minutes time) const;

private:
    long long id_;
    std::string fullName_;
    std::string specialization_;
    std::string room_;
    std::chrono::minutes workStart_;
    std::chrono::minutes workEnd_;
};
