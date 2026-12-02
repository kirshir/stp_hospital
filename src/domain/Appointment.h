#pragma once

#include "domain/AppointmentStatus.h"
#include "domain/TimeSlot.h"

class Appointment {
public:
    Appointment(long long id,
                long long patientId,
                long long doctorId,
                TimeSlot slot,
                AppointmentStatus status);

    long long id() const;
    long long patientId() const;
    long long doctorId() const;
    const TimeSlot& slot() const;
    AppointmentStatus status() const;

    bool isActive() const;
    void cancel();
    void complete();

private:
    long long id_;
    long long patientId_;
    long long doctorId_;
    TimeSlot slot_;
    AppointmentStatus status_;
};
