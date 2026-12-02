#pragma once

#include <chrono>
#include <string>

#include "domain/TimeSlot.h"

namespace pg {

std::string timestamp(TimeSlot::TimePoint value);
std::string date(TimeSlot::TimePoint value);
TimeSlot::TimePoint parseTimestamp(const std::string& value);
std::chrono::minutes parseTime(const std::string& value);

}
