#include "VendorRequirements.h"
#include <iostream>
#include <vector>

struct Reward
{
    int Racemask;
    unsigned Standing;
    std::vector<unsigned> Achievements;
};

int main()
{
    using namespace VendorRequirements;
    if (!MeetsGuildLevel(0, 0) || MeetsGuildLevel(1, 25) || MeetsGuildLevel(24, 25) ||
        !MeetsGuildLevel(25, 25) || !MeetsGuildLevel(25, 5))
        return 1;
    if (MeetsAchievement(true, true, false) || !MeetsAchievement(true, false, true) ||
        MeetsAchievement(false, false, true) || !MeetsAchievement(false, true, false))
        return 2;

    Reward reward{1, 6, {100, 200}};
    auto complete = [](unsigned id) { return id == 100 || id == 200; };
    auto partial = [](unsigned id) { return id == 100; };
    if (MeetsGuildReward(reward, false, 1, 6, complete) ||
        MeetsGuildReward(reward, true, 2, 6, complete) ||
        MeetsGuildReward(reward, true, 1, 5, complete) ||
        MeetsGuildReward(reward, true, 1, 6, partial) ||
        !MeetsGuildReward(reward, true, 1, 6, complete) ||
        !MeetsGuildReward(reward, true, 1, 7, complete))
        return 3;
    Reward unrestricted{-1, 0, {}};
    if (!MeetsGuildReward(unrestricted, true, 0x1000000, 0, partial))
        return 4;
    unrestricted.Racemask = 0;
    if (!MeetsGuildReward(unrestricted, true, 1, 0, partial))
        return 5;
    if (!AchievementAppliesToFaction(-1, true) || !AchievementAppliesToFaction(-1, false) ||
        !AchievementAppliesToFaction(0, true) || AchievementAppliesToFaction(0, false) ||
        !AchievementAppliesToFaction(1, false) || AchievementAppliesToFaction(1, true))
        return 6;
    // Paired faction achievements are alternatives, while universal
    // requirements in the same reward must still be completed.
    auto allianceComplete = [](unsigned id) { return id == 100 || !AchievementAppliesToFaction(0, false); };
    if (!MeetsGuildReward(reward, true, 1, 6, allianceComplete))
        return 7;
    for (unsigned month = 1; month <= 12; ++month)
        for (unsigned offered = 1; offered <= 12; ++offered)
        {
            unsigned item = 37897 + offered;
            if (MonthlyBrewAvailable(item, month, false) ||
                MonthlyBrewAvailable(item, month, true) != (month == offered))
                return 8;
        }
    if (!MonthlyBrewAvailable(159, 12, false) || MonthlyBrewAvailable(37909, 0, true))
        return 9;
    std::cout << "Guild level, achievement owner and guild reward purchase gates passed\n";
    return 0;
}
