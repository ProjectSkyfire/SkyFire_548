/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "CombatAI.h"
#include "Player.h"
#include "QuestDef.h"
#include "TemporarySummon.h"
#include "ObjectAccessor.h"
#include "Vehicle.h"
#include "MoveSplineInit.h"
#include "MoveSpline.h"
#include "SpellScript.h"
#include "CreatureTextMgr.h"

namespace TwilightDragons
{
    Position const Circle={-2668.39f,-3212.46f,178.954f,0.0f};
    Position const Calen={-4144.29f,-3603.65f,213.87f,0.0f};
    Position const Forest={-4609.03f,-5550.81f,76.39f,0.0f};
    Player* Owner(Creature* actor)
    {
        TempSummon* summon=actor->ToTempSummon();
        return summon && IS_PLAYER_GUID(summon->GetSummonerGUID()) ? ObjectAccessor::FindPlayer(summon->GetSummonerGUID()) : nullptr;
    }
    bool Active(Player const* player,uint32 quest)
    {
        return player && player->IsInWorld() && player->IsAlive() && player->GetMapId()==0 &&
            player->GetZoneId()==4922 && player->GetQuestStatus(quest)==QUEST_STATUS_INCOMPLETE;
    }
    Creature* Mount(Player const* player)
    {
        for (TempSummon* summon:player->GetSummons())
            if (summon->IsInWorld() && (summon->GetEntry()==49914 || summon->GetEntry()==47711) && summon->AI()->GetData(99)) return summon;
        return nullptr;
    }
    Creature* Scene(Player const* player)
    {
        for (TempSummon* summon:player->GetSummons())
            if (summon->IsInWorld() && summon->GetEntry()==51186 && summon->AI()->GetData(99)) return summon;
        return nullptr;
    }
    bool StartScene(Player* player,uint32 mode)
    {
        if (!player || !player->IsInWorld() || !player->IsAlive() || player->GetMapId()!=0 || player->GetZoneId()!=4922 ||
            Scene(player) || player->IsInCombat() || player->GetVehicleBase() || player->IsFlying() ||
            player->HasUnitState(UNIT_STATE_ROOT) || player->GetUInt64Value(PLAYER_FIELD_FARSIGHT_OBJECT) || player->m_seer!=player) return false;
        if (Creature* scene=player->SummonCreature(51186,*player,TempSummonType::TEMPSUMMON_TIMED_DESPAWN,245000))
        { scene->AI()->SetData(1,mode);return true; }
        return false;
    }
    bool Launch(Player* player,Creature* giver,uint32 quest)
    {
        if (!Active(player,quest) || Mount(player) || player->IsInCombat() || player->GetVehicleBase() ||
            player->GetTransport() || player->IsFlying() || !giver->IsWithinDistInMap(player,INTERACTION_DISTANCE) ||
            !giver->IsPhased(player) || !giver->IsWithinLOSInMap(player)) return false;
        return player->SummonCreature(quest==28758 ? 49914 : 47711,*player,TempSummonType::TEMPSUMMON_TIMED_DESPAWN,1200000)!=nullptr;
    }
}

