#pragma once

#include <optional>
#include <string>
#include <vector>

#include "domain/Doctor.h"

class DoctorRepository {
public:
    virtual ~DoctorRepository() = default;

    virtual std::vector<Doctor> listAll() = 0;
    virtual std::optional<Doctor> findById(long long id) = 0;
    virtual std::vector<Doctor> listBySpecialization(const std::string& specialization) = 0;
    virtual std::vector<std::string> listSpecializations() = 0;
};
