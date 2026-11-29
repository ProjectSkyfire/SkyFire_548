/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "CombatAI.h"
#include "Player.h"
#include "TemporarySummon.h"
#include "ObjectAccessor.h"
#include "CreatureTextMgr.h"
#include "MoveSplineInit.h"
#include "Map.h"
#include "Chat.h"

namespace EyeSpy
{
    uint32 Quest(Player const* player) { return player->GetTeam() == ALLIANCE ? 28244 : 27955; }
    bool Active(Player const* player)
    {
        return player && player->IsAlive() && player->GetQuestStatus(Quest(player)) == QUEST_STATUS_INCOMPLETE;
    }
    Creature* Controller(Player const* player)
    {
        for (TempSummon* summon : player->GetSummons())
            if (summon->IsInWorld() && summon->GetEntry() == 47273 && summon->AI()->GetData(1)) return summon;
        return nullptr;
    }
    Player* Owner(Creature* actor)
    {
        TempSummon* summon = actor->ToTempSummon();
        // Keep cleanup possible if the viewer changes maps during the scene.
        if (summon && IS_PLAYER_GUID(summon->GetSummonerGUID())) return ObjectAccessor::FindPlayer(summon->GetSummonerGUID());
        Unit* owner = summon ? summon->GetSummoner() : nullptr;
        if (owner && owner->ToPlayer()) return owner->ToPlayer();
        Creature* parent = owner ? owner->ToCreature() : nullptr;
        TempSummon* controller = parent ? parent->ToTempSummon() : nullptr;
        return controller && IS_PLAYER_GUID(controller->GetSummonerGUID()) ? ObjectAccessor::FindPlayer(controller->GetSummonerGUID()) : nullptr;
    }
    bool Personal(Creature const* actor)
    {
        TempSummon const* summon = actor->ToTempSummon();
        return summon && (GUID_ENPART(summon->GetSummonerGUID()) == 47273 ||
            (actor->GetEntry() == 47380 && IS_PLAYER_GUID(summon->GetSummonerGUID())));
    }
    bool Start(Player* player, Creature* eye)
    {
        if (!Active(player) || player->GetMapId() != 0 || player->GetZoneId() != 4922 || player->IsInCombat() ||
            player->IsFlying() || player->GetVehicleBase() || player->GetTransport() || player->GetUInt64Value(PLAYER_FIELD_FARSIGHT_OBJECT) ||
            player->HasUnitState(UNIT_STATE_ROOT) || player->HasAura(88267) || Controller(player) || !eye->IsPhased(player) ||
            !eye->IsWithinDistInMap(player, INTERACTION_DISTANCE) || !eye->IsWithinLOSInMap(player)) return false;
        if ((eye->GetEntry() == 48116) != (player->GetTeam() == ALLIANCE)) return false;
        return player->SummonCreature(47273, player->GetPositionX(), player->GetPositionY(), player->GetPositionZ(),
            player->GetOrientation(), TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 180000) != nullptr;
    }
}

