/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "GameEventSchedule.h"
#include "Platform/TimeUtils.h"

#include <limits>

namespace
{
    bool GetFirstWeekdayOfMonth(time_t referenceTime, int monthOffset, int weekday, time_t& result)
    {
        if (weekday < 0 || weekday > 6)
            return false;

        tm localTime;
        if (!Skyfire::LocalTime(referenceTime, localTime))
            return false;

        localTime.tm_mon += monthOffset;
        localTime.tm_mday = 1;
        localTime.tm_hour = 0;
        localTime.tm_min = 0;
        localTime.tm_sec = 0;
        localTime.tm_isdst = -1;

        time_t firstOfMonth = mktime(&localTime);
        if (firstOfMonth == time_t(-1) || !Skyfire::LocalTime(firstOfMonth, localTime))
            return false;

        localTime.tm_mday += (weekday - localTime.tm_wday + 7) % 7;
        localTime.tm_isdst = -1;
        result = mktime(&localTime);
        return result != time_t(-1);
    }

    bool AddLocalMinutes(time_t startTime, uint32 durationMinutes, time_t& result)
    {
        tm localTime;
        if (!Skyfire::LocalTime(startTime, localTime))
            return false;

        localTime.tm_mday += durationMinutes / (24 * 60);
        localTime.tm_min += durationMinutes % (24 * 60);
        localTime.tm_isdst = -1;
        result = mktime(&localTime);
        return result != time_t(-1);
    }

    uint32 GetSecondsUntil(time_t currentTime, time_t transitionTime)
    {
        if (transitionTime <= currentTime)
            return 0;

        double seconds = difftime(transitionTime, currentTime);
        if (seconds >= std::numeric_limits<uint32>::max())
            return std::numeric_limits<uint32>::max();

        return uint32(seconds);
    }
}

bool GameEventSchedule::GetMonthlyFirstWeekdayWindow(time_t currentTime, int weekday, uint32 durationMinutes, EventWindow& window)
{
    if (!durationMinutes || !GetFirstWeekdayOfMonth(currentTime, 0, weekday, window.Start))
        return false;

    if (currentTime < window.Start && !GetFirstWeekdayOfMonth(currentTime, -1, weekday, window.Start))
        return false;

    return AddLocalMinutes(window.Start, durationMinutes, window.End);
}

bool GameEventSchedule::GetAnnualDateWindow(time_t currentTime, time_t firstStart, uint32 durationMinutes, EventWindow& window)
{
    // Annual windows must leave an inactive interval between seasons.
    if (!durationMinutes || durationMinutes >= 365 * 24 * 60)
        return false;

    tm anchor, current;
    if (!Skyfire::LocalTime(firstStart, anchor) || !Skyfire::LocalTime(currentTime, current))
        return false;

    anchor.tm_year = current.tm_year;
    anchor.tm_isdst = -1;
    window.Start = mktime(&anchor);
    if (window.Start == time_t(-1))
        return false;

    // In January the active December window belongs to the previous year.
    if (currentTime < window.Start)
    {
        --anchor.tm_year;
        anchor.tm_isdst = -1;
        window.Start = mktime(&anchor);
    }

    return window.Start != time_t(-1) && AddLocalMinutes(window.Start, durationMinutes, window.End);
}

bool GameEventSchedule::GetAnnualOverride(time_t currentTime, time_t firstStart, uint32 durationMinutes, bool active, CalendarOverride& result)
{
    EventWindow window;
    time_t referenceTime = currentTime < firstStart ? firstStart : currentTime;
    if (!GetAnnualDateWindow(referenceTime, firstStart, durationMinutes, window))
        return false;

    if (currentTime >= window.End)
    {
        uint32 delay = GetSecondsUntilAnnualDateTransition(currentTime, firstStart, durationMinutes);
        if (!delay || !GetAnnualDateWindow(currentTime + delay, firstStart, durationMinutes, window))
            return false;
    }

    result.Active = active;
    result.Until = !active && currentTime < window.Start ? window.Start : window.End;
    return result.Until > currentTime;
}

bool GameEventSchedule::IsAnnualDateActive(time_t currentTime, time_t firstStart, uint32 durationMinutes)
{
    EventWindow window;
    return currentTime >= firstStart
        && GetAnnualDateWindow(currentTime, firstStart, durationMinutes, window)
        && window.Start <= currentTime && currentTime < window.End;
}

uint32 GameEventSchedule::GetSecondsUntilAnnualDateTransition(time_t currentTime, time_t firstStart, uint32 durationMinutes)
{
    if (currentTime < firstStart)
        return GetSecondsUntil(currentTime, firstStart);

    EventWindow window;
    if (!GetAnnualDateWindow(currentTime, firstStart, durationMinutes, window))
        return 0;
    if (currentTime < window.End)
        return GetSecondsUntil(currentTime, window.End);

    tm nextStart;
    if (!Skyfire::LocalTime(window.Start, nextStart))
        return 0;
    ++nextStart.tm_year;
    nextStart.tm_isdst = -1;
    time_t next = mktime(&nextStart);
    return next != time_t(-1) ? GetSecondsUntil(currentTime, next) : 0;
}

