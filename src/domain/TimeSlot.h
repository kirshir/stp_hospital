#pragma once

#include <chrono>
#include <string>

class TimeSlot {
public:
    using TimePoint = std::chrono::system_clock::time_point;

    TimeSlot(TimePoint start, TimePoint end);

    TimePoint start() const;
    TimePoint end() const;

    bool overlaps(const TimeSlot& other) const;
    bool operator<(const TimeSlot& other) const;

    static TimePoint makeTime(int year, int month, int day, int hour, int minute);
    static TimePoint dateAtMidnight(int year, int month, int day);
    static TimeSlot at(int year, int month, int day, int startMinutes, int durationMinutes);
    static int minutesFromMidnight(TimePoint time);
    static std::string format(TimePoint time);
    static std::string formatDate(TimePoint time);

private:
    TimePoint start_;
    TimePoint end_;
};
