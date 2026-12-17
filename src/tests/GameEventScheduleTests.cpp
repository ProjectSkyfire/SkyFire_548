/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "GameEventSchedule.h"
#include "TimeUtils.h"

#include <iostream>

namespace
{
    uint32 constexpr DarkmoonFaireDurationMinutes = 7 * 24 * 60;

    bool Expect(bool condition, char const* message)
    {
        if (!condition)
            std::cerr << message << '\n';

        return condition;
    }

    time_t MakeLocalTime(int year, int month, int day, int hour = 0, int minute = 0, int second = 0)
    {
        tm localTime = {};
        localTime.tm_year = year - 1900;
        localTime.tm_mon = month - 1;
        localTime.tm_mday = day;
        localTime.tm_hour = hour;
        localTime.tm_min = minute;
        localTime.tm_sec = second;
        localTime.tm_isdst = -1;
        return mktime(&localTime);
    }

    bool HasLocalDate(time_t value, int year, int month, int day, int hour = 0)
    {
        tm localTime;
        return Skyfire::LocalTime(value, localTime)
            && localTime.tm_year == year - 1900
            && localTime.tm_mon == month - 1
            && localTime.tm_mday == day
            && localTime.tm_hour == hour;
    }

    bool TestPilgrimsBounty()
    {
        bool passed = true;
        GameEventSchedule::EventWindow window;
        for (int year = 2024; year <= 2036; ++year)
        {
            time_t reference = MakeLocalTime(year, 1, 1);
            passed &= Expect(GameEventSchedule::GetPilgrimsBountyWindow(reference, window), "Pilgrim window must be valid");
            tm start;
            Skyfire::LocalTime(window.Start, start);
            passed &= Expect(start.tm_mon == 10 && start.tm_wday == 0 && start.tm_mday >= 18 && start.tm_mday <= 24,
                "Pilgrim start must be the Sunday before the fourth Thursday of November");
            passed &= Expect(!GameEventSchedule::IsPilgrimsBountyActive(window.Start - 1)
                && GameEventSchedule::IsPilgrimsBountyActive(window.Start)
                && GameEventSchedule::IsPilgrimsBountyActive(window.End - 1)
                && !GameEventSchedule::IsPilgrimsBountyActive(window.End), "Pilgrim start/end boundaries failed");
            passed &= Expect(GameEventSchedule::GetSecondsUntilPilgrimsBountyTransition(window.Start - 1) == 1
                && GameEventSchedule::GetSecondsUntilPilgrimsBountyTransition(window.End - 1) == 1,
                "Pilgrim transition must occur at the exact boundary");
            time_t next = window.End + GameEventSchedule::GetSecondsUntilPilgrimsBountyTransition(window.End);
            GameEventSchedule::EventWindow nextWindow;
            passed &= Expect(GameEventSchedule::GetPilgrimsBountyWindow(MakeLocalTime(year + 1, 1, 1), nextWindow)
                && next == nextWindow.Start, "Pilgrim next-year transition failed");
        }
        passed &= Expect(GameEventSchedule::GetPilgrimsBountyWindow(MakeLocalTime(2026, 11, 22), window)
            && HasLocalDate(window.Start, 2026, 11, 22) && HasLocalDate(window.End, 2026, 11, 29),
            "Pilgrim 2026 window should be November 22 through November 28");
        return passed;
    }

    bool TestSeptemberBoundaries()
    {
        bool passed = true;

        passed &= Expect(!GameEventSchedule::IsMonthlyFirstWeekdayActive(MakeLocalTime(2026, 9, 5, 23, 59, 59), 0, DarkmoonFaireDurationMinutes),
            "Darkmoon Faire should be inactive before the first Sunday");
        passed &= Expect(GameEventSchedule::IsMonthlyFirstWeekdayActive(MakeLocalTime(2026, 9, 6), 0, DarkmoonFaireDurationMinutes),
            "Darkmoon Faire should start at midnight on the first Sunday");
        passed &= Expect(GameEventSchedule::IsMonthlyFirstWeekdayActive(MakeLocalTime(2026, 9, 12, 23, 59, 59), 0, DarkmoonFaireDurationMinutes),
            "Darkmoon Faire should remain active through the following Saturday");
        passed &= Expect(!GameEventSchedule::IsMonthlyFirstWeekdayActive(MakeLocalTime(2026, 9, 13), 0, DarkmoonFaireDurationMinutes),
            "Darkmoon Faire should stop at midnight on the following Sunday");

        return passed;
    }

