#include "repository/postgres/PgAppointmentRepository.h"

#include <utility>

#include <pqxx/pqxx>

#include "common/AppException.h"
#include "repository/postgres/PgMapping.h"

namespace {

Appointment readAppointment(const pqxx::row& row) {
    const TimeSlot slot(
        pg::parseTimestamp(row["slot_start"].as<std::string>()),
        pg::parseTimestamp(row["slot_end"].as<std::string>()));
    return Appointment(
        row["id"].as<long long>(),
        row["patient_id"].as<long long>(),
        row["doctor_id"].as<long long>(),
        slot,
        appointmentStatusFromString(row["status"].as<std::string>()));
}

}

PgAppointmentRepository::PgAppointmentRepository(PgDatabase& database) : database_(database) {}

Appointment PgAppointmentRepository::create(long long patientId,
                                            long long doctorId,
                                            const TimeSlot& slot) {
    return withDatabaseErrors(
        [&]() {
            pqxx::work tx(database_.connection());
            const pqxx::result result = tx.exec_params(
                "INSERT INTO appointments "
                "(patient_id, doctor_id, slot_start, slot_end, status) "
                "VALUES ($1, $2, $3, $4, 'booked') RETURNING id",
                pqxx::params{patientId,
                             doctorId,
                             pg::timestamp(slot.start()),
                             pg::timestamp(slot.end())});
            const long long id = result[0]["id"].as<long long>();
            tx.commit();
            return Appointment(id, patientId, doctorId, slot, AppointmentStatus::Booked);
        },
        "Это время уже занято");
}

std::optional<Appointment> PgAppointmentRepository::findById(long long id) {
    return withDatabaseErrors([&]() -> std::optional<Appointment> {
        pqxx::work tx(database_.connection());
        const pqxx::result result = tx.exec_params(
            "SELECT id, patient_id, doctor_id, slot_start, slot_end, status "
            "FROM appointments WHERE id = $1",
            pqxx::params{id});
        if (result.empty()) {
            tx.commit();
            return std::nullopt;
        }
        Appointment appointment = readAppointment(result[0]);
        tx.commit();
        return appointment;
    });
}

void PgAppointmentRepository::updateStatus(long long id, AppointmentStatus status) {
    withDatabaseErrors([&]() {
        pqxx::work tx(database_.connection());
        const pqxx::result result = tx.exec_params(
            "UPDATE appointments SET status = $2 WHERE id = $1",
            pqxx::params{id, toString(status)});
        if (result.affected_rows() == 0) {
            throw RepositoryError("Запись на приём не найдена");
        }
        tx.commit();
    });
}

std::vector<AppointmentInfo> PgAppointmentRepository::listByPatient(long long patientId) {
    return withDatabaseErrors([&]() {
        pqxx::work tx(database_.connection());
        const pqxx::result result = tx.exec_params(
            "SELECT a.id AS appointment_id, a.patient_id, a.doctor_id, "
            "a.slot_start, a.slot_end, a.status, "
            "d.full_name AS doctor_full_name, "
            "d.specialization AS doctor_specialization, "
            "d.room AS doctor_room, "
            "d.work_start AS doctor_work_start, "
            "d.work_end AS doctor_work_end "
            "FROM appointments a "
            "JOIN doctors d ON d.id = a.doctor_id "
            "WHERE a.patient_id = $1 "
            "ORDER BY a.slot_start DESC",
            pqxx::params{patientId});

        std::vector<AppointmentInfo> appointments;
        appointments.reserve(result.size());
        for (const auto& row : result) {
            const TimeSlot slot(
                pg::parseTimestamp(row["slot_start"].as<std::string>()),
                pg::parseTimestamp(row["slot_end"].as<std::string>()));
            Appointment appointment(
                row["appointment_id"].as<long long>(),
                row["patient_id"].as<long long>(),
                row["doctor_id"].as<long long>(),
                slot,
                appointmentStatusFromString(row["status"].as<std::string>()));
            Doctor doctor(
                row["doctor_id"].as<long long>(),
                row["doctor_full_name"].as<std::string>(),
                row["doctor_specialization"].as<std::string>(),
                row["doctor_room"].as<std::string>(),
                pg::parseTime(row["doctor_work_start"].as<std::string>()),
                pg::parseTime(row["doctor_work_end"].as<std::string>()));
            appointments.push_back(AppointmentInfo{std::move(appointment), std::move(doctor)});
        }
        tx.commit();
        return appointments;
    });
}

std::vector<TimeSlot> PgAppointmentRepository::listBookedSlots(long long doctorId,
                                                              TimeSlot::TimePoint date) {
    return withDatabaseErrors([&]() {
        pqxx::work tx(database_.connection());
        const pqxx::result result = tx.exec_params(
            "SELECT slot_start, slot_end FROM appointments "
            "WHERE doctor_id = $1 AND status = 'booked' "
            "AND slot_start >= $2::date "
            "AND slot_start < $2::date + interval '1 day' "
            "ORDER BY slot_start",
            pqxx::params{doctorId, pg::date(date)});
        std::vector<TimeSlot> slots;
        slots.reserve(result.size());
        for (const auto& row : result) {
            slots.emplace_back(
                pg::parseTimestamp(row["slot_start"].as<std::string>()),
                pg::parseTimestamp(row["slot_end"].as<std::string>()));
        }
        tx.commit();
        return slots;
    });
}

std::optional<Appointment> PgAppointmentRepository::findBooked(long long doctorId,
                                                              const TimeSlot& slot) {
    return withDatabaseErrors([&]() -> std::optional<Appointment> {
        pqxx::work tx(database_.connection());
        const pqxx::result result = tx.exec_params(
            "SELECT id, patient_id, doctor_id, slot_start, slot_end, status "
            "FROM appointments "
            "WHERE doctor_id = $1 AND slot_start = $2 AND status = 'booked' "
            "LIMIT 1",
            pqxx::params{doctorId, pg::timestamp(slot.start())});
        if (result.empty()) {
            tx.commit();
            return std::nullopt;
        }
        Appointment appointment = readAppointment(result[0]);
        tx.commit();
        return appointment;
    });
}
