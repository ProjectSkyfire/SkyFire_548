/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "Player.h"
#include "QuestDef.h"
#include "WorldSession.h"
#include "TemporarySummon.h"
#include "ObjectAccessor.h"
#include "Vehicle.h"
#include "MoveSplineInit.h"
#include "MoveSpline.h"
#include "Chat.h"
#include "Log.h"
#include "BalloonSceneRules.h"
#include <unordered_map>
#include <vector>

namespace
{
using namespace WanderingIsle;
Position const Launch={915.559f,4563.6665f,231.23793f,2.29809f};
std::unordered_map<uint64,uint64> rides;
bool Eligible(Player const* p)
{
    QuestStatus s=p->GetQuestStatus(BalloonQuest);
    return (s==QUEST_STATUS_INCOMPLETE || s==QUEST_STATUS_COMPLETE) && !p->GetQuestRewardStatus(BalloonQuest);
}
Player* Owner(Creature* c)
{
    TempSummon* s=c->ToTempSummon();return s ? ObjectAccessor::GetPlayer(*c,s->GetSummonerGUID()) : nullptr;
}
Creature* Ride(Player const* p)
{
    auto i=rides.find(p->GetGUID());return i==rides.end() ? nullptr : ObjectAccessor::GetCreature(*p,i->second);
}
void Speak(Creature* c,Player* p,char const* words,uint32 sound,bool yell=false)
{
    std::string text=words;
    for (char const* token : {"$n","$p"})
        for (std::size_t pos=0;(pos=text.find(token,pos))!=std::string::npos;pos+=p->GetName().size()) text.replace(pos,2,p->GetName());
    WorldPacket packet;ChatHandler::BuildChatPacket(packet,yell ? ChatMsg::CHAT_MSG_MONSTER_YELL : ChatMsg::CHAT_MSG_MONSTER_SAY,Language::LANG_UNIVERSAL,c,p,text);
    p->SendDirectMessage(&packet);if (sound) p->SendPlaySound(sound,true);
}
void StartFor(Player* p)
{
    if (!p || !p->IsAlive() || p->GetMapId()!=860 || !Eligible(p) || p->IsInCombat() || p->GetVehicle() || Ride(p) || p->GetDistance(Launch)>25.0f) return;
    p->CastSpell(p,105002,true);
}

class BalloonVehicle : public CreatureScript
{
    struct AI : ScriptedAI
    {
        explicit AI(Creature* c) : ScriptedAI(c) { }
        uint64 owner=0,voice=0,head=0;
        uint32 setupTime=0,check=0,elapsed=0,leg=0,line=0,seatedTime=0,visual=0;
        bool prepared=false,boarded=false,started=false,ending=false,abort=false,emerged=false;
        std::vector<uint64> actors;
        bool CanBeSeenBy(Player const* p) const OVERRIDE
        {
            TempSummon* s=me->ToTempSummon();return s && s->GetSummonerGUID()==p->GetGUID();
        }
        void AttackStart(Unit*) OVERRIDE { }
        void EnterEvadeMode() OVERRIDE { }
        uint64 GetGUID(int32 type=0) const OVERRIDE { return type==1 ? head : voice; }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* p=summoner ? summoner->ToPlayer() : nullptr;
            if (!p || !Eligible(p) || Ride(p)) { abort=true;return; }
            owner=p->GetGUID();rides[owner]=me->GetGUID();
            me->SetReactState(REACT_PASSIVE);me->GetMotionMaster()->Clear();me->GetMotionMaster()->MoveIdle();
            me->SetCanFly(true);me->SetDisableGravity(true);me->setActive(true);
            me->NearTeleportTo(Launch.GetPositionX(),Launch.GetPositionY(),Launch.GetPositionZ(),Launch.GetOrientation());
            p->UpdateObjectVisibility();
        }
        Creature* Spawn(Player* p,uint32 entry,Position const& pos)
        {
            Creature* c=p->SummonCreature(entry,pos,TempSummonType::TEMPSUMMON_TIMED_DESPAWN,300000);
            if (c) { actors.push_back(c->GetGUID());c->SetReactState(REACT_PASSIVE); }
            return c;
        }
        Creature* Passenger(int8 seat) const
        {
            Unit* u=me->GetVehicleKit() ? me->GetVehicleKit()->GetPassenger(seat) : nullptr;return u ? u->ToCreature() : nullptr;
        }
        void GetPassengerEnterPosition(Unit*,int8 seat,Position& pos) OVERRIDE
        {
            // Model attachment offsets and yaw in the original 18019 transport splines.
            if (seat==BalloonPlayerSeat) pos.Relocate(0.9945f,1.377f,0.1451f);
            else if (seat==BalloonAysaSeat) pos.Relocate(-1.0055f,1.377f,0.1451f);
            else if (seat==BalloonJiSeat) pos.Relocate(-0.3055f,0.577f,0.1451f);
        }
        void FacePassenger(Unit* passenger,float angle)
        {
            Movement::MoveSplineInit init(passenger);
            init.DisableTransportPathTransformations();
            Position const& pos=passenger->m_movementInfo.transport.pos;
            init.MoveTo(pos.GetPositionX(),pos.GetPositionY(),pos.GetPositionZ(),false,true);
            init.SetFacing(angle);init.Launch();
        }
        bool CrewReady() const
        {
            return Passenger(BalloonAysaSeat) && Passenger(BalloonAysaSeat)->GetEntry()==56661 &&
                Passenger(BalloonJiSeat) && Passenger(BalloonJiSeat)->GetEntry()==56660 && Passenger(3) && Passenger(4);
        }
        void Prepare(Player* p)
        {
            prepared=true;
            Creature* aysa=nullptr;
            for (TempSummon* s : p->GetSummons()) if (s && s->GetEntry()==56661 && s->IsInWorld() && s->IsAlive()) { aysa=s;actors.push_back(s->GetGUID());break; }
            if (!aysa) aysa=Spawn(p,56661,Launch);
            Creature* ji=Spawn(p,56660,Launch);Creature* air=Spawn(p,65476,Launch);Creature* fire=Spawn(p,65477,Launch);
            Creature* dafeng=Spawn(p,65102,Launch);Creature* huo=Spawn(p,65107,Launch);
            Position voicePos={865.222f,4986.84f,243.328f,0.0f};
            Creature* v=Spawn(p,56676,voicePos);if (v) { voice=v->GetGUID();v->setActive(true); }
            Position turtle={868.356f,4631.19f,-114.549f,1.6057f};
            Creature* h=Spawn(p,57769,turtle);
            if (h)
            {
                head=h->GetGUID();h->setActive(true);h->SetCanFly(true);h->SetDisableGravity(true);
                // Native 18019 head: client infinite-AOI and untargetable flags.
                // This model's visible surface is far from its below-water origin.
                h->SetFlag(UNIT_FIELD_FLAGS2,0x44000000);
            }
            if (!aysa || !ji || !air || !fire || !dafeng || !huo || !v || !h || !air->GetVehicleKit() || !fire->GetVehicleKit()) { abort=true;return; }
            aysa->EnterVehicle(me,BalloonAysaSeat);ji->EnterVehicle(me,BalloonJiSeat);
            air->EnterVehicle(me,3);fire->EnterVehicle(me,4);dafeng->EnterVehicle(air,0);huo->EnterVehicle(fire,0);
            p->EnterVehicle(me,BalloonPlayerSeat);
        }
        void PassengerBoarded(Unit* passenger,int8 seat,bool apply) OVERRIDE
        {
            if (!passenger || passenger->GetGUID()!=owner || seat!=BalloonPlayerSeat || ending) return;
            if (!apply) { abort=true;return; }
            Player* p=passenger->ToPlayer();if (!p || !Eligible(p)) { abort=true;return; }
            boarded=true;seatedTime=0;p->KilledMonsterCredit(BalloonBoardCredit);
        }
        void Cleanup(bool success)
        {
            if (ending) return;ending=true;me->StopMoving();me->setActive(false);
            if (Player* p=ObjectAccessor::GetPlayer(*me,owner))
            {
                if (p->GetVehicleBase()==me)
                {
                    p->ExitVehicle();
                    // Apply after the exit has restored gravity and removed the seat root.
                    // Retail uses the real parachute, not only a reduced-fall-damage aura.
                    if (p->IsAlive()) p->CastSpell(p,45472,true);
                    p->SetFallInformation(0,p->GetPositionZ());
                }
                p->RemoveAurasDueToSpell(105002);p->RemoveAurasDueToSpell(114888);p->RemoveAurasDueToSpell(114885);
                if (!success && p->IsAlive() && p->GetMapId()==860)
                {
                    Position const& pos=Launch;
                    p->NearTeleportTo(pos.GetPositionX(),pos.GetPositionY(),pos.GetPositionZ(),pos.GetOrientation());
                    p->SetFallInformation(0,pos.GetPositionZ());
                }
            }
            auto i=rides.find(owner);if (i!=rides.end() && i->second==me->GetGUID()) rides.erase(i);
            for (auto i=actors.rbegin();i!=actors.rend();++i)
                if (Creature* c=ObjectAccessor::GetCreature(*me,*i)) { c->setActive(false);c->DespawnOrUnsummon(); }
            if (Player* p=ObjectAccessor::GetPlayer(*me,owner)) p->UpdateObjectVisibility();
            me->DespawnOrUnsummon(1000);
        }
        void FlyLeg(uint32 index,Player* p)
        {
            BalloonLeg const& route=BalloonLegs[index];Movement::MoveSplineInit init(me);
            init.Path().push_back(G3D::Vector3(me->GetPositionX(),me->GetPositionY(),me->GetPositionZ()));
            for (uint32 i=route.offset;i<route.offset+route.count;++i) init.Path().push_back(G3D::Vector3(BalloonRoute[i].x,BalloonRoute[i].y,BalloonRoute[i].z));
            init.SetFly();init.SetSmooth();init.SetUncompressed();init.OmitInitialPointInPacket();init.SetWalk(false);init.SetDuration(route.duration);
            if (init.Launch()<=0) { abort=true;return; }
            if (BalloonCanDiscover(Eligible(p),p->IsAlive(),p->GetVehicleBase()==me,index)) p->KilledMonsterCredit(BalloonPainCredit);
            SF_LOG_INFO("scripts","Balloon scene: flight segment %u started (%u ms).",index,route.duration);
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (ending) return;
            Player* p=ObjectAccessor::GetPlayer(*me,owner);
            if (abort || !p || !p->IsAlive() || !Eligible(p) || p->GetMap()!=me->GetMap()) { Cleanup(false);return; }
            bool aboard=p->GetVehicleBase()==me && me->GetVehicleKit() && me->GetVehicleKit()->GetPassenger(BalloonPlayerSeat)==p;
            if (!started)
            {
                setupTime+=diff;
                if (!prepared && setupTime>=500) Prepare(p);
                if (boarded && aboard) seatedTime+=diff;
                if (BalloonCanStart(Eligible(p),p->IsAlive(),aboard,CrewReady()) && seatedTime>=1500)
                {
                    FacePassenger(p,float(M_PI/2));
                    FacePassenger(Passenger(BalloonAysaSeat),float(M_PI/2));
                    FacePassenger(Passenger(BalloonJiSeat),float(M_PI/2));
                    started=true;elapsed=0;leg=0;FlyLeg(0,p);
                    SF_LOG_INFO("scripts","Balloon scene: owner in cinematic seat 0; Aysa in seat 1; Ji in seat 2.");
                }
                else if (setupTime>=12000) Cleanup(false);
                return;
            }
            if (!aboard) { Cleanup(false);return; }
            elapsed+=diff;
            if (leg<3 && elapsed>=BalloonLegs[leg+1].at) { ++leg;FlyLeg(leg,p); }
            if (!emerged && elapsed>=44569)
            {
                emerged=true;p->CastSpell(p,114888,true);
            }
            // Client spell visuals drive this giant model's actual poses. Generic
            // creature emotes put the head in a different pose from the retail scene.
            static uint32 const visualTimes[]={57081,70684,84334,98000,119684,141384};
            static uint32 const visualSpells[]={114898,106759,118571,118571,118572,118571};
            while (visual<6 && elapsed>=visualTimes[visual]) p->CastSpell(p,visualSpells[visual++],true);
            while (line<sizeof(BalloonLines)/sizeof(BalloonLine) && elapsed>=BalloonLines[line].at)
            {
                BalloonLine const& speech=BalloonLines[line++];
                Creature* speaker=speech.entry==56660 ? Passenger(BalloonJiSeat) : speech.entry==56661 ? Passenger(BalloonAysaSeat) : ObjectAccessor::GetCreature(*me,voice);
                if (!speaker) { abort=true;break; }
                Speak(speaker,p,speech.text,speech.sound,speech.yell);
            }
            if (leg==3 && elapsed>=BalloonFinishTime && me->movespline->Finalized() && line==sizeof(BalloonLines)/sizeof(BalloonLine)) Cleanup(true);
        }
    };
public:
    BalloonVehicle() : CreatureScript("npc_balloon_scene_vehicle") { }
    CreatureAI* GetAI(Creature* c) const OVERRIDE { return new AI(c); }
};

