/*
 * This file is part of Project SkyFire https://www.projectskyfire.org.
 * See LICENSE.md file for Copyright information
 */
#include "KezanOpeningRules.h"
#include <iostream>

#define CHECK(condition) do { if (!(condition)) { std::cerr << "Failed at line " << __LINE__ << '\n'; return 1; } } while (false)

int main()
{
    using namespace KezanOpening;
    CHECK(InStartingCity(648, -8423.8f));
    CHECK(!InStartingCity(648, 900.0f)); // Lost Isles shares the same map.
    CHECK(!InStartingCity(0, -8423.8f));
    struct Tutorial { unsigned cls, spell, quest; };
    Tutorial tutorials[] = {{1,100,14013},{3,56641,14007},{4,2098,14010},
        {5,589,14009},{7,73899,14011},{8,122,14008},{9,172,14012}};
    for (Tutorial const& tutorial : tutorials)
    {
        CHECK(PracticeQuest(tutorial.cls, tutorial.spell) == tutorial.quest);
        CHECK(!PracticeQuest(tutorial.cls, 0));
        for (Tutorial const& other : tutorials)
            if (other.cls != tutorial.cls)
                CHECK(!PracticeQuest(other.cls, tutorial.spell));
    }
    CHECK(!PracticeQuest(2, 100));
    CHECK(!PracticeQuest(10, 100));
    CHECK(!PracticeQuest(8, 5143)); // Old Arcane Missiles instructions must not credit Frost Nova.
    CHECK(!PracticeQuest(5, 2061)); // Old Flash Heal instructions must not credit Shadow Word: Pain.
    CHECK(!PracticeQuest(9, 348));  // Old Immolate instructions must not credit Corruption.
    CHECK(MayUseCar(true, true, true, false));
    CHECK(!MayUseCar(false, true, true, false));
    CHECK(!MayUseCar(true, false, true, false));
    CHECK(!MayUseCar(true, true, false, false));
    CHECK(!MayUseCar(true, true, true, true));
    CHECK(MayPickUp(11,11,true,true,false));
    CHECK(!MayPickUp(11,12,true,true,false)); // Another player's car cannot credit us.
    CHECK(!MayPickUp(0,0,true,true,false));
    CHECK(!MayPickUp(11,11,false,true,false)); // Nearby parked cars cannot credit a bystander.
    CHECK(!MayPickUp(11,11,true,false,false));
    CHECK(!MayPickUp(11,11,true,true,true)); // A restored passenger cannot give duplicate credit.
    std::cout << "Kezan class, map, vehicle ownership and pickup checks passed\n";
    return 0;
}
