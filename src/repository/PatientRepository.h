#pragma once

#include <optional>
#include <string>
#include <vector>

#include "domain/Patient.h"

class PatientRepository {
public:
    virtual ~PatientRepository() = default;

    virtual Patient create(const std::string& fullName,
                           const std::string& phone,
                           const std::string& email) = 0;
    virtual std::optional<Patient> findById(long long id) = 0;
    virtual std::optional<Patient> findByPhone(const std::string& phone) = 0;
    virtual std::vector<Patient> listAll() = 0;
    virtual void update(const Patient& patient) = 0;
    virtual void remove(long long id) = 0;
};
