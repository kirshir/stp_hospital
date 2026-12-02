#pragma once

#include "repository/AppointmentRepository.h"
#include "repository/postgres/PgDatabase.h"

class PgAppointmentRepository : public AppointmentRepository {
public:
    explicit PgAppointmentRepository(PgDatabase& database);

    Appointment create(long long patientId, long long doctorId, const TimeSlot& slot) override;
    std::optional<Appointment> findById(long long id) override;
    void updateStatus(long long id, AppointmentStatus status) override;
    std::vector<AppointmentInfo> listByPatient(long long patientId) override;
    std::vector<TimeSlot> listBookedSlots(long long doctorId, TimeSlot::TimePoint date) override;
    std::optional<Appointment> findBooked(long long doctorId, const TimeSlot& slot) override;

private:
    PgDatabase& database_;
};