class npc_eye_spy_eye : public CreatureScript
{
public:
    npc_eye_spy_eye() : CreatureScript("npc_eye_spy_eye") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { me->SetReactState(REACT_PASSIVE); }
        void OnSpellClick(Unit* unit, bool& result) OVERRIDE { result = EyeSpy::Start(unit ? unit->ToPlayer() : nullptr, me); }
    };
    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus(); player->CLOSE_GOSSIP_MENU();
        EyeSpy::Start(player, creature); return true;
    }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_eye_spy_actor : public CreatureScript
{
public:
    npc_eye_spy_actor() : CreatureScript("npc_eye_spy_actor") { }
    struct AI : public CombatAI
    {
        AI(Creature* creature) : CombatAI(creature)
        { if (me->GetEntry() != 45838 && me->GetEntry() != 46404) me->SetReactState(REACT_PASSIVE); }
                bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            if (EyeSpy::Personal(me)) return EyeSpy::Owner(me) == player;
            return (me->GetEntry() != 45838 && me->GetEntry() != 46404) || !EyeSpy::Controller(player);
        }
        void IsSummonedBy(Unit* /*summoner*/) OVERRIDE
        {
            if (!EyeSpy::Personal(me)) return;
            me->SetReactState(REACT_PASSIVE); me->setFaction(35);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_NOT_SELECTABLE);
            me->SetUInt32Value(UNIT_FIELD_NPC_FLAGS, 0);
            me->setActive(true);
            if (me->GetEntry() == 47262 || me->GetEntry() == 46404)
            { me->SetCanFly(true); me->SetDisableGravity(true); me->SetAnimTier(ANIM_TIER_FLY); }
        }
        bool CanAIAttack(Unit const* target) const OVERRIDE { return !EyeSpy::Personal(me) && CombatAI::CanAIAttack(target); }
        void UpdateAI(uint32 diff) OVERRIDE { if (!EyeSpy::Personal(me)) CombatAI::UpdateAI(diff); }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_eye_spy_scene : public CreatureScript
{
public:
    npc_eye_spy_scene() : CreatureScript("npc_eye_spy_scene") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature), summons(me) { }
        SummonList summons;
        uint64 camera = 0, chogall = 0, servant = 0;
        uint32 stage = 0, timer = 2000, elapsed = 0;
        bool finished = false, rootApplied = false, viewApplied = false, faded = false;
        uint32 GetData(uint32 type) const OVERRIDE { return type == 1 && !finished ? 1 : 0; }
        Creature* Actor(uint64 guid) const { return ObjectAccessor::GetCreature(*me, guid); }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return EyeSpy::Owner(me) == player; }
        void JustSummoned(Creature* summon) OVERRIDE { summons.Summon(summon); }
        Creature* Spawn(uint32 entry, float x, float y, float z, float facing)
        {
            return me->SummonCreature(entry, x, y, z, facing, TempSummonType::TEMPSUMMON_MANUAL_DESPAWN);
        }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player = summoner ? summoner->ToPlayer() : nullptr;
            if (!EyeSpy::Active(player)) { me->DespawnOrUnsummon(1); return; }
            me->setActive(true); me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_NOT_SELECTABLE);
            // These floor positions and the camera-to-actor sightlines were checked against the temple collision mesh.
            Creature* view = Spawn(47262, -5096.1298f, -4653.3365f, 363.1400f, 5.1662f);
            if (view) camera = view->GetGUID();
            Creature* cho = Spawn(47257, -5086.9240f, -4672.2112f, 357.4740f, 2.0246f);
            if (cho) chogall = cho->GetGUID();
            Creature* attendant = Spawn(47259, -5097.4890f, -4655.1120f, 356.3250f, 5.1662f);
            if (attendant) servant = attendant->GetGUID();
            if (!view || !cho || !attendant) { Finish(false); return; }
            attendant->CastSpell(attendant, 88237, true);
            player->SetControlled(true, UNIT_STATE_ROOT); rootApplied = true;
            player->SetSeer(view); player->UpdateVisibilityOf(view);
            player->SetViewpoint(view, true);
            if (player->GetViewpoint() != view) { player->SetSeer(player); Finish(false); return; }
            viewApplied = true; player->SetSeer(view); player->UpdateObjectVisibility();
        }
        uint32 Say(uint64 speaker, uint8 group)
        {
            Player* player = EyeSpy::Owner(me);
            Creature* actor = Actor(speaker);
            return player && actor ? std::max(1000u, sCreatureTextMgr->SendChat(actor, group, player, ChatMsg::CHAT_MSG_MONSTER_WHISPER)) + 500 : 1000;
        }
        void WalkToEye()
        {
            if (Creature* attendant = Actor(servant))
            {
                Movement::MoveSplineInit walk(attendant);
                walk.Path().push_back(G3D::Vector3(attendant->GetPositionX(), attendant->GetPositionY(), attendant->GetPositionZ()));
                walk.Path().push_back(G3D::Vector3(-5095.3192f, -4661.8420f, 356.4090f));
                walk.Path().push_back(G3D::Vector3(-5092.6890f, -4667.2347f, 356.3840f));
                walk.SetWalk(true); walk.SetVelocity(2.5f); walk.Launch();
            }
        }
        void Finish(bool credit)
        {
            if (finished) return;
            finished = true;
            Player* player = EyeSpy::Owner(me);
            if (player)
            {
                if (viewApplied && player->GetUInt64Value(PLAYER_FIELD_FARSIGHT_OBJECT) == camera)
                {
                    if (Creature* view = Actor(camera)) player->SetViewpoint(view, false);
                    else { player->SetUInt64Value(PLAYER_FIELD_FARSIGHT_OBJECT, 0); player->SetSeer(player); }
                }
                if (rootApplied) player->SetControlled(false, UNIT_STATE_ROOT);
                if (faded) player->RemoveAurasDueToSpell(88267);
                player->UpdateObjectVisibility();
                if (credit && EyeSpy::Active(player))
                {
                    player->KilledMonsterCredit(47252);
                    if (Creature* voice = player->SummonCreature(47380, player->GetPositionX(), player->GetPositionY(), player->GetPositionZ(),
                        0, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 5000))
                    {
                        player->UpdateVisibilityOf(voice);
                        sCreatureTextMgr->SendChat(voice, 0, player, ChatMsg::CHAT_MSG_MONSTER_WHISPER);
                    }
                }
            }
            summons.DespawnAll(); me->DespawnOrUnsummon(1);
        }
        void DoAction(int32 /*action*/) OVERRIDE { Finish(false); }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (finished) return;
            Player* player = EyeSpy::Owner(me);
            Creature* view = Actor(camera);
            elapsed += diff;
            if (!EyeSpy::Active(player) || !view || player->IsInCombat() || !me->IsWithinDistInMap(player, 12.0f) || elapsed > 165000)
            { Finish(false); return; }
            // Normal farsight cancellation skips the scene, as the original early-exit spells did.
            if (viewApplied && elapsed > 2500 && (player->GetViewpoint() != view || player->m_seer != view))
            { Finish(player->GetViewpoint() == view); return; }
            if (timer > diff) { timer -= diff; return; }
            timer = 1000;
            switch (stage++)
            {
                case 0: timer = Say(servant, player->GetTeam() == ALLIANCE ? 0 : 1); break;
                case 1: timer = Say(chogall, 0); break;
                case 2: timer = Say(chogall, player->GetTeam() == ALLIANCE ? 1 : 2); break;
                case 3: timer = Say(servant, 2); break;
                case 4: WalkToEye(); timer = Say(chogall, 3); break;
                case 5:
                    if (Creature* attendant = Actor(servant)) attendant->RemoveAurasDueToSpell(88237);
                    if (!Spawn(47261, -5091.3739f, -4669.9311f, 358.8740f, 0)) { Finish(false); return; }
                    timer = Say(chogall, 4); break;
                case 6:
                    if (Creature* cho = Actor(chogall)) { cho->SetFacingToObject(view); cho->CastSpell(cho, 88252, true); }
                    timer = Say(chogall, 5); break;
                case 7:
                {
                    Say(chogall, 6);
                    Movement::MoveSplineInit exit(view);
                    exit.MoveTo(-5105.3356f, -4634.4618f, 363.1400f, false);
                    exit.SetFly(); exit.SetWalk(false); exit.SetVelocity(8.0f);
                    timer = std::max(3000u, uint32(exit.Launch())); break;
                }
                case 8: player->CastSpell(player, 88267, true); faded = true; timer = 750; break;
                case 9:
                {
                    // The cut to the outdoor army keeps the viewer's character at the original eye.
                    view->NearTeleportTo(-4465.0f, -4580.0f, 245.0f, 2.172f);
                    Creature* giant = Spawn(47260, -4515.10f, -4507.0f, 213.5f, 3.9f);
                    if (!giant || !Spawn(45838, -4460.3599f, -4510.0898f, 201.8950f, 4.5f)) { Finish(false); return; }
                    Position const drakes[] =
                    {
                        {-4401.78f,-4338.60f,400.943f,2.2f}, {-4659.72f,-4342.06f,413.805f,2.2f},
                        {-4288.36f,-4314.80f,438.387f,2.2f}
                    };
                    for (Position const& position : drakes)
                    {
                        Creature* drake = Spawn(46404, position.GetPositionX(), position.GetPositionY(), position.GetPositionZ(), position.GetOrientation());
                        if (!drake) { Finish(false); return; }
                        Movement::MoveSplineInit fly(drake);
                        fly.MoveTo(position.GetPositionX() - 35.0f, position.GetPositionY() + 20.0f, position.GetPositionZ() + 5.0f, false);
                        fly.SetFly(); fly.SetWalk(false); fly.SetVelocity(6.0f); fly.Launch();
                    }
                    timer = 750; break;
                }
                case 10:
                {
                    if (faded) player->RemoveAurasDueToSpell(88267); faded = false; player->UpdateObjectVisibility();
                    Movement::MoveSplineInit panorama(view);
                    panorama.Path().push_back(G3D::Vector3(-4465.0f,-4580.0f,245.0f));
                    panorama.Path().push_back(G3D::Vector3(-4510.0f,-4540.0f,280.0f));
                    panorama.Path().push_back(G3D::Vector3(-4570.0f,-4510.0f,325.0f));
                    panorama.SetFly(); panorama.SetSmooth(); panorama.SetWalk(false); panorama.SetVelocity(12.0f);
                    timer = std::max(14000u, uint32(panorama.Launch()) + 1000); break;
                }
                default: Finish(true); break;
            }
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class player_eye_spy_cleanup : public PlayerScript
{
public:
    player_eye_spy_cleanup() : PlayerScript("player_eye_spy_cleanup") { }
    void OnLogout(Player* player) OVERRIDE
    {
        if (Creature* scene = EyeSpy::Controller(player)) scene->AI()->DoAction(0);
    }
};

void AddSC_twilight_highlands_vision()
{
    new npc_eye_spy_eye();
    new npc_eye_spy_actor();
    new npc_eye_spy_scene();
    new player_eye_spy_cleanup();
}