bool GameEventSchedule::GetPilgrimsBountyWindow(time_t currentTime, EventWindow& window)
{
    tm date;
    if (!Skyfire::LocalTime(currentTime, date))
        return false;

    date.tm_mon = 10;
    date.tm_mday = 1;
    date.tm_hour = date.tm_min = date.tm_sec = 0;
    date.tm_isdst = -1;
    time_t november = mktime(&date);
    if (november == time_t(-1) || !Skyfire::LocalTime(november, date))
        return false;

    date.tm_mday += (4 - date.tm_wday + 7) % 7 + 21 - 4;
    date.tm_isdst = -1;
    window.Start = mktime(&date);
    return window.Start != time_t(-1) && AddLocalMinutes(window.Start, 7 * 24 * 60, window.End);
}

bool GameEventSchedule::IsPilgrimsBountyActive(time_t currentTime)
{
    EventWindow window;
    return GetPilgrimsBountyWindow(currentTime, window)
        && window.Start <= currentTime && currentTime < window.End;
}

uint32 GameEventSchedule::GetSecondsUntilPilgrimsBountyTransition(time_t currentTime)
{
    EventWindow window;
    if (!GetPilgrimsBountyWindow(currentTime, window))
        return 0;
    if (currentTime < window.Start)
        return GetSecondsUntil(currentTime, window.Start);
    if (currentTime < window.End)
        return GetSecondsUntil(currentTime, window.End);

    tm nextYear;
    if (!Skyfire::LocalTime(currentTime, nextYear))
        return 0;
    ++nextYear.tm_year;
    nextYear.tm_mon = 0;
    nextYear.tm_mday = 1;
    nextYear.tm_isdst = -1;
    time_t reference = mktime(&nextYear);
    if (reference == time_t(-1) || !GetPilgrimsBountyWindow(reference, window))
        return 0;
    return GetSecondsUntil(currentTime, window.Start);
}

bool GameEventSchedule::IsMonthlyFirstWeekdayActive(time_t currentTime, int weekday, uint32 durationMinutes)
{
    EventWindow window;
    return GetMonthlyFirstWeekdayWindow(currentTime, weekday, durationMinutes, window)
        && currentTime >= window.Start
        && currentTime < window.End;
}

uint32 GameEventSchedule::GetSecondsUntilMonthlyFirstWeekdayTransition(time_t currentTime, int weekday, uint32 durationMinutes)
{
    time_t currentMonthStart;
    if (!durationMinutes || !GetFirstWeekdayOfMonth(currentTime, 0, weekday, currentMonthStart))
        return 0;

    if (currentTime < currentMonthStart)
        return GetSecondsUntil(currentTime, currentMonthStart);

    time_t currentMonthEnd;
    if (!AddLocalMinutes(currentMonthStart, durationMinutes, currentMonthEnd))
        return 0;

    if (currentTime < currentMonthEnd)
        return GetSecondsUntil(currentTime, currentMonthEnd);

    time_t nextStart;
    if (!GetFirstWeekdayOfMonth(currentTime, 1, weekday, nextStart))
        return 0;

    return GetSecondsUntil(currentTime, nextStart);
}

bool GameEventSchedule::GetWeeklyDateWindow(time_t currentTime, time_t firstStart, uint32 durationMinutes, EventWindow& window)
{
    if (!durationMinutes || durationMinutes >= 7 * 24 * 60)
        return false;
    tm anchor, current;
    if (!Skyfire::LocalTime(firstStart, anchor) || !Skyfire::LocalTime(currentTime, current))
        return false;
    current.tm_mday -= (current.tm_wday - anchor.tm_wday + 7) % 7;
    current.tm_hour = anchor.tm_hour;
    current.tm_min = anchor.tm_min;
    current.tm_sec = anchor.tm_sec;
    current.tm_isdst = -1;
    window.Start = mktime(&current);
    if (window.Start == time_t(-1))
        return false;
    if (window.Start > currentTime)
    {
        current.tm_mday -= 7;
        current.tm_isdst = -1;
        window.Start = mktime(&current);
    }
    return window.Start != time_t(-1) && AddLocalMinutes(window.Start, durationMinutes, window.End);
}

bool GameEventSchedule::IsWeeklyDateActive(time_t currentTime, time_t firstStart, uint32 durationMinutes)
{
    EventWindow window;
    return currentTime >= firstStart && GetWeeklyDateWindow(currentTime, firstStart, durationMinutes, window)
        && window.Start <= currentTime && currentTime < window.End;
}

uint32 GameEventSchedule::GetSecondsUntilWeeklyDateTransition(time_t currentTime, time_t firstStart, uint32 durationMinutes)
{
    if (currentTime < firstStart)
        return GetSecondsUntil(currentTime, firstStart);
    EventWindow window;
    if (!GetWeeklyDateWindow(currentTime, firstStart, durationMinutes, window))
        return 0;
    if (currentTime < window.End)
        return GetSecondsUntil(currentTime, window.End);
    time_t next;
    return AddLocalMinutes(window.Start, 7 * 24 * 60, next) ? GetSecondsUntil(currentTime, next) : 0;
}
