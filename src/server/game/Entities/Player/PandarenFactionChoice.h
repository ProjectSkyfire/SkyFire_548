/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SKYFIRE_PANDAREN_FACTION_CHOICE_H
#define SKYFIRE_PANDAREN_FACTION_CHOICE_H
#include <cstdint>

namespace PandarenFate
{
enum : unsigned { Quest=31450, Credit=64594, ControllerReady=74001, BeginIntro=74002, BeginDeparture=74003 };
struct Destination
{
    unsigned race,language,pandarenLanguage,map;
    float x,y,z,o;
};
inline Destination const* ForChoice(unsigned choice)
{
    // Client values are Horde=0 and Alliance=1. The Alliance point is from
    // the original 18019 transfer packet, beside Aysa's mainland spawn.
    static Destination const destinations[]={
        {26,669,108131,1,1357.62f,-4373.55f,26.13f,0.13f},
        {25,668,108130,0,-9066.33f,433.165f,93.0558f,0.6632251f}
    };
    return choice<2 ? &destinations[choice] : nullptr;
}
inline Destination const* ForRace(unsigned race)
{
    return race==26 ? ForChoice(0) : race==25 ? ForChoice(1) : nullptr;
}
inline bool Eligible(bool alive,unsigned map,unsigned race,bool incomplete,unsigned choice)
{
    return alive && map==860 && race==24 && incomplete && ForChoice(choice);
}
enum class DepartureEvent { None, Movie, Travel };
class Departure
{
    std::uint32_t remaining=2000;
    bool movie=false,travel=false;
public:
    DepartureEvent Advance(std::uint32_t diff)
    {
        if (travel) return DepartureEvent::None;
        if (diff<remaining) { remaining-=diff; return DepartureEvent::None; }
        if (!movie)
        {
            movie=true;
            // Start a fresh movie interval even after a delayed update, so
            // lag cannot immediately teleport the player out of the movie.
            remaining=40250;
            return DepartureEvent::Movie;
        }
        travel=true;
        return DepartureEvent::Travel;
    }
};
}
#endif
