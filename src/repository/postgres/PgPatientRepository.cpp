#include "repository/postgres/PgPatientRepository.h"

#include <pqxx/pqxx>

#include "common/AppException.h"

namespace {

Patient readPatient(const pqxx::row& row) {
    return Patient(
        row["id"].as<long long>(),
        row["full_name"].as<std::string>(),
        row["phone"].as<std::string>(),
        row["email"].is_null() ? "" : row["email"].as<std::string>());
}

}

PgPatientRepository::PgPatientRepository(PgDatabase& database) : database_(database) {}

Patient PgPatientRepository::create(const std::string& fullName,
                                    const std::string& phone,
                                    const std::string& email) {
    return withDatabaseErrors(
        [&]() {
            pqxx::work tx(database_.connection());
            const pqxx::result result = tx.exec_params(
                "INSERT INTO patients (full_name, phone, email) "
                "VALUES ($1, $2, $3) RETURNING id",
                pqxx::params{fullName, phone, email});
            const long long id = result[0]["id"].as<long long>();
            tx.commit();
            return Patient(id, fullName, phone, email);
        },
        "Телефон уже зарегистрирован");
}

std::optional<Patient> PgPatientRepository::findById(long long id) {
    return withDatabaseErrors([&]() -> std::optional<Patient> {
        pqxx::work tx(database_.connection());
        const pqxx::result result = tx.exec_params(
            "SELECT id, full_name, phone, email FROM patients WHERE id = $1",
            pqxx::params{id});
        if (result.empty()) {
            tx.commit();
            return std::nullopt;
        }
        Patient patient = readPatient(result[0]);
        tx.commit();
        return patient;
    });
}

std::optional<Patient> PgPatientRepository::findByPhone(const std::string& phone) {
    return withDatabaseErrors([&]() -> std::optional<Patient> {
        pqxx::work tx(database_.connection());
        const pqxx::result result = tx.exec_params(
            "SELECT id, full_name, phone, email FROM patients WHERE phone = $1",
            pqxx::params{phone});
        if (result.empty()) {
            tx.commit();
            return std::nullopt;
        }
        Patient patient = readPatient(result[0]);
        tx.commit();
        return patient;
    });
}

std::vector<Patient> PgPatientRepository::listAll() {
    return withDatabaseErrors([&]() {
        pqxx::work tx(database_.connection());
        const pqxx::result result = tx.exec_params(
            "SELECT id, full_name, phone, email FROM patients ORDER BY full_name");
        std::vector<Patient> patients;
        patients.reserve(result.size());
        for (const auto& row : result) {
            patients.push_back(readPatient(row));
        }
        tx.commit();
        return patients;
    });
}

void PgPatientRepository::update(const Patient& patient) {
    withDatabaseErrors(
        [&]() {
            pqxx::work tx(database_.connection());
            const pqxx::result result = tx.exec_params(
                "UPDATE patients SET full_name = $2, phone = $3, email = $4 WHERE id = $1",
                pqxx::params{patient.id(), patient.fullName(), patient.phone(), patient.email()});
            if (result.affected_rows() == 0) {
                throw RepositoryError("Пациент не найден");
            }
            tx.commit();
        },
        "Телефон уже зарегистрирован");
}

void PgPatientRepository::remove(long long id) {
    withDatabaseErrors([&]() {
        pqxx::work tx(database_.connection());
        const pqxx::result result = tx.exec_params(
            "DELETE FROM patients WHERE id = $1",
            pqxx::params{id});
        if (result.affected_rows() == 0) {
            throw RepositoryError("Пациент не найден");
        }
        tx.commit();
    });
}
