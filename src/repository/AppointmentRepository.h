#pragma once

#include <optional>
#include <vector>

#include "domain/Appointment.h"
#include "domain/AppointmentInfo.h"
#include "domain/AppointmentStatus.h"
#include "domain/TimeSlot.h"

class AppointmentRepository {
public:
    virtual ~AppointmentRepository() = default;

    virtual Appointment create(long long patientId, long long doctorId, const TimeSlot& slot) = 0;
    virtual std::optional<Appointment> findById(long long id) = 0;
    virtual void updateStatus(long long id, AppointmentStatus status) = 0;
    virtual std::vector<AppointmentInfo> listByPatient(long long patientId) = 0;
    virtual std::vector<TimeSlot> listBookedSlots(long long doctorId,
                                                  TimeSlot::TimePoint date) = 0;
    virtual std::optional<Appointment> findBooked(long long doctorId, const TimeSlot& slot) = 0;
};
