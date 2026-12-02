#pragma once

#include "repository/DoctorRepository.h"
#include "repository/postgres/PgDatabase.h"

class PgDoctorRepository : public DoctorRepository {
public:
    explicit PgDoctorRepository(PgDatabase& database);

    std::vector<Doctor> listAll() override;
    std::optional<Doctor> findById(long long id) override;
    std::vector<Doctor> listBySpecialization(const std::string& specialization) override;
    std::vector<std::string> listSpecializations() override;

private:
    PgDatabase& database_;
};
