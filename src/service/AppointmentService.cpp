#include "service/AppointmentService.h"

#include <algorithm>
#include <chrono>
#include <ctime>

#include "common/AppException.h"
#include "domain/Doctor.h"
#include "repository/AppointmentRepository.h"
#include "repository/DoctorRepository.h"
#include "repository/PatientRepository.h"

namespace {

struct DateParts {
    int year;
    int month;
    int day;

    bool operator==(const DateParts& other) const {
        return year == other.year && month == other.month && day == other.day;
    }
};

DateParts localDate(TimeSlot::TimePoint time) {
    const std::time_t value = std::chrono::system_clock::to_time_t(time);
    std::tm local{};
    localtime_r(&value, &local);
    return {local.tm_year + 1900, local.tm_mon + 1, local.tm_mday};
}

int durationMinutes(const TimeSlot& slot) {
    return static_cast<int>(
        std::chrono::duration_cast<std::chrono::minutes>(slot.end() - slot.start()).count());
}

}

AppointmentService::AppointmentService(PatientRepository& patients,
                                       DoctorRepository& doctors,
                                       AppointmentRepository& appointments)
    : patients_(patients), doctors_(doctors), appointments_(appointments) {}

std::vector<TimeSlot> AppointmentService::availableSlots(long long doctorId,
                                                         TimeSlot::TimePoint date) {
    const std::optional<Doctor> doctor = doctors_.findById(doctorId);
    if (!doctor) {
        throw ValidationError("Врач не найден");
    }

    const DateParts day = localDate(date);
    const TimeSlot::TimePoint dayStart = TimeSlot::dateAtMidnight(day.year, day.month, day.day);
    const DateParts today = localDate(std::chrono::system_clock::now());
    const TimeSlot::TimePoint todayStart =
        TimeSlot::dateAtMidnight(today.year, today.month, today.day);

    if (dayStart < todayStart) {
        throw ValidationError("Нельзя выбрать прошедшую дату");
    }

    const std::vector<TimeSlot> booked = appointments_.listBookedSlots(doctorId, date);
    const auto now = std::chrono::system_clock::now();
    const int workStart = static_cast<int>(doctor->workStart().count());
    const int workEnd = static_cast<int>(doctor->workEnd().count());

    std::vector<TimeSlot> slots;
    for (int start = workStart; start + SlotMinutes <= workEnd; start += SlotMinutes) {
        const TimeSlot slot = TimeSlot::at(day.year, day.month, day.day, start, SlotMinutes);
        if (slot.start() <= now) {
            continue;
        }

        const bool busy = std::any_of(
            booked.begin(),
            booked.end(),
            [&slot](const TimeSlot& bookedSlot) { return slot.overlaps(bookedSlot); });
        if (!busy) {
            slots.push_back(slot);
        }
    }

    return slots;
}

Appointment AppointmentService::bookAppointment(long long patientId,
                                                long long doctorId,
                                                const TimeSlot& slot) {
    if (!patients_.findById(patientId)) {
        throw ValidationError("Пациент не найден");
    }

    const std::optional<Doctor> doctor = doctors_.findById(doctorId);
    if (!doctor) {
        throw ValidationError("Врач не найден");
    }

    ensureSlotBookable(*doctor, slot);

    const std::vector<TimeSlot> booked = appointments_.listBookedSlots(doctorId, slot.start());
    const bool busy = std::any_of(
        booked.begin(),
        booked.end(),
        [&slot](const TimeSlot& bookedSlot) { return slot.overlaps(bookedSlot); });
    if (busy) {
        throw ValidationError("Это время уже занято");
    }

    return appointments_.create(patientId, doctorId, slot);
}

Appointment AppointmentService::cancelAppointment(long long appointmentId, long long patientId) {
    std::optional<Appointment> appointment = appointments_.findById(appointmentId);
    if (!appointment) {
        throw ValidationError("Запись на приём не найдена");
    }
    if (appointment->patientId() != patientId) {
        throw ValidationError("Запись принадлежит другому пациенту");
    }

    appointment->cancel();
    appointments_.updateStatus(appointmentId, AppointmentStatus::Cancelled);
    return *appointment;
}

std::vector<AppointmentInfo> AppointmentService::listPatientAppointments(long long patientId) {
    if (!patients_.findById(patientId)) {
        throw ValidationError("Пациент не найден");
    }
    return appointments_.listByPatient(patientId);
}

std::optional<Appointment> AppointmentService::findAppointment(long long id) {
    return appointments_.findById(id);
}

void AppointmentService::ensureSlotBookable(const Doctor& doctor, const TimeSlot& slot) const {
    const auto now = std::chrono::system_clock::now();
    if (slot.start() <= now) {
        throw ValidationError("Нельзя записаться на прошедшее время");
    }

    const DateParts startDate = localDate(slot.start());
    const DateParts endDate = localDate(slot.end());
    if (!(startDate == endDate)) {
        throw ValidationError("Приём не может переходить через полночь");
    }
    if (durationMinutes(slot) != SlotMinutes) {
        throw ValidationError("Длительность приёма должна быть 30 минут");
    }

    const int startMinutes = TimeSlot::minutesFromMidnight(slot.start());
    const int endMinutes = TimeSlot::minutesFromMidnight(slot.end());
    if (!doctor.worksAt(std::chrono::minutes(startMinutes))) {
        throw ValidationError("Врач не работает в это время");
    }
    if (endMinutes > static_cast<int>(doctor.workEnd().count())) {
        throw ValidationError("Приём выходит за рабочие часы врача");
    }

    const int offset = startMinutes - static_cast<int>(doctor.workStart().count());
    if (offset % SlotMinutes != 0) {
        throw ValidationError("Время приёма не совпадает с расписанием врача");
    }
}