    bool TestWinterVeil()
    {
        bool passed = true;
        // Retail opens at 10:00 Pacific, noon on the Central-time realm.
        time_t anchor = MakeLocalTime(2026, 12, 15, 12);
        uint32 const duration = 18 * 24 * 60;
        GameEventSchedule::EventWindow window;
        for (int year = 2026; year <= 2036; ++year)
        {
            time_t start = MakeLocalTime(year, 12, 15, 12);
            time_t end = MakeLocalTime(year + 1, 1, 2, 12);
            passed &= Expect(GameEventSchedule::GetAnnualDateWindow(start, anchor, duration, window)
                && window.Start == start && window.End == end, "Winter Veil must preserve calendar dates across leap years");
            passed &= Expect(!GameEventSchedule::IsAnnualDateActive(start - 1, anchor, duration)
                && GameEventSchedule::IsAnnualDateActive(start, anchor, duration)
                && GameEventSchedule::IsAnnualDateActive(end - 1, anchor, duration)
                && !GameEventSchedule::IsAnnualDateActive(end, anchor, duration), "Winter Veil boundaries failed");
            passed &= Expect(GameEventSchedule::GetSecondsUntilAnnualDateTransition(start - 1, anchor, duration) == 1
                && GameEventSchedule::GetSecondsUntilAnnualDateTransition(end - 1, anchor, duration) == 1,
                "Winter Veil transitions must use the same calendar as activity checks");
            passed &= Expect(end + GameEventSchedule::GetSecondsUntilAnnualDateTransition(end, anchor, duration)
                == MakeLocalTime(year + 1, 12, 15, 12), "Winter Veil next season must not drift");
        }
        time_t giftStart = MakeLocalTime(2026, 12, 25, 12);
        passed &= Expect(!GameEventSchedule::IsAnnualDateActive(giftStart - 1, giftStart, 8 * 24 * 60)
            && GameEventSchedule::IsAnnualDateActive(MakeLocalTime(2027, 1, 2, 11, 59, 59), giftStart, 8 * 24 * 60)
            && !GameEventSchedule::IsAnnualDateActive(MakeLocalTime(2027, 1, 2, 12), giftStart, 8 * 24 * 60),
            "Gifts must close at noon Central on January 2");
        time_t early = MakeLocalTime(2026, 12, 13);
        passed &= Expect(GameEventSchedule::IsAnnualDateActive(early, early, 21 * 24 * 60)
            && !GameEventSchedule::IsAnnualDateActive(MakeLocalTime(2027, 1, 3), early, 21 * 24 * 60),
            "An explicitly configured early test season must survive restart and end correctly");
        passed &= Expect(!GameEventSchedule::GetAnnualDateWindow(anchor, anchor, 0, window), "An empty annual season must be rejected");
        return passed;
    }

    bool TestAnnualOverrides()
    {
        bool passed = true;
        time_t anchor = MakeLocalTime(2026, 12, 25, 12);
        GameEventSchedule::CalendarOverride override;
        for (int year = 2026; year <= 2036; ++year)
        {
            time_t early = MakeLocalTime(year, 12, 16, 18, 25, 54);
            time_t start = MakeLocalTime(year, 12, 25, 12);
            time_t end = MakeLocalTime(year + 1, 1, 2, 12);
            passed &= Expect(GameEventSchedule::GetAnnualOverride(early, anchor, 8 * 24 * 60, true, override)
                && override.Active && override.Until == end,
                "Early gifts must close on January 2, not eight days after the GM command");
            passed &= Expect(GameEventSchedule::GetAnnualOverride(early, anchor, 8 * 24 * 60, false, override)
                && !override.Active && override.Until == start,
                "Stopping an early test must preserve the December 25 automatic opening");
            passed &= Expect(GameEventSchedule::GetAnnualOverride(start, anchor, 8 * 24 * 60, false, override)
                && !override.Active && override.Until == end,
                "A manual stop during the season must last only through that season");
            passed &= Expect(GameEventSchedule::GetAnnualOverride(end - 1, anchor, 8 * 24 * 60, true, override)
                && override.Until == end,
                "Starting gifts one second before closing must not extend the season");
            passed &= Expect(!GameEventSchedule::IsAnnualDateActive(end, anchor, 8 * 24 * 60)
                && GameEventSchedule::IsAnnualDateActive(MakeLocalTime(year + 1, 12, 25, 12), anchor, 8 * 24 * 60),
                "Manual overrides must not shift the configured next year's season");
        }
        passed &= Expect(!GameEventSchedule::GetAnnualOverride(anchor, anchor, 0, true, override),
            "An invalid annual calendar cannot acquire a manual override");
        return passed;
    }