class npc_twilight_dragon_mount : public CreatureScript
{
public:
    npc_twilight_dragon_mount() : CreatureScript("npc_twilight_dragon_mount") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        uint32 quest=0,stage=0,age=0,check=1000;bool finished=false,boarded=false;
        uint32 GetData(uint32 id) const OVERRIDE { return id==99 && quest && !finished; }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return TwilightDragons::Owner(me)==player; }
        void Cleanup(bool arrive)
        {
            if (finished) return;finished=true;
            if (Player* player=TwilightDragons::Owner(me))
            {
                if (player->GetVehicleBase()==me)
                {
                    player->SetClientControl(me,1);player->ExitVehicle();player->SetClientControl(player,1);
                    if (player->IsInWorld() && player->IsAlive() && player->GetMapId()==0)
                    {
                        Position const& safe=arrive ? (quest==28171 ? TwilightDragons::Forest : TwilightDragons::Calen) :
                            (quest==28171 ? TwilightDragons::Calen : TwilightDragons::Circle);
                        player->TeleportTo(0,safe.GetPositionX(),safe.GetPositionY(),safe.GetPositionZ(),safe.GetOrientation());
                    }
                }
            }
            me->DespawnOrUnsummon(1);
        }
        void DoAction(int32 /*action*/) OVERRIDE { Cleanup(false); }
        void Unsummoned() OVERRIDE { Cleanup(false); }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player=summoner ? summoner->ToPlayer() : nullptr;quest=me->GetEntry()==49914 ? 28758 : 28171;
            if (!TwilightDragons::Active(player,quest)) { me->DespawnOrUnsummon(1);quest=0;return; }
            me->setActive(true);me->SetReactState(REACT_PASSIVE);me->setFaction(35);
            me->SetUInt32Value(UNIT_FIELD_NPC_FLAGS,0);me->SetFlag(UNIT_FIELD_FLAGS,UNIT_FLAG_IMMUNE_TO_PC);
            me->RemoveFlag(UNIT_FIELD_FLAGS,UNIT_FLAG_IMMUNE_TO_NPC|UNIT_FLAG_NON_ATTACKABLE|UNIT_FLAG_NOT_SELECTABLE);
            me->SetCanFly(true);me->SetDisableGravity(true);me->SetWalk(false);
        }
        void Fly(std::initializer_list<G3D::Vector3> points)
        {
            Movement::MoveSplineInit move(me);for (G3D::Vector3 const& point:points) move.Path().push_back(point);
            move.SetFly();move.SetSmooth();move.SetVelocity(32.0f);move.Launch();
        }
        void PassengerBoarded(Unit* passenger,int8 /*seat*/,bool apply) OVERRIDE
        {
            if (passenger!=TwilightDragons::Owner(me)) return;
            boarded=apply;
            if (apply) passenger->ToPlayer()->SetClientControl(me,0);
            else if (!finished)
            {
                // Leaving a scripted flight must not strand the character in the air.
                Player* player=passenger->ToPlayer();player->SetClientControl(player,1);
                Position const& safe=quest==28171 ? TwilightDragons::Calen : TwilightDragons::Circle;
                if (player->IsInWorld() && player->IsAlive() && player->GetMapId()==0)
                    player->TeleportTo(0,safe.GetPositionX(),safe.GetPositionY(),safe.GetPositionZ(),safe.GetOrientation());
                Cleanup(false);
            }
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (finished || !quest) return;age+=diff;
            if (check>diff) { check-=diff;return; }check=1000;
            Player* player=TwilightDragons::Owner(me);
            if (!player || !player->IsInWorld() || !player->IsAlive() || player->GetMapId()!=me->GetMapId() ||
                player->GetZoneId()!=4922 || age>1190000 ||
                (player->GetQuestStatus(quest)!=QUEST_STATUS_INCOMPLETE && player->GetQuestStatus(quest)!=QUEST_STATUS_COMPLETE)) { Cleanup(false);return; }
            if (!stage)
            {
                player->EnterVehicle(me,0);
                if (player->GetVehicleBase()!=me) { Cleanup(false);return; }
                if (quest==28758)
                    Fly({G3D::Vector3(-2700,-3210,400),G3D::Vector3(-3100,-3300,750),G3D::Vector3(-3550,-3400,750),G3D::Vector3(-3890,-3480,640)});
                else
                    Fly({G3D::Vector3(-4140,-3600,350),G3D::Vector3(-4250,-4050,550),G3D::Vector3(-4480,-4600,500),G3D::Vector3(-4670,-5200,220),G3D::Vector3(-4609,-5550,90)});
                stage=1;return;
            }
            if (!boarded || player->GetVehicleBase()!=me) { Cleanup(false);return; }
            if (stage==1 && me->movespline->Finalized())
            {
                if (quest==28171)
                {
                    if (me->GetExactDist(-4609.0f,-5550.0f,90.0f)>10.0f) { Cleanup(false);return; }
                    player->KilledMonsterCredit(47605);Cleanup(true);return;
                }
                stage=2;player->SetClientControl(me,1);
                me->MonsterWhisper("Use Fireblast to weaken the shadowdrakes, Finishing Strike to bring them down, and Lifebinder's Boon to recover.",player,true);
            }
            if (quest==28758 && stage==2)
            {
                if (player->GetQuestStatus(28758)==QUEST_STATUS_COMPLETE)
                {
                    player->SetClientControl(me,0);me->AttackStop();me->CombatStop(true);
                    Fly({G3D::Vector3(-4000,-3500,700),G3D::Vector3(-4140,-3590,400),G3D::Vector3(-4144.29f,-3603.65f,220.0f)});stage=3;
                }
                else if (me->GetPositionX()<-4350 || me->GetPositionX()>-3500 || me->GetPositionY()<-3950 || me->GetPositionY()>-3100 || me->GetPositionZ()<450 || me->GetPositionZ()>900)
                {
                    player->SetClientControl(me,0);me->MonsterWhisper("The shadowdrakes are above Grim Batol. Stay with the battle!",player,true);
                    Fly({G3D::Vector3(-3890,-3480,640)});stage=1;
                }
            }
            else if (stage==3 && me->movespline->Finalized())
            {
                    if (me->GetExactDist(-4144.29f,-3603.65f,220.0f)<=10.0f) { Cleanup(true);TwilightDragons::StartScene(player,1); }
                    else Cleanup(false);
            }
        }
        void JustDied(Unit* /*killer*/) OVERRIDE { Cleanup(false); }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_twilight_dragon_launcher : public CreatureScript
{
public:
    npc_twilight_dragon_launcher() : CreatureScript("npc_twilight_dragon_launcher") { }
    bool OnQuestReward(Player* player,Creature* /*creature*/,Quest const* quest,uint32 /*option*/) OVERRIDE
    {
        if (quest->GetQuestId()==28712) TwilightDragons::StartScene(player,0);return false;
    }
    bool OnQuestAccept(Player* player,Creature* creature,Quest const* quest) OVERRIDE
    {
        if (quest->GetQuestId()==28171) TwilightDragons::Launch(player,creature,28171);return false;
    }
    bool OnGossipHello(Player* player,Creature* creature) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus();player->PrepareQuestMenu(creature->GetGUID());player->PlayerTalkClass->GetGossipMenu().SetMenuId(28758);
        if (creature->GetEntry()==49910 && TwilightDragons::Active(player,28758))
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT,"Join the battle above Grim Batol.",GOSSIP_SENDER_MAIN,GOSSIP_ACTION_INFO_DEF+1);
        if (creature->GetEntry()==47605 && TwilightDragons::Active(player,28171))
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT,"I am ready to join the assault.",GOSSIP_SENDER_MAIN,GOSSIP_ACTION_INFO_DEF+2);
        if (creature->GetEntry()==49417 && player->GetQuestRewardStatus(28712))
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT,"Let me witness the Dragon Queen's challenge again.",GOSSIP_SENDER_MAIN,GOSSIP_ACTION_INFO_DEF+3);
        if (creature->GetEntry()==47605 && player->GetQuestStatus(28758)==QUEST_STATUS_COMPLETE)
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT,"Let me witness the Dragon Queen's escape again.",GOSSIP_SENDER_MAIN,GOSSIP_ACTION_INFO_DEF+4);
        player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature),creature->GetGUID());return true;
    }
    bool OnGossipSelect(Player* player,Creature* creature,uint32 sender,uint32 action) OVERRIDE
    {
        if (sender!=GOSSIP_SENDER_MAIN || player->PlayerTalkClass->GetGossipMenu().GetMenuId()!=28758) return true;
        player->CLOSE_GOSSIP_MENU();
        if (action==GOSSIP_ACTION_INFO_DEF+1 && creature->GetEntry()==49910) TwilightDragons::Launch(player,creature,28758);
        if (action==GOSSIP_ACTION_INFO_DEF+2 && creature->GetEntry()==47605) TwilightDragons::Launch(player,creature,28171);
        if (action==GOSSIP_ACTION_INFO_DEF+3 && creature->GetEntry()==49417 && player->GetQuestRewardStatus(28712) && creature->IsWithinDistInMap(player,INTERACTION_DISTANCE)) TwilightDragons::StartScene(player,0);
        if (action==GOSSIP_ACTION_INFO_DEF+4 && creature->GetEntry()==47605 && player->GetQuestStatus(28758)==QUEST_STATUS_COMPLETE && creature->IsWithinDistInMap(player,INTERACTION_DISTANCE)) TwilightDragons::StartScene(player,1);
        return true;
    }
};

