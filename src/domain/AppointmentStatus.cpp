#include "domain/AppointmentStatus.h"

#include "common/AppException.h"

std::string toString(AppointmentStatus status) {
    switch (status) {
        case AppointmentStatus::Booked:
            return "booked";
        case AppointmentStatus::Cancelled:
            return "cancelled";
        case AppointmentStatus::Completed:
            return "completed";
    }
    throw ValidationError("Неизвестный статус приёма");
}

AppointmentStatus appointmentStatusFromString(const std::string& value) {
    if (value == "booked") {
        return AppointmentStatus::Booked;
    }
    if (value == "cancelled") {
        return AppointmentStatus::Cancelled;
    }
    if (value == "completed") {
        return AppointmentStatus::Completed;
    }
    throw ValidationError("Неизвестный статус приёма: " + value);
}
