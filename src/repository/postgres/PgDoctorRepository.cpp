#include "repository/postgres/PgDoctorRepository.h"

#include <pqxx/pqxx>

#include "repository/postgres/PgMapping.h"

namespace {

Doctor readDoctor(const pqxx::row& row) {
    return Doctor(
        row["id"].as<long long>(),
        row["full_name"].as<std::string>(),
        row["specialization"].as<std::string>(),
        row["room"].as<std::string>(),
        pg::parseTime(row["work_start"].as<std::string>()),
        pg::parseTime(row["work_end"].as<std::string>()));
}

}

PgDoctorRepository::PgDoctorRepository(PgDatabase& database) : database_(database) {}

std::vector<Doctor> PgDoctorRepository::listAll() {
    return withDatabaseErrors([&]() {
        pqxx::work tx(database_.connection());
        const pqxx::result result = tx.exec_params(
            "SELECT id, full_name, specialization, room, work_start, work_end "
            "FROM doctors ORDER BY full_name");
        std::vector<Doctor> doctors;
        doctors.reserve(result.size());
        for (const auto& row : result) {
            doctors.push_back(readDoctor(row));
        }
        tx.commit();
        return doctors;
    });
}

std::optional<Doctor> PgDoctorRepository::findById(long long id) {
    return withDatabaseErrors([&]() -> std::optional<Doctor> {
        pqxx::work tx(database_.connection());
        const pqxx::result result = tx.exec_params(
            "SELECT id, full_name, specialization, room, work_start, work_end "
            "FROM doctors WHERE id = $1",
            pqxx::params{id});
        if (result.empty()) {
            tx.commit();
            return std::nullopt;
        }
        Doctor doctor = readDoctor(result[0]);
        tx.commit();
        return doctor;
    });
}

std::vector<Doctor> PgDoctorRepository::listBySpecialization(const std::string& specialization) {
    return withDatabaseErrors([&]() {
        pqxx::work tx(database_.connection());
        const pqxx::result result = tx.exec_params(
            "SELECT id, full_name, specialization, room, work_start, work_end "
            "FROM doctors WHERE specialization = $1 ORDER BY full_name",
            pqxx::params{specialization});
        std::vector<Doctor> doctors;
        doctors.reserve(result.size());
        for (const auto& row : result) {
            doctors.push_back(readDoctor(row));
        }
        tx.commit();
        return doctors;
    });
}

std::vector<std::string> PgDoctorRepository::listSpecializations() {
    return withDatabaseErrors([&]() {
        pqxx::work tx(database_.connection());
        const pqxx::result result = tx.exec_params(
            "SELECT DISTINCT specialization FROM doctors ORDER BY specialization");
        std::vector<std::string> specializations;
        specializations.reserve(result.size());
        for (const auto& row : result) {
            specializations.push_back(row[0].as<std::string>());
        }
        tx.commit();
        return specializations;
    });
}
