/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SKYFIRE_BALLOON_SCENE_RULES_H
#define SKYFIRE_BALLOON_SCENE_RULES_H
#include <cstdint>
namespace WanderingIsle
{
constexpr std::uint32_t BalloonQuest=29791, BalloonBoardCredit=56378, BalloonPainCredit=55939;
constexpr std::uint32_t BalloonFinishTime=214532;
constexpr std::int8_t BalloonPlayerSeat=0, BalloonAysaSeat=1, BalloonJiSeat=2;
inline bool BalloonCanStart(bool eligible,bool alive,bool aboard,bool crewReady) { return eligible && alive && aboard && crewReady; }
inline bool BalloonCanDiscover(bool eligible,bool alive,bool aboard,std::uint32_t leg) { return eligible && alive && aboard && leg>=3; }
struct BalloonPoint { float x,y,z; };
struct BalloonLeg { std::uint32_t at,duration,offset,count; };
static BalloonPoint const BalloonRoute[] = {
    { 934.23956000f,4571.04440000f,233.65158000f },
    { 1015.71530000f,4604.32900000f,216.54951000f },
    { 1056.44790000f,4658.65500000f,187.73737000f },
    { 1081.41850000f,4796.37500000f,157.66225000f },
    { 1091.84900000f,4926.61600000f,137.92683000f },
    { 1026.32810000f,5137.09700000f,138.05545000f },
    { 818.29340000f,5216.31000000f,134.63963000f },
    { 621.71530000f,5132.55660000f,142.15000000f },
    { 547.25520000f,5035.90620000f,130.49385000f },
    { 440.75174000f,4867.26100000f,117.57952000f },
    { 403.52084000f,4650.16300000f,81.13639000f },
    { 341.30383000f,4475.93500000f,75.50136000f },
    { 222.55730000f,4369.27250000f,93.21405000f },
    { 164.75868000f,4297.12600000f,112.24255000f },
    { 131.75174000f,4156.70750000f,124.63768000f },
    { 123.95139000f,4109.05220000f,124.63768000f },
    { 112.04688000f,3931.90450000f,128.34170000f },
    { 218.50000000f,3824.76900000f,137.57524000f },
    { 388.92360000f,3765.60500000f,159.46547000f },
    { 596.57117000f,3689.25340000f,183.04228000f },
    { 745.18580000f,3664.53220000f,194.04964000f },
};
static BalloonLeg const BalloonLegs[] = {
    { 0,44491,0,4 },
    { 44179,98889,4,4 },
    { 142990,42320,8,7 },
    { 185594,29142,15,6 },
};
struct BalloonLine { std::uint32_t at,entry,sound; bool yell; char const* text; };
static BalloonLine const BalloonLines[] = {
    { 93,56660,27297,false,"$p, where's Master Shang?" },
    { 3307,56661,27431,false,"...Ji, they were in the Wood of Staves.  You know where Master Shang is now." },
    { 9734,56660,27298,false,"Bah, let a pandaren hope, would you?  I'm going to miss the old man." },
    { 20202,56661,27432,false,"Ji, be respectful when we speak to Shen-zin Su." },
    { 25818,56660,27299,false,"When am I not respectful?  You hurt me, Aysa." },
    { 31434,56661,27433,false,"I might if you embarrass us." },
    { 44289,56661,27434,true,"Shen-zin Su, we are the descendants of Liu Lang.  We've sensed your pain, and we want to help." },
    { 51511,56661,27435,true,"What ails you Shen-zin Su?  What can we do?" },
    { 57533,56676,27822,false,"I am in pain, but it warms my heart that Liu Lang's grandchildren have not forgotten me." },
    { 71199,56676,27823,false,"There is a thorn in my side.  I cannot remove it." },
    { 84849,56676,27824,false,"The pain is unbearable, and I can no longer swim straight." },
    { 98499,56676,27825,false,"Please grandchildren, can you remove this thorn?  I cannot do so on my own." },
    { 113350,56661,27436,true,"Of course, Shen-zin Su!  But your shell is large, and I do not know where this thorn could be." },
    { 120183,56676,27826,false,"It is in the forest where your feet do not walk.  Continue along the mountains and you will find it." },
    { 135065,56661,27437,true,"We will find it, and we will remove it.  You have our word!" },
    { 141898,56676,27827,false,"Thank you, grandchildren." },
    { 148716,56660,27300,false,"A thorn?  And I left my tweezers at home." },
    { 155143,56660,27301,false,"How could such a thing cause pain to something so large?" },
    { 161586,56661,27438,false,"We'll know soon enough." },
    { 176063,56660,27302,false,"Are you seeing what I'm seeing?!  Is that a boat?!" },
    { 182490,56661,27439,false,"It is a boat... a whole airship!  That's a bigger thorn than I was expecting." },
    { 189713,56660,27303,false,"And those aren't pandaren down there.  They've got no fur." },
    { 196967,56661,27440,false,"Someone has crashed into our island.  Removing this thorn may be more complicated than we thought." },
    { 203394,56661,27441,false,"We should let Elder Shaopai know and then plan our next move." },
};
}
#endif
