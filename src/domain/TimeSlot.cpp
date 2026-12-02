#include "domain/TimeSlot.h"

#include <ctime>
#include <iomanip>
#include <sstream>

#include "common/AppException.h"

namespace {

std::tm toLocalTm(std::time_t value) {
    std::tm result{};
    localtime_r(&value, &result);
    return result;
}

}

TimeSlot::TimeSlot(TimePoint start, TimePoint end) : start_(start), end_(end) {
    if (start_ >= end_) {
        throw ValidationError("Начало приёма должно быть раньше окончания");
    }
}

TimeSlot::TimePoint TimeSlot::start() const {
    return start_;
}

TimeSlot::TimePoint TimeSlot::end() const {
    return end_;
}

bool TimeSlot::overlaps(const TimeSlot& other) const {
    return start_ < other.end_ && other.start_ < end_;
}

bool TimeSlot::operator<(const TimeSlot& other) const {
    return start_ < other.start_;
}

TimeSlot::TimePoint TimeSlot::makeTime(int year, int month, int day, int hour, int minute) {
    std::tm value{};
    value.tm_year = year - 1900;
    value.tm_mon = month - 1;
    value.tm_mday = day;
    value.tm_hour = hour;
    value.tm_min = minute;
    value.tm_isdst = -1;

    const std::time_t timestamp = std::mktime(&value);
    if (timestamp == static_cast<std::time_t>(-1)) {
        throw ValidationError("Некорректная дата или время");
    }
    return std::chrono::system_clock::from_time_t(timestamp);
}

TimeSlot::TimePoint TimeSlot::dateAtMidnight(int year, int month, int day) {
    return makeTime(year, month, day, 0, 0);
}

TimeSlot TimeSlot::at(int year, int month, int day, int startMinutes, int durationMinutes) {
    if (startMinutes < 0 || startMinutes >= 24 * 60 || durationMinutes <= 0) {
        throw ValidationError("Некорректный временной слот");
    }

    const int hour = startMinutes / 60;
    const int minute = startMinutes % 60;
    const TimePoint start = makeTime(year, month, day, hour, minute);
    const TimePoint end = start + std::chrono::minutes(durationMinutes);
    return TimeSlot(start, end);
}

int TimeSlot::minutesFromMidnight(TimePoint time) {
    const std::tm value = toLocalTm(std::chrono::system_clock::to_time_t(time));
    return value.tm_hour * 60 + value.tm_min;
}

std::string TimeSlot::format(TimePoint time) {
    const std::tm value = toLocalTm(std::chrono::system_clock::to_time_t(time));
    std::ostringstream stream;
    stream << std::put_time(&value, "%Y-%m-%d %H:%M");
    return stream.str();
}

std::string TimeSlot::formatDate(TimePoint time) {
    const std::tm value = toLocalTm(std::chrono::system_clock::to_time_t(time));
    std::ostringstream stream;
    stream << std::put_time(&value, "%Y-%m-%d");
    return stream.str();
}