class BalloonActor : public CreatureScript
{
    struct AI : ScriptedAI
    {
        explicit AI(Creature* c) : ScriptedAI(c) { }
        uint32 timer=3000;
        bool CanBeSeenBy(Player const* p) const OVERRIDE
        {
            if (TempSummon* s=me->ToTempSummon()) return s->GetSummonerGUID()==p->GetGUID();
            return !Ride(p);
        }
        void IsSummonedBy(Unit*) OVERRIDE { me->SetReactState(REACT_PASSIVE);me->GetMotionMaster()->Clear();me->GetMotionMaster()->MoveIdle(); }
        void EnterEvadeMode() OVERRIDE { me->CombatStop(true); }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!me->ToTempSummon()) return;
            if (timer>diff) { timer-=diff;return; } timer=1000;
            Player* p=Owner(me);if (!p || !Eligible(p) || !Ride(p)) { me->setActive(false);me->DespawnOrUnsummon(); }
        }
    };
public:
    BalloonActor() : CreatureScript("npc_balloon_scene_actor") { }
    CreatureAI* GetAI(Creature* c) const OVERRIDE { return new AI(c); }
};

class Platform : public CreatureScript
{
    struct AI : ScriptedAI
    {
        explicit AI(Creature* c) : ScriptedAI(c) { }
        bool CanBeSeenBy(Player const* p) const OVERRIDE { return !Ride(p); }
        void OnSpellClick(Unit* clicker,bool& result) OVERRIDE
        {
            Player* p=clicker ? clicker->ToPlayer() : nullptr;result=p && Eligible(p) && p->IsAlive() && me->IsWithinDistInMap(p,8.0f);
            if (result) StartFor(p);
        }
    };
public:
    Platform() : CreatureScript("npc_balloon_scene_platform") { }
    CreatureAI* GetAI(Creature* c) const OVERRIDE { return new AI(c); }
};

