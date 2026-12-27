/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "Player.h"
#include "TemporarySummon.h"
#include "HuoTempleArrival.h"
#include "HuoTempleScene.h"
#include "ObjectAccessor.h"
#include "Chat.h"
#include <unordered_map>

namespace
{
constexpr uint32 QuestId = 29423;
constexpr uint32 FollowerEntry = 54958;
constexpr uint32 SummonSpell = 128700;
constexpr uint32 BlessingSpell = 102630;

Creature* OwnCompanion(Player* player, uint32 entry)
{
    for (TempSummon* actor : player->GetSummons())
        if (actor && actor->GetEntry() == entry && actor->IsInWorld() && actor->IsAlive())
            return actor;
    return nullptr;
}

void SummonCompanions(Player* player)
{
    if (!OwnCompanion(player, 61126))
        if (Creature* aysa = player->SummonCreature(61126, 968.2688f, 3602.207f, 196.6442f, 0.0f,
            TempSummonType::TEMPSUMMON_TIMED_OR_CORPSE_DESPAWN, 120000))
            aysa->GetMotionMaster()->MovePoint(0, 966.3715f, 3602.764f, 196.47968f);
    if (!OwnCompanion(player, 61127))
        if (Creature* ji = player->SummonCreature(61127, 971.5566f, 3607.8015f, 195.71495f, 0.0f,
            TempSummonType::TEMPSUMMON_TIMED_OR_CORPSE_DESPAWN, 120000))
            ji->GetMotionMaster()->MovePoint(0, 966.1493f, 3607.0894f, 196.51373f);
}

void SayTo(Creature* actor, Player* player, char const* line, uint32 sound)
{
    std::string text(line);
    for (size_t at = text.find("$n"); at != std::string::npos; at = text.find("$n", at))
        text.replace(at, 2, player->GetName());
    WorldPacket packet;
    ChatHandler::BuildChatPacket(packet, ChatMsg::CHAT_MSG_MONSTER_SAY,
        Language::LANG_UNIVERSAL, actor, player, text);
    player->SendDirectMessage(&packet);
    actor->PlayDirectSound(sound, player);
}

bool TryArrival(Player* player)
{
    if (!player->IsInWorld() || player->GetMapId() != 860 || !player->IsAlive() ||
        player->GetQuestStatus(QuestId) != QUEST_STATUS_INCOMPLETE)
        return false;

    // Search the owner's summon list, including followers outside the local
    // grid search radius. Another player's Huo must never satisfy this quest.
    bool hasOwnFollower = false;
    TempSummon* follower = nullptr;
    for (TempSummon* summon : player->GetSummons())
        if (summon && summon->GetEntry() == FollowerEntry && summon->IsInWorld() && summon->IsAlive())
        {
            hasOwnFollower = true;
            if (player->InSamePhase(summon) && player->IsWithinDistInMap(summon, 15.0f))
                follower = summon;
        }

    Creature* master = player->FindNearestCreature(54786, 25.0f, true);
    bool atTemple = player->GetAreaId() == 5820;
    bool masterNearby = master && player->CanSeeOrDetect(master) && player->IsWithinLOSInMap(master);
    auto action = WanderingIsle::HuoArrival(true, true, true, hasOwnFollower,
        follower != nullptr, atTemple, masterNearby);
    if (action == WanderingIsle::HuoArrivalAction::Summon)
    {
        // Summon effects are not replayed when a saved aura is loaded at login.
        // Recast only if this player no longer has the quest follower.
        if (!player->HasAura(BlessingSpell))
            player->CastSpell(player, BlessingSpell, true);
        player->CastSpell(player, SummonSpell, true);
        return false;
    }
    if (action != WanderingIsle::HuoArrivalAction::Arrive)
        return false;

    player->KilledMonsterCredit(61128);
    SayTo(master, player, "Welcome, Huo. The people have missed your warmth.", 27788);
    SummonCompanions(player);
    follower->GetMotionMaster()->MovePoint(0, 955.11584f, 3604.04f, 200.71805f);
    follower->DeleteCharmInfo();
    follower->DespawnOrUnsummon(60000);
    return true;
}

class HuoArrivalTrigger : public AreaTriggerScript
{
public:
    HuoArrivalTrigger() : AreaTriggerScript("at_temple_of_five_dawns") { }
    bool OnTrigger(Player* player, AreaTriggerEntry const*) OVERRIDE { return TryArrival(player); }
};

class HuoTempleCompanion : public CreatureScript
{
    struct CompanionAI : ScriptedAI
    {
        explicit CompanionAI(Creature* creature) : ScriptedAI(creature) { }
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            TempSummon* summon = me->ToTempSummon();
            return summon && summon->GetSummonerGUID() == player->GetGUID();
        }
        void UpdateAI(uint32) OVERRIDE
        {
            TempSummon* summon = me->ToTempSummon();
            Player* owner = summon ? ObjectAccessor::GetPlayer(*me, summon->GetSummonerGUID()) : nullptr;
            if (!owner || owner->GetMapId() != 860 ||
                (owner->GetQuestStatus(QuestId) == QUEST_STATUS_NONE && !owner->GetQuestRewardStatus(QuestId)))
                me->DespawnOrUnsummon();
        }
    };
public:
    HuoTempleCompanion() : CreatureScript("npc_huo_temple_companion") { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new CompanionAI(creature); }
};

