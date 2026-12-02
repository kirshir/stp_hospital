#pragma once

#include "repository/PatientRepository.h"
#include "repository/postgres/PgDatabase.h"

class PgPatientRepository : public PatientRepository {
public:
    explicit PgPatientRepository(PgDatabase& database);

    Patient create(const std::string& fullName,
                   const std::string& phone,
                   const std::string& email) override;
    std::optional<Patient> findById(long long id) override;
    std::optional<Patient> findByPhone(const std::string& phone) override;
    std::vector<Patient> listAll() override;
    void update(const Patient& patient) override;
    void remove(long long id) override;

private:
    PgDatabase& database_;
};