class Giver : public CreatureScript
{
    struct AI : ScriptedAI
    {
        explicit AI(Creature* c) : ScriptedAI(c) { }
        bool CanBeSeenBy(Player const* p) const OVERRIDE { return !Ride(p); }
    };
public:
    Giver() : CreatureScript("npc_balloon_scene_giver") { }
    CreatureAI* GetAI(Creature* c) const OVERRIDE { return new AI(c); }
    bool OnQuestAccept(Player* p,Creature* c,Quest const* q) OVERRIDE
    {
        if (q->GetQuestId()==BalloonQuest) { Speak(c,p,"Hop in.",0);StartFor(p); }
        return true;
    }
};

class SummonResponse : public SpellScriptLoader
{
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        void Suppress(SpellEffIndex i) { PreventHitDefaultEffect(i); }
        void ForcePlayer(SpellEffIndex i) { PreventHitDefaultEffect(i);StartFor(GetHitPlayer()); }
        void Register() OVERRIDE
        {
            OnEffectLaunch+=SpellEffectFn(Script::Suppress,EFFECT_0,SpellEffects(160));
            OnEffectLaunchTarget+=SpellEffectFn(Script::ForcePlayer,EFFECT_0,SpellEffects(160));
        }
    };
public:
    SummonResponse() : SpellScriptLoader("spell_balloon_owner_summon") { }
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class ShenVisual : public SpellScriptLoader
{
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        void Select(WorldObject*& target,bool head)
        {
            Player* p=GetCaster()->ToPlayer();Creature* ride=p ? Ride(p) : nullptr;
            target=ride ? ObjectAccessor::GetCreature(*ride,ride->AI()->GetGUID(head ? 1 : 0)) : nullptr;
        }
        void First(WorldObject*& target) { Select(target,GetSpellInfo()->Id==114888); }
        void Second(WorldObject*& target) { Select(target,true); }
        void Register() OVERRIDE
        {
            OnObjectTargetSelect+=SpellObjectTargetSelectFn(Script::First,EFFECT_0,TARGET_UNIT_NEARBY_ENTRY);
            if (m_scriptSpellId!=114888 && m_scriptSpellId!=106759)
                OnObjectTargetSelect+=SpellObjectTargetSelectFn(Script::Second,EFFECT_1,TARGET_UNIT_NEARBY_ENTRY);
        }
    };
public:
    ShenVisual() : SpellScriptLoader("spell_balloon_shen_visual") { }
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class BalloonPlayers : public PlayerScript
{
    std::unordered_map<uint64,uint32> timers;
public:
    BalloonPlayers() : PlayerScript("player_balloon_scene_recovery") { }
    void OnLogout(Player* p) OVERRIDE { timers.erase(p->GetGUID()); }
    void OnUpdate(Player* p,uint32 diff) OVERRIDE
    {
        if (p->GetMapId()!=860) return;
        uint32& timer=timers[p->GetGUID()];if (timer>diff) { timer-=diff;return; } timer=1000;
        if (!Ride(p) && p->HasAura(105002)) p->RemoveAurasDueToSpell(105002);
    }
};
}

void AddSC_shen_zin_su_balloon()
{
    new BalloonVehicle();new BalloonActor();new Platform();new Giver();new SummonResponse();new ShenVisual();new BalloonPlayers();
}
