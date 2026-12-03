#pragma once

#include <optional>
#include <vector>

#include "domain/Appointment.h"
#include "domain/AppointmentInfo.h"
#include "domain/TimeSlot.h"

class AppointmentRepository;
class DoctorRepository;
class PatientRepository;

class AppointmentService {
public:
    static constexpr int SlotMinutes = 30;

    AppointmentService(PatientRepository& patients,
                       DoctorRepository& doctors,
                       AppointmentRepository& appointments);

    std::vector<TimeSlot> availableSlots(long long doctorId, TimeSlot::TimePoint date);
    Appointment bookAppointment(long long patientId,
                                long long doctorId,
                                const TimeSlot& slot);
    Appointment cancelAppointment(long long appointmentId, long long patientId);
    std::vector<AppointmentInfo> listPatientAppointments(long long patientId);
    std::optional<Appointment> findAppointment(long long id);

private:
    void ensureSlotBookable(const Doctor& doctor, const TimeSlot& slot) const;

    PatientRepository& patients_;
    DoctorRepository& doctors_;
    AppointmentRepository& appointments_;
};