class HuoTempleController : public CreatureScript
{
    struct ControllerAI : ScriptedAI
    {
        uint64 ownerGuid = 0, masterGuid = 0;
        WanderingIsle::HuoTempleSceneClock clock;
        explicit ControllerAI(Creature* creature) : ScriptedAI(creature) { }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player = summoner ? summoner->ToPlayer() : nullptr;
            if (!player) { me->DespawnOrUnsummon(); return; }
            for (TempSummon* actor : player->GetSummons())
                if (actor && actor != me && actor->GetEntry() == 56550 && actor->IsInWorld())
                { me->DespawnOrUnsummon(); return; }
            ownerGuid = player->GetGUID();
            if (Creature* master = player->FindNearestCreature(54786, 60.0f, true))
                masterGuid = master->GetGUID();
            SummonCompanions(player);
            me->DespawnOrUnsummon(65000);
        }
        void Abort(Player* player)
        {
            if (player)
                for (uint32 entry : {61126u, 61127u})
                    if (Creature* actor = OwnCompanion(player, entry)) actor->DespawnOrUnsummon();
            me->DespawnOrUnsummon();
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            Player* player = ObjectAccessor::GetPlayer(*me, ownerGuid);
            Creature* master = ObjectAccessor::GetCreature(*me, masterGuid);
            if (!player || !master || !player->GetQuestRewardStatus(QuestId) ||
                !player->IsWithinDistInMap(me, 100.0f))
            { Abort(player); return; }
            clock.Update(diff);
            unsigned cue;
            while (clock.Next(cue))
            {
                switch (cue)
                {
                    case 0:
                        SayTo(master, player, "You have conquered every challenge I put before you, $n. You have found Huo and brought him safely to the temple.", 27789);
                        break;
                    case 1:
                        SayTo(master, player, "There is a much larger problem we face now, my students. Shen-zin Su is in pain. If we do not act, the very land on which we stand could die, and all of us with it.", 27790);
                        break;
                    case 2:
                        SayTo(master, player, "We need to speak to Shen-zin Su and discover how to heal it. And to do that, we need the four elemental spirits returned. Huo was the first.", 27791);
                        break;
                    case 3:
                        SayTo(master, player, "Ji, I'd like you to go to the Dai-Lo Farmstead in search of Wugou, the spirit of earth.", 27792);
                        break;
                    case 4:
                        if (Creature* ji = OwnCompanion(player, 61127))
                        {
                            SayTo(ji, player, "On it!", 27306);
                            ji->GetMotionMaster()->MovePoint(1, 950.7555f, 3588.809f, 196.8154f);
                            ji->DespawnOrUnsummon(16000);
                        }
                        break;
                    case 5:
                        SayTo(master, player, "Aysa, I want you to go to the Singing Pools to find Shu, the spirit of water.", 27793);
                        break;
                    case 6:
                        if (Creature* aysa = OwnCompanion(player, 61126))
                        {
                            SayTo(aysa, player, "Yes master.", 27406);
                            aysa->GetMotionMaster()->MovePoint(2, 943.1327f, 3572.154f, 193.6543f);
                            aysa->DespawnOrUnsummon(18000);
                        }
                        break;
                    case 7:
                        SayTo(master, player, "And $n, you shall be the hand that guides us all. Speak with me for a moment before you join Aysa at the Singing Pools to the east.", 27794);
                        break;
                }
            }
        }
    };
public:
    HuoTempleController() : CreatureScript("npc_huo_temple_turnin_controller") { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new ControllerAI(creature); }
};

class HuoArrivalPlayers : public PlayerScript
{
    std::unordered_map<uint64, uint32> timers;
public:
    HuoArrivalPlayers() : PlayerScript("player_huo_temple_arrival") { }
    void OnLogout(Player* player) OVERRIDE { timers.erase(player->GetGUID()); }
    void OnUpdate(Player* player, uint32 diff) OVERRIDE
    {
        if (player->GetMapId() != 860)
        {
            timers.erase(player->GetGUID());
            return;
        }
        uint32& timer = timers[player->GetGUID()];
        if (timer > diff) { timer -= diff; return; }
        timer = 1000;
        if (player->GetQuestStatus(QuestId) == QUEST_STATUS_NONE)
        {
            std::list<TempSummon*> followers;
            player->GetSummons(followers, FollowerEntry);
            for (TempSummon* follower : followers)
                follower->DespawnOrUnsummon();
            player->RemoveAurasDueToSpell(SummonSpell);
            player->RemoveAurasDueToSpell(BlessingSpell);
            return;
        }
        // Retry when Huo catches up, and when logging in already inside the
        // Temple. Crossing the entrance trigger is no longer the only chance.
        TryArrival(player);
    }
};
}

void AddSC_huo_temple_arrival()
{
    new HuoArrivalTrigger();
    new HuoArrivalPlayers();
    new HuoTempleCompanion();
    new HuoTempleController();
}