    bool TestWeeklyFishing()
    {
        bool passed = true;
        time_t anchor = MakeLocalTime(2026, 12, 13, 14);
        for (int year = 2027; year <= 2036; ++year)
            for (int month = 1; month <= 12; ++month)
                for (int day = 1; day <= 28; ++day)
                {
                    time_t now = MakeLocalTime(year, month, day, 18);
                    GameEventSchedule::EventWindow window;
                    passed &= Expect(GameEventSchedule::GetWeeklyDateWindow(now, anchor, 120, window), "Weekly fishing window missing");
                    tm date;
                    Skyfire::LocalTime(window.Start, date);
                    passed &= Expect(date.tm_wday == 0 && date.tm_hour == 14, "Fishing start must remain Sunday 14:00");
                    passed &= Expect(window.End - window.Start == 7200, "Fishing must last two hours");
                    passed &= Expect(!GameEventSchedule::IsWeeklyDateActive(window.Start - 1, anchor, 120)
                        && GameEventSchedule::IsWeeklyDateActive(window.Start, anchor, 120)
                        && GameEventSchedule::IsWeeklyDateActive(window.End - 1, anchor, 120)
                        && !GameEventSchedule::IsWeeklyDateActive(window.End, anchor, 120), "Weekly fishing boundaries failed");
                    time_t next = window.End + GameEventSchedule::GetSecondsUntilWeeklyDateTransition(window.End, anchor, 120);
                    Skyfire::LocalTime(next, date);
                    passed &= Expect(date.tm_wday == 0 && date.tm_hour == 14 && next > window.Start, "Next Sunday must preserve local time across DST");
                }
        GameEventSchedule::EventWindow invalid;
        passed &= Expect(!GameEventSchedule::GetWeeklyDateWindow(anchor, anchor, 0, invalid)
            && !GameEventSchedule::GetWeeklyDateWindow(anchor, anchor, 10080, invalid), "Invalid weekly duration accepted");
        return passed;
    }

    bool TestPiratesDay()
    {
        bool passed=true;
        time_t anchor=MakeLocalTime(2026,9,19);
        for (int year=2026;year<=2036;++year)
        {
            time_t start=MakeLocalTime(year,9,19),end=MakeLocalTime(year,9,20);
            passed &= Expect(!GameEventSchedule::IsAnnualDateActive(start-1,anchor,1440), "Pirates Day started early");
            passed &= Expect(GameEventSchedule::IsAnnualDateActive(start,anchor,1440), "Pirates Day did not start on September 19");
            passed &= Expect(GameEventSchedule::IsAnnualDateActive(end-1,anchor,1440), "Pirates Day ended early");
            passed &= Expect(!GameEventSchedule::IsAnnualDateActive(end,anchor,1440), "Pirates Day did not end on September 20");
            uint32 delay=GameEventSchedule::GetSecondsUntilAnnualDateTransition(end,anchor,1440);
            passed &= Expect(HasLocalDate(end+delay,year+1,9,19), "Pirates Day drifted across a leap year");
        }
        return passed;
    }

    bool TestMonthlyTransitions()
    {
        bool passed = true;
        GameEventSchedule::EventWindow window;

        time_t beforeSeptemberFaire = MakeLocalTime(2026, 9, 5, 23, 59, 59);
        uint32 delay = GameEventSchedule::GetSecondsUntilMonthlyFirstWeekdayTransition(beforeSeptemberFaire, 0, DarkmoonFaireDurationMinutes);
        passed &= Expect(delay == 1 && HasLocalDate(beforeSeptemberFaire + delay, 2026, 9, 6),
            "The transition before the Faire should be the current month's first Sunday");

        passed &= Expect(GameEventSchedule::GetMonthlyFirstWeekdayWindow(MakeLocalTime(2026, 10, 4), 0, DarkmoonFaireDurationMinutes, window)
            && HasLocalDate(window.Start, 2026, 10, 4)
            && HasLocalDate(window.End, 2026, 10, 11),
            "October Darkmoon Faire should run from October 4 through October 10");
        passed &= Expect(GameEventSchedule::GetMonthlyFirstWeekdayWindow(MakeLocalTime(2026, 11, 1), 0, DarkmoonFaireDurationMinutes, window)
            && HasLocalDate(window.Start, 2026, 11, 1)
            && HasLocalDate(window.End, 2026, 11, 8),
            "November Darkmoon Faire should preserve local midnight across daylight saving time");
        passed &= Expect(GameEventSchedule::GetMonthlyFirstWeekdayWindow(MakeLocalTime(2026, 12, 6), 0, DarkmoonFaireDurationMinutes, window)
            && HasLocalDate(window.Start, 2026, 12, 6)
            && HasLocalDate(window.End, 2026, 12, 13),
            "December Darkmoon Faire should handle a 35-day gap between first Sundays");

        time_t afterSeptemberFaire = MakeLocalTime(2026, 9, 13);
        delay = GameEventSchedule::GetSecondsUntilMonthlyFirstWeekdayTransition(afterSeptemberFaire, 0, DarkmoonFaireDurationMinutes);
        passed &= Expect(HasLocalDate(afterSeptemberFaire + delay, 2026, 10, 4),
            "The next transition after September should be the October first Sunday");

        return passed;
    }
}

int main()
{
    bool passed = true;
    passed &= TestPiratesDay();
    passed &= TestWeeklyFishing();
    passed &= TestPilgrimsBounty();
    passed &= TestSeptemberBoundaries();
    passed &= TestMonthlyTransitions();
    passed &= TestWinterVeil();
    passed &= TestAnnualOverrides();
    return passed ? 0 : 1;
}