class npc_twilight_dragon_scene_actor : public CreatureScript
{
public:
    npc_twilight_dragon_scene_actor() : CreatureScript("npc_twilight_dragon_scene_actor") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            TempSummon* summon=me->ToTempSummon();
            if (!summon || GUID_ENPART(summon->GetSummonerGUID())!=51186) return true;
            Creature* root=ObjectAccessor::GetCreature(*me,summon->GetSummonerGUID());
            return root && TwilightDragons::Owner(root)==player;
        }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            if (!summoner || summoner->GetEntry()!=51186) return;
            me->setActive(true);me->SetReactState(REACT_PASSIVE);me->SetUInt32Value(UNIT_FIELD_NPC_FLAGS,0);
            me->SetFlag(UNIT_FIELD_FLAGS,UNIT_FLAG_IMMUNE_TO_PC|UNIT_FLAG_IMMUNE_TO_NPC|UNIT_FLAG_NON_ATTACKABLE|UNIT_FLAG_NOT_SELECTABLE);
        }
        void UpdateAI(uint32 /*diff*/) OVERRIDE { }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_twilight_dragon_scene : public CreatureScript
{
public:
    npc_twilight_dragon_scene() : CreatureScript("npc_twilight_dragon_scene") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature), summons(me) { }
        SummonList summons;uint64 alex=0,calen=0,deathwing=0;
        uint32 mode=0,step=0,timer=1000,age=0;bool finished=false,view=false,rooted=false;
        uint32 GetData(uint32 id) const OVERRIDE { return id==99 && !finished; }
        void SetData(uint32 /*id*/,uint32 value) OVERRIDE { mode=value; }
        bool CanBeSeenBy(Player const* player) const OVERRIDE { return TwilightDragons::Owner(me)==player; }
        void JustSummoned(Creature* actor) OVERRIDE { summons.Summon(actor); }
        void Cleanup()
        {
            if (finished) return;finished=true;
            if (Player* player=TwilightDragons::Owner(me))
            {
                if (view && player->GetUInt64Value(PLAYER_FIELD_FARSIGHT_OBJECT)==me->GetGUID())
                { player->SetViewpoint(me,false);player->SetSeer(player);player->UpdateObjectVisibility(); }
                if (rooted) player->SetControlled(false,UNIT_STATE_ROOT);
            }
            summons.DespawnAll();me->DespawnOrUnsummon(1);
        }
        void DoAction(int32 /*action*/) OVERRIDE { Cleanup(); }
        void Unsummoned() OVERRIDE { Cleanup(); }
        void IsSummonedBy(Unit* /*summoner*/) OVERRIDE
        {
            me->setActive(true);me->SetDisplayId(11686);me->SetReactState(REACT_PASSIVE);me->SetCanFly(true);me->SetDisableGravity(true);
            me->SetFlag(UNIT_FIELD_FLAGS,UNIT_FLAG_NON_ATTACKABLE|UNIT_FLAG_NOT_SELECTABLE|UNIT_FLAG_IMMUNE_TO_PC|UNIT_FLAG_IMMUNE_TO_NPC);
        }
        Creature* Actor(uint32 entry,Position const& point)
        {
            return me->SummonCreature(entry,point,TempSummonType::TEMPSUMMON_MANUAL_DESPAWN);
        }
        uint32 Say(uint64 guid,uint8 group)
        {
            Creature* actor=guid==me->GetGUID()?me:ObjectAccessor::GetCreature(*me,guid);Player* player=TwilightDragons::Owner(me);
            return actor && player ? std::max(uint32(2000),sCreatureTextMgr->SendChat(actor,group,player,ChatMsg::CHAT_MSG_MONSTER_WHISPER))+750 : 2000;
        }
        void Initialize(Player* player)
        {
            // Scene staging is reconstructed; voice lines and actor displays use client-era data.
            Position a=mode ? Position{-4160,-3580,214,3.0f} : Position{-2740,-3186,180,4.7f};
            Position c=mode ? Position{-4146,-3583,214,3.0f} : Position{-2700,-3183,179,3.0f};
            Position d=mode ? Position{-4180,-3470,290,4.7f} : Position{-2760,-3090,240,4.7f};
            Creature* actor=Actor(mode?51171:51354,a);if (!actor) { Cleanup();return; }alex=actor->GetGUID();
            actor->SetDisplayId(27569);if (mode) actor->SetStandState(UNIT_STAND_STATE_DEAD);
            actor=Actor(mode?51159:51356,c);if (!actor) { Cleanup();return; }calen=actor->GetGUID();actor->CastSpell(actor,92178,true);
            actor=Actor(mode?49820:51355,d);if (!actor) { Cleanup();return; }deathwing=actor->GetGUID();
            actor->SetCanFly(true);actor->SetDisableGravity(true);actor->SetVisible(!mode);
            Position camera=mode ? Position{-4110,-3615,235,2.4f} : Position{-2715,-3235,197,1.9f};
            me->NearTeleportTo(camera.GetPositionX(),camera.GetPositionY(),camera.GetPositionZ(),camera.GetOrientation());
            player->SetControlled(true,UNIT_STATE_ROOT);rooted=true;player->SetSeer(me);player->UpdateVisibilityOf(me);player->SetViewpoint(me,true);
            if (player->GetViewpoint()!=me) { player->SetSeer(player);Cleanup();return; }
            view=true;player->SetSeer(me);player->UpdateObjectVisibility();step=1;
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (finished) return;age+=diff;Player* player=TwilightDragons::Owner(me);
            if (!player || !player->IsInWorld() || !player->IsAlive() || player->GetMapId()!=me->GetMapId() ||
                player->GetZoneId()!=4922 || player->IsInCombat() || age>240000 ||
                (view && (player->GetViewpoint()!=me || player->m_seer!=me))) { Cleanup();return; }
            if (timer>diff) { timer-=diff;return; }
            if (!step) { Initialize(player);timer=1000;return; }
            if (!mode)
            {
                struct Line { uint8 speaker,group; };
                static Line const lines[]={{0,0},{1,0},{0,1},{1,1},{2,0},{0,2},{2,1},{0,3},{2,5}};
                if (step<=sizeof(lines)/sizeof(Line))
                {
                    if (step==5)
                        if (Creature* queen=ObjectAccessor::GetCreature(*me,alex)) { queen->SetDisplayId(28227);queen->SetCanFly(true);queen->SetDisableGravity(true); }
                    Line const& line=lines[step-1];timer=Say(line.speaker==0?alex:line.speaker==1?calen:deathwing,line.group);++step;return;
                }
                if (step==10)
                {
                    if (Creature* queen=ObjectAccessor::GetCreature(*me,alex)) queen->GetMotionMaster()->MovePoint(1,-2760,-3090,300,false);
                    if (Creature* enemy=ObjectAccessor::GetCreature(*me,deathwing)) { enemy->CastSpell(enemy,94341,true);enemy->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK_UNARMED); }
                    timer=8000;++step;return;
                }
            }
            else
            {
                struct Line { uint8 speaker,group; };
                static Line const lines[]={{1,0},{3,1},{1,1},{3,0},{3,2},{1,2},{3,3},{1,3},{1,4},{0,0},{2,1}};
                if (step<=sizeof(lines)/sizeof(Line))
                {
                    if (step==6) if (Creature* enemy=ObjectAccessor::GetCreature(*me,deathwing)) enemy->SetVisible(true);
                    if (step==9) if (Creature* son=ObjectAccessor::GetCreature(*me,calen))
                    { son->RemoveAurasDueToSpell(92178);son->SetCanFly(true);son->SetDisableGravity(true);son->GetMotionMaster()->MovePoint(1,-4165,-3520,260,false); }
                    Line const& line=lines[step-1];timer=Say(line.speaker==0?alex:line.speaker==1?calen:line.speaker==2?deathwing:me->GetGUID(),line.group);++step;return;
                }
            }
            Cleanup();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class spell_twilight_vanguard_attack : public SpellScriptLoader
{
public:
    spell_twilight_vanguard_attack() : SpellScriptLoader("spell_twilight_vanguard_attack") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        SpellCastResult Check()
        {
            Creature* mount=GetCaster()->ToCreature();Player* player=mount ? TwilightDragons::Owner(mount) : nullptr;
            Unit* target=GetExplTargetUnit();
            if (!mount || mount->GetEntry()!=49914 || !TwilightDragons::Active(player,28758) || player->GetVehicleBase()!=mount)
                return SpellCastResult::SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;
            if (GetSpellInfo()->Id==92916)
                return !target || target==mount || target->GetEntry()==49914 ? SpellCastResult::SPELL_CAST_OK : SpellCastResult::SPELL_FAILED_BAD_TARGETS;
            if (!target || target->GetEntry()!=49873 || !target->IsAlive() || !mount->IsPhased(target) || !mount->IsWithinLOSInMap(target)) return SpellCastResult::SPELL_FAILED_BAD_TARGETS;
            if (GetSpellInfo()->Id==92918 && target->GetHealthPct()>35.1f) return SpellCastResult::SPELL_FAILED_TARGET_AURASTATE;
            return SpellCastResult::SPELL_CAST_OK;
        }
        void Damage()
        {
            // Keep the vehicle sequence as a weakening blast followed by a finishing dive.
            // Generic creature spell-level scaling does not apply to controlled vehicles.
            if (GetSpellInfo()->Id==92915 && GetHitUnit()) SetHitDamage(GetHitUnit()->CountPctFromMaxHealth(65)+1);
        }
        void Register() OVERRIDE { OnCheckCast+=SpellCheckCastFn(Script::Check);OnHit+=SpellHitFn(Script::Damage); }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class npc_twilight_shadowdrake : public CreatureScript
{
public:
    npc_twilight_shadowdrake() : CreatureScript("npc_twilight_shadowdrake") { }
    struct AI : public CombatAI
    {
        AI(Creature* creature) : CombatAI(creature) { }
        bool patrolling=false;
        void Reset() OVERRIDE { CombatAI::Reset();patrolling=false;me->SetCanFly(true);me->SetDisableGravity(true);me->SetReactState(REACT_DEFENSIVE); }
        bool CanAIAttack(Unit const* target) const OVERRIDE
        {
            Unit const* base=target && target->GetVehicleBase() ? target->GetVehicleBase() : target;
            Creature const* mount=base ? base->ToCreature() : nullptr;
            return mount && mount->GetEntry()==49914 && TwilightDragons::Active(TwilightDragons::Owner(const_cast<Creature*>(mount)),28758);
        }
        void EnterCombat(Unit* target) OVERRIDE
        {
            if (target && target->GetVehicleBase()) AttackStart(target->GetVehicleBase());
        }
        void DamageTaken(Unit* attacker,uint32& damage) OVERRIDE
        {
            Creature* mount=attacker ? attacker->ToCreature() : nullptr;
            if (!mount || mount->GetEntry()!=49914 || !TwilightDragons::Active(TwilightDragons::Owner(mount),28758)) damage=0;
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (me->IsInCombat()) { patrolling=false;CombatAI::UpdateAI(diff);return; }
            if (!patrolling)
            {
                Position const& home=me->GetHomePosition();Movement::MoveSplineInit move(me);
                for (uint32 i=0;i<12;++i)
                {
                    float angle=i*float(M_PI)/6.0f;
                    move.Path().push_back(G3D::Vector3(home.GetPositionX()+15.0f*std::cos(angle),home.GetPositionY()+15.0f*std::sin(angle),home.GetPositionZ()));
                }
                move.SetFly();move.SetSmooth();move.SetCyclic();move.SetVelocity(7.0f);move.Launch();patrolling=true;
            }
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class player_twilight_dragon_cleanup : public PlayerScript
{
public:
    player_twilight_dragon_cleanup() : PlayerScript("player_twilight_dragon_cleanup") { }
    void OnLogout(Player* player) OVERRIDE
    {
        if (Creature* mount=TwilightDragons::Mount(player)) mount->AI()->DoAction(0);
        if (Creature* scene=TwilightDragons::Scene(player)) scene->AI()->DoAction(0);
    }
};

void AddSC_twilight_highlands_dragons()
{
    new npc_twilight_dragon_mount();new npc_twilight_dragon_launcher();new spell_twilight_vanguard_attack();new player_twilight_dragon_cleanup();
    new npc_twilight_shadowdrake();
    new npc_twilight_dragon_scene();new npc_twilight_dragon_scene_actor();
}
