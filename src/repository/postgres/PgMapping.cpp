#include "repository/postgres/PgMapping.h"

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

TimeSlot::TimePoint fromTm(std::tm value, const std::string& source) {
    value.tm_isdst = -1;
    const std::time_t timestamp = std::mktime(&value);
    if (timestamp == static_cast<std::time_t>(-1)) {
        throw RepositoryError("Не удалось разобрать дату из базы данных: " + source);
    }
    return std::chrono::system_clock::from_time_t(timestamp);
}

}

namespace pg {

std::string timestamp(TimeSlot::TimePoint value) {
    const std::tm local = toLocalTm(std::chrono::system_clock::to_time_t(value));
    std::ostringstream stream;
    stream << std::put_time(&local, "%Y-%m-%d %H:%M:%S");
    return stream.str();
}

std::string date(TimeSlot::TimePoint value) {
    const std::tm local = toLocalTm(std::chrono::system_clock::to_time_t(value));
    std::ostringstream stream;
    stream << std::put_time(&local, "%Y-%m-%d");
    return stream.str();
}

TimeSlot::TimePoint parseTimestamp(const std::string& value) {
    std::tm parsed{};
    std::istringstream stream(value);
    stream >> std::get_time(&parsed, "%Y-%m-%d %H:%M:%S");
    if (stream.fail()) {
        stream.clear();
        stream.str(value);
        stream >> std::get_time(&parsed, "%Y-%m-%d %H:%M");
    }
    if (stream.fail()) {
        throw RepositoryError("Не удалось разобрать дату из базы данных: " + value);
    }
    return fromTm(parsed, value);
}

std::chrono::minutes parseTime(const std::string& value) {
    std::tm parsed{};
    std::istringstream stream(value);
    stream >> std::get_time(&parsed, "%H:%M:%S");
    if (stream.fail()) {
        throw RepositoryError("Не удалось разобрать время из базы данных: " + value);
    }
    return std::chrono::hours(parsed.tm_hour) + std::chrono::minutes(parsed.tm_min);
}

}
