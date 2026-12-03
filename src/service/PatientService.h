#pragma once

#include <optional>
#include <string>
#include <vector>

#include "domain/Patient.h"

class PatientRepository;

class PatientService {
public:
    explicit PatientService(PatientRepository& patients);

    Patient registerPatient(const std::string& fullName,
                            const std::string& phone,
                            const std::string& email);
    Patient updatePatient(long long id,
                          const std::string& fullName,
                          const std::string& phone,
                          const std::string& email);
    void deletePatient(long long id);

    std::optional<Patient> findById(long long id);
    std::optional<Patient> findByPhone(const std::string& phone);
    std::vector<Patient> listPatients();

private:
    PatientRepository& patients_;
};
