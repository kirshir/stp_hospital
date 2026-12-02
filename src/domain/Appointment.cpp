#include "domain/Appointment.h"

#include <utility>

#include "common/AppException.h"

Appointment::Appointment(long long id,
                         long long patientId,
                         long long doctorId,
                         TimeSlot slot,
                         AppointmentStatus status)
    : id_(id),
      patientId_(patientId),
      doctorId_(doctorId),
      slot_(std::move(slot)),
      status_(status) {
    if (id_ < 0) {
        throw ValidationError("Некорректный идентификатор приёма");
    }
    if (patientId_ <= 0 || doctorId_ <= 0) {
        throw ValidationError("Некорректная ссылка на пациента или врача");
    }
}

long long Appointment::id() const {
    return id_;
}

long long Appointment::patientId() const {
    return patientId_;
}

long long Appointment::doctorId() const {
    return doctorId_;
}

const TimeSlot& Appointment::slot() const {
    return slot_;
}

AppointmentStatus Appointment::status() const {
    return status_;
}

bool Appointment::isActive() const {
    return status_ == AppointmentStatus::Booked;
}

void Appointment::cancel() {
    if (status_ != AppointmentStatus::Booked) {
        throw ValidationError("Отменить можно только активную запись");
    }
    status_ = AppointmentStatus::Cancelled;
}

void Appointment::complete() {
    if (status_ != AppointmentStatus::Booked) {
        throw ValidationError("Завершить можно только активную запись");
    }
    status_ = AppointmentStatus::Completed;
}
