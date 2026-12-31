/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#ifndef SKYFIRE_ZONE_WANDERING_ISLE_H
#define SKYFIRE_ZONE_WANDERING_ISLE_H
#include <cstdint>
class Creature;
class Player;
namespace WanderingIsle
{
Creature* FindPersonalActor(Player const* player, std::uint32_t entry);
std::uint64_t SummonerGuid(Creature* actor);
Player* SummonerPlayer(Creature* actor);
}
namespace WanderingIsleNorth { namespace FusPond { void AddSC_fus_pond_rescue(); } }
namespace WanderingIsleNorth { namespace Tushui { void AddSC_tushui_meditation(); } }
namespace WanderingIsleNorth { namespace HuoArrival { void AddSC_huo_temple_arrival(); } }
namespace WanderingIsleNorth { namespace Temple { void AddSC_temple_story_phases(); } }
namespace WanderingIsleNorth { namespace FactionChoice { void AddSC_wandering_isle_faction_choice(); } }
namespace WanderingIsleEast { namespace Pools { void AddSC_singing_pool_curses(); } }
namespace WanderingIsleEast { namespace Wugou { void AddSC_wugou_wake_scene(); } }
namespace WanderingIsleWest { namespace Fireworks { void AddSC_fe_feng_village(); } }
namespace WanderingIsleWest { namespace Dafeng { void AddSC_dafeng_wind_chamber(); } }
namespace WanderingIsleWest { namespace Skies { void AddSC_battle_for_the_skies(); } }
namespace WanderingIsleWest { namespace Balloon { void AddSC_shen_zin_su_balloon(); } }
namespace WanderingIsleWest { namespace Braziers { void AddSC_challenger_fires(); } }
namespace WanderingIsleSouth { namespace Gates { void AddSC_bidden_to_greatness(); } }
namespace WanderingIsleSouth { namespace PeiWu { void AddSC_pei_wu_forest(); } }
namespace WanderingIsleShared { namespace Carts { void AddSC_wandering_isle_carts(); } }
namespace WanderingIsleShared { namespace Jojo { void AddSC_jojo_reed_scene(); } }
namespace WanderingIsleWest { namespace Staves { void AddSC_wandering_isle_staves(); } }
namespace WanderingIsleNorth { namespace Draft { void AddSC_wandering_isle_draft(); } }
namespace WanderingIsleNorth { namespace TempleMaster { void AddSC_wandering_isle_temple_master(); } }
namespace WanderingIsleWest { namespace Huo { void AddSC_wandering_isle_huo(); } }
namespace WanderingIsleNorth { namespace Jaomin { void AddSC_wandering_isle_jaomin(); } }
namespace WanderingIsleNorth { namespace Training { void AddSC_wandering_isle_training(); } }
namespace WanderingIsleWest { namespace Skies { bool HasBattleMaster(Player const* player); } }
#endif
