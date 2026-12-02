#pragma once

#include <string>

enum class AppointmentStatus {
    Booked,
    Cancelled,
    Completed
};

std::string toString(AppointmentStatus status);
AppointmentStatus appointmentStatusFromString(const std::string& value);
