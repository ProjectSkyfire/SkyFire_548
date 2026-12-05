/*
* This file is part of Project SkyFire https://www.projectskyfire.org. 
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "Player.h"
#include "ObjectAccessor.h"
#include "SpellScript.h"
#include "Group.h"
#include "Log.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include "Pet.h"
#include "QuestDef.h"
#include "MoveSplineInit.h"
#include <map>
#include <mutex>
#include <set>
#include <cmath>
#include <vector>
#include <list>

#define BOXTEXT "Are you sure you want to give this hobo money?"

#define GOSSIP_TRANSIENT1 "Did you see who killed the Furlbrows?"
#define GOSSIP_TRANSIENT2 "Maybe a couple copper will loosen your tongue. Now tell, did you see who killed the Furlbrows?"

#define TALK1 "Listen, $g. I don't want any trouble. ok ? I didn't see who murdered 'em, but I sure heard it! lot of yelling. Human voices... you dig? Now get out of here before I change my mind about beating you up and takin' your shoes."
#define TALK2 "I didn't see who killed 'em, $g, but i got a whiff. Smelled rich, kinda like you. Damn shame too. Furlbrows were a fixture around here. Nice people. always willin' to share a meal or a patch of dirt."
#define TALK3 "Who killed the Furlbrows? I'll tell you who killed the Furlbrows: KING VARIAN WRYNN. THAT'S WHO! And he's killin' the rest of us too. One bum at a time. The only thing I can tell you is that I saw some gnolls leavin' the place a few hours before the law arrived."
#define TALK4 "Between you, me, and the tree, murlocs killed the Furlbrows. Yep. saw 'em with my own two eyes. Think they'd been casin' the joint for days. maybe months. They left in a hurry once they got wind of \"Johnny Law\" and the idiot brigade over there..."

#define TALKAGGRO0 "You'll get nothing out of me!"
#define TALKAGGRO1 "You rich punks are all the same!"
#define TALKAGGRO2 "Maybe i can sell your liver for some gold."
#define TALKAGGRO3 "You got no business here, lout! Beat it!"

#define TALKOOC1 "I miss being robed by the Defias. At least they'd leave you a little something to eat from time to time."
#define TALKOOC2 "Looks like we'll be eating shoe leather for dinner again."

#define RAGAMUFFINTEXT "Does she have boots? Get'em!"

namespace WestfallFeeding
{
    uint32 const Quest = 26271;
    uint32 const Stew = 42617;
    uint32 const FullBelly = 79451;
    uint32 const Sleep = 78677;
    uint32 const FeedPoint = 262710;
    uint32 const ReturnPoint = 262711;

    // Each citizen reserves one bowl until the sequence finishes. Full Belly
    // is the shared cooldown, including when two players place food together.
    class Citizen
    {
    public:
        explicit Citizen(Creature* creature) : me(creature), state(Idle), stew(0), timer(0),
            timeout(0), stand(UNIT_STAND_STATE_STAND), sleeping(false), walking(false) { }
        bool Busy() const { return state != Idle; }

        void Begin(uint64 guid)
        {
            Creature* food = ObjectAccessor::GetCreature(*me, guid);
            if (Busy() || !me->IsAlive() || me->IsInCombat() || me->HasAura(FullBelly) || !food ||
                food->GetEntry() != Stew || !food->IsSummon() || !me->IsWithinDistInMap(food, 8.0f) ||
                !me->IsPhased(food) || !me->IsWithinLOSInMap(food))
                return;
            Player* player = food->ToTempSummon()->GetSummoner() ? food->ToTempSummon()->GetSummoner()->ToPlayer() : nullptr;
            if (!player || me->IsHostileTo(player))
                return;
            stew = guid;
            origin = *me;
            stand = me->getStandState();
            sleeping = me->HasAura(Sleep);
            walking = me->HasUnitMovementFlag(MOVEMENTFLAG_WALKING);
            me->RemoveAurasDueToSpell(Sleep);
            me->SetStandState(UNIT_STAND_STATE_STAND);
            me->GetMotionMaster()->MoveIdle();
            state = Waiting;
            timer = 2000;
            timeout = 20000;
        }

        void Reset()
        {
            if (!Busy())
                return;
            state = Idle;
            stew = 0;
            if (me->IsAlive() && !me->IsInCombat())
            {
                me->SetWalk(walking);
                me->SetStandState(stand);
                if (sleeping)
                    me->CastSpell(me, Sleep, true);
                me->GetMotionMaster()->Initialize();
            }
        }

        void MovementInform(uint32 type, uint32 point)
        {
            if (type != POINT_MOTION_TYPE || !Busy())
                return;
            if (point == ReturnPoint && state == Returning)
            {
                Reset();
                return;
            }
            if (point != FeedPoint || state != Approaching)
                return;
            Creature* food = ObjectAccessor::GetCreature(*me, stew);
            if (!food || !food->IsSummon() || !me->IsWithinDistInMap(food, 2.5f) || me->HasAura(FullBelly))
            {
                Return();
                return;
            }
            me->CastSpell(me, FullBelly, true);
            if (!me->HasAura(FullBelly))
            {
                Return();
                return;
            }
            if (Unit* summoner = food->ToTempSummon()->GetSummoner())
                if (Player* player = summoner->ToPlayer())
                {
                    if (player->IsAlive() && player->GetQuestStatus(Quest) == QUEST_STATUS_INCOMPLETE &&
                        me->IsWithinDistInMap(player, 40.0f) && me->IsPhased(player))
                        player->KilledMonsterCredit(Stew);
                    if (roll_chance_i(50))
                        me->AI()->Talk(100, player);
                }
            state = Eating;
            timer = 5500;
            timeout = 20000;
        }

        bool Update(uint32 diff)
        {
            if (!Busy())
                return false;
            if (!me->IsAlive() || me->IsInCombat())
            {
                Reset();
                return false;
            }
            if (timeout <= diff)
            {
                Reset();
                return false;
            }
            timeout -= diff;
            if (state == Waiting || state == Approaching)
            {
                Creature* food = ObjectAccessor::GetCreature(*me, stew);
                if (!food)
                {
                    Return();
                    return true;
                }
                if (state == Waiting)
                {
                    if (timer > diff)
                        timer -= diff;
                    else
                    {
                        float x, y, z;
                        food->GetContactPoint(me, x, y, z, 0.2f);
                        state = Approaching;
                        me->SetWalk(true);
                        me->GetMotionMaster()->MovePoint(FeedPoint, x, y, z);
                    }
                }
            }
            else if (state == Eating)
            {
                if (timer > diff)
                    timer -= diff;
                else
                    Return();
            }
            return Busy();
        }

    private:
        void Return()
        {
            state = Returning;
            timeout = 20000;
            me->GetMotionMaster()->MovePoint(ReturnPoint, origin);
        }
        enum State { Idle, Waiting, Approaching, Eating, Returning };
        Creature* me;
        State state;
        uint64 stew;
        uint32 timer, timeout;
        uint8 stand;
        bool sleeping, walking;
        Position origin;
    };
}


class npc_transient : public CreatureScript
{
public:
    npc_transient() : CreatureScript("npc_transient") { }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus();
        player->CLOSE_GOSSIP_MENU();
        npc_transientAI* ai = CAST_AI(npc_transientAI, creature->AI());
        // A previously opened menu is not proof the quest or citizen is still eligible.
        if (sender != GOSSIP_SENDER_MAIN ||
            (action != GOSSIP_ACTION_INFO_DEF + 1 && action != GOSSIP_ACTION_INFO_DEF + 2) ||
            !ai->CanGiveClue(player))
            return true;

        // Script-handled gossip bypasses Player::OnGossipSelect's BoxMoney charge.
        // Validate before charging, and charge once regardless of the citizen's response.
        if (action == GOSSIP_ACTION_INFO_DEF + 2)
        {
            if (!player->HasEnoughMoney(uint64(2)))
            {
                player->SendBuyFailed(BuyResult::BUY_ERR_NOT_ENOUGHT_MONEY, creature->GetGUID(), 0);
                return true;
            }
            player->ModifyMoney(-2);
        }
        if (urand(0, 1))
        {
            creature->setFaction(14);
            ai->AttackStart(player);
        }
        else
            ai->GiveClueCredit(player);
        return true;
    }

    bool OnGossipHello(Player* player, Creature* creature) OVERRIDE
    {
        player->PlayerTalkClass->ClearMenus();
        if (CAST_AI(npc_transientAI, creature->AI())->CanGiveClue(player))
        {
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_TRANSIENT1, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
            player->PlayerTalkClass->GetGossipMenu().AddMenuItem(11635, GOSSIP_ICON_CHAT, GOSSIP_TRANSIENT2, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 2, BOXTEXT, 2, false);
        }
        player->SEND_GOSSIP_MENU(16250, creature->GetGUID());
        return true;
    }

    struct npc_transientAI : public ScriptedAI
    {
        npc_transientAI(Creature* creature) : ScriptedAI(creature), feeding(creature)
        {
            cooldown = 0;
            talkCooldown = 0;
        }

        void SetGUID(uint64 guid, int32 id) OVERRIDE
        {
            if (id == WestfallFeeding::Quest) feeding.Begin(guid);
        }

        void MovementInform(uint32 type, uint32 point) OVERRIDE
        {
            feeding.MovementInform(type, point);
        }

        bool CanGiveClue(Player* player) const
        {
            return player && player->IsAlive() && !player->IsInCombat() && me->IsAlive() &&
                !me->IsInCombat() && !me->IsHostileTo(player) && !cooldown && !feeding.Busy() &&
                me->HasFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP) &&
                player->GetQuestStatus(26209) == QUEST_STATUS_INCOMPLETE;
        }

        void GiveClueCredit(Player* player)
        {
            if (!CanGiveClue(player))
                return;
            if (player->GetQuestObjectiveCounter(265754) < 1)
            {
                me->MonsterSay(TALK1, Language::LANG_COMMON, me);
                player->KilledMonsterCredit(42414);
                cooldown = 60000;
                me->RemoveFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                return;
            }
            if (player->GetQuestObjectiveCounter(265755) < 1)
            {
                me->MonsterSay(TALK2, Language::LANG_COMMON, me);
                player->KilledMonsterCredit(42415);
                cooldown = 60000;
                me->RemoveFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                return;
            }
            if (player->GetQuestObjectiveCounter(265756) < 1)
            {
                me->MonsterSay(TALK3, Language::LANG_COMMON, me);
                player->KilledMonsterCredit(42416);
                cooldown = 60000;
                me->RemoveFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                return;
            }
            if (player->GetQuestObjectiveCounter(265757) < 1)
            {
                me->MonsterSay(TALK4, Language::LANG_COMMON, me);
                player->KilledMonsterCredit(42417);
                cooldown = 60000;
                me->RemoveFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                return;
            }
        }

        void Reset() OVERRIDE
        {
            feeding.Reset();
            cooldown = 0;
            talkCooldown = urand(60000, 120000);
            me->setFaction(7);
            me->SetFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
        }

        void JustRespawned() OVERRIDE
        {
            Reset();
        }

        void EnterCombat(Unit* /*who*/) OVERRIDE
        {
            switch (urand(0, 3))
            {
                case 0:
                {
                    me->MonsterSay(TALKAGGRO0, Language::LANG_COMMON, me);
                    break;
                }
                case 1:
                {
                    me->MonsterSay(TALKAGGRO1, Language::LANG_COMMON, me);
                    break;
                }
                case 2:
                {
                    me->MonsterSay(TALKAGGRO2, Language::LANG_COMMON, me);
                    break;
                }
                case 3:
                {
                    me->MonsterSay(TALKAGGRO3, Language::LANG_COMMON, me);
                    break;
                }
                default:
                    break;
            }
        }

        void JustDied(Unit* /*killer*/) OVERRIDE
        {
            float x = 0.0f, y = 0.0f;
            GetPositionWithDistInOrientation(me, 5.0f, me->GetOrientation() + (M_PI / 2), x, y);
            if (Creature* rm1 = me->SummonCreature(42413, x, y, 30.0f, M_PI / 2, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 5000))
            {
                rm1->SetSpeed(MOVE_RUN, 0.5f);
                rm1->GetMotionMaster()->MoveFollow(me, 0.0f, M_PI / 2);

                if (me->getGender() == GENDER_FEMALE)
                    rm1->MonsterSay(RAGAMUFFINTEXT, Language::LANG_COMMON, me);
            }

            x = 0.0f, y = 0.0f;
            GetPositionWithDistInOrientation(me, 5.0f, me->GetOrientation() + M_PI, x, y);
            if (Creature* rm2 = me->SummonCreature(42413, x, y, 30.0f, M_PI, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 5000))
            {
                rm2->SetSpeed(MOVE_RUN, 0.5f);
                rm2->GetMotionMaster()->MoveFollow(me, 0.0f, M_PI);
            }

            x = 0.0f, y = 0.0f;
            GetPositionWithDistInOrientation(me, 5.0f, me->GetOrientation() + (3*M_PI) / 2, x, y);
            if (Creature* rm3 = me->SummonCreature(42413, x, y, 30.0f, (3 * M_PI) / 2, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 5000))
            {
                rm3->SetSpeed(MOVE_RUN, 0.5f);
                rm3->GetMotionMaster()->MoveFollow(me, 0.0f, (3 * M_PI) / 2);
            }

            x = 0.0f, y = 0.0f;
            GetPositionWithDistInOrientation(me, 5.0f, me->GetOrientation() + M_PI * 2, x, y);
            if (Creature* rm4 = me->SummonCreature(42413, x, y, 30.0f, M_PI * 2, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 5000))
            {
                rm4->SetSpeed(MOVE_RUN, 0.5f);
                rm4->GetMotionMaster()->MoveFollow(me, 0.0f, M_PI * 2);
            }
        }

        void MoveInLineOfSight(Unit* who) OVERRIDE
        {
            if (feeding.Busy()) return;
            Player* const player = who->ToPlayer();
            if (!player)
                return;

            if (player->GetQuestStatus(26209) != QUEST_STATUS_INCOMPLETE || talkCooldown)
                return;

            if (me->GetEntry() == 42386)
            {
                if ((std::rand() % 2 + 1) == 2)
                {
                    me->MonsterSay(TALKOOC1, Language::LANG_COMMON, me);
                }
                else
                {
                    me->MonsterSay(TALKOOC2, Language::LANG_COMMON, me);
                }
            }

            talkCooldown = urand(60000, 120000);

        }
        
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (feeding.Update(diff)) return;
            if (cooldown)
            {
                if (cooldown <= diff)
                {
                    Reset();
                    cooldown = 0;
                }
                else
                    cooldown -= diff;
            }

            if (talkCooldown)
            {
                if (talkCooldown <= diff)
                {
                    talkCooldown = 0;
                }
                else
                    talkCooldown -= diff;
            }

            if (me->getFaction() == 14)
                DoMeleeAttackIfReady();
        }
    private:
        WestfallFeeding::Citizen feeding;
        uint32 cooldown;
        uint32 talkCooldown;
    };

    CreatureAI* GetAI(Creature* creature) const OVERRIDE
    {
        return new npc_transientAI(creature);
    }
};


namespace LivinTheLife
{
    uint32 const Quest = 26228;
    uint32 const House = 42500;
    uint32 const Glubtok = 42492;
    uint32 const Figure = 42515;
}

// The house owns the actors and the passenger owns the credit. Never resolve a
// nearby actor: several players may be listening to separate scenes at once.
class npc_two_shoed_lous_old_house : public CreatureScript
{
public:
    npc_two_shoed_lous_old_house() : CreatureScript("npc_two_shoed_lous_old_house") { }

    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature), summons(creature), owner(0), glubtok(0), figure(0),
            timer(0), elapsed(0), step(0), started(false), finished(false) { }

        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player = summoner->ToPlayer();
            if (!player || player->GetQuestStatus(LivinTheLife::Quest) != QUEST_STATUS_INCOMPLETE)
            {
                Finish();
                return;
            }
            owner = player->GetGUID();
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            me->SetControlled(true, UNIT_STATE_ROOT);
        }

        void JustSummoned(Creature* summon) OVERRIDE
        {
            summons.Summon(summon);
            summon->SetReactState(REACT_PASSIVE);
            summon->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE |
                UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        }

        void Finish()
        {
            if (finished)
                return;
            finished = true;
            summons.DespawnAll();
            if (Player* player = ObjectAccessor::GetPlayer(*me, owner))
                if (player->GetVehicleBase() == me)
                    player->ExitVehicle();
            me->DespawnOrUnsummon(1);
        }

        void PassengerBoarded(Unit* passenger, int8 /*seat*/, bool apply) OVERRIDE
        {
            if (finished)
                return;
            if (!apply)
            {
                if (passenger->GetGUID() == owner)
                    Finish();
                return;
            }
            if (passenger->GetGUID() != owner)
            {
                passenger->ExitVehicle();
                return;
            }
            if (started)
                return;
            started = true;
            Creature* ogre = me->SummonCreature(LivinTheLife::Glubtok, -9846.5f, 1395.5f, 37.5534f, 0.483282f,
                TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 120000);
            Creature* shadow = me->SummonCreature(LivinTheLife::Figure, -9825.17f, 1409.41f, 36.654f, 3.75447f,
                TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 120000);
            if (!ogre || !shadow)
            {
                Finish();
                return;
            }
            glubtok = ogre->GetGUID();
            figure = shadow->GetGUID();
            ogre->CastSpell(ogre, 64446, true);
            shadow->CastSpell(shadow, 79192, true);
            shadow->SetWalk(true);
            shadow->GetMotionMaster()->MovePoint(0, -9841.677f, 1400.042f, 37.129f);
            timer = 8000;
        }

        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (finished)
                return;
            elapsed += diff;
            Player* player = ObjectAccessor::GetPlayer(*me, owner);
            if (!player || !player->IsAlive() || player->GetQuestStatus(LivinTheLife::Quest) != QUEST_STATUS_INCOMPLETE ||
                elapsed >= 120000 || (!started && elapsed >= 5000) || (started && player->GetVehicleBase() != me))
            {
                Finish();
                return;
            }
            if (!started)
                return;
            Creature* ogre = ObjectAccessor::GetCreature(*me, glubtok);
            Creature* shadow = ObjectAccessor::GetCreature(*me, figure);
            if (!ogre || !shadow || !ogre->IsAlive() || !shadow->IsAlive())
            {
                Finish();
                return;
            }
            if (timer > diff)
            {
                timer -= diff;
                return;
            }
            // Dialogue groups and timing follow the original encounter. Credit
            // is an exploration event, not a kill or a forced quest completion.
            switch (step++)
            {
                case 0: ogre->AI()->Talk(0, player); timer = 5000; break;
                case 1: shadow->AI()->Talk(0, player); timer = 8500; break;
                case 2: ogre->AI()->Talk(1, player); timer = 4000; break;
                case 3: shadow->AI()->Talk(1, player); timer = 6500; break;
                case 4: shadow->AI()->Talk(2, player); timer = 6500; break;
                case 5: ogre->AI()->Talk(2, player); timer = 4000; break;
                case 6: shadow->AI()->Talk(3, player); timer = 7000; break;
                case 7: ogre->AI()->Talk(3, player); timer = 7000; break;
                case 8: ogre->AI()->Talk(4, player); timer = 6000; break;
                case 9: shadow->AI()->Talk(4, player); timer = 6000; break;
                case 10: shadow->AI()->Talk(5, player); timer = 6000; break;
                default:
                    player->AreaExploredOrEventHappens(LivinTheLife::Quest);
                    Finish();
                    break;
            }
        }

    private:
        SummonList summons;
        uint64 owner, glubtok, figure;
        uint32 timer, elapsed;
        uint8 step;
        bool started, finished;
    };

    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class spell_two_shoed_lous_old_house : public SpellScriptLoader
{
public:
    spell_two_shoed_lous_old_house() : SpellScriptLoader("spell_two_shoed_lous_old_house") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        SpellCastResult Check()
        {
            Player* player = GetCaster()->ToPlayer();
            if (!player || player->GetQuestStatus(LivinTheLife::Quest) != QUEST_STATUS_INCOMPLETE)
                return SpellCastResult::SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;
            if (player->GetVehicleBase())
                return SpellCastResult::SPELL_FAILED_ALREADY_HAVE_SUMMON;
            return SpellCastResult::SPELL_CAST_OK;
        }
        void Register() OVERRIDE { OnCheckCast += SpellCheckCastFn(Script::Check); }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};


namespace LousPartingThoughts
{
    uint32 const Quest = 26232;
    uint32 const Thug = 42387;
    uint32 const Trigger = 42562;
    int32 const Abort = 1;

    Position const Positions[4] =
    {
        { -9859.36f, 1332.42f, 41.9859f, 2.49582f },
        { -9862.52f, 1332.08f, 41.9859f, 0.855211f },
        { -9863.49f, 1335.49f, 41.9859f, 5.63741f },
        { -9860.43f, 1335.46f, 41.9859f, 4.11898f }
    };
}

class npc_lous_parting_thoughts_thug : public CreatureScript
{
public:
    npc_lous_parting_thoughts_thug() : CreatureScript("npc_lous_parting_thoughts_thug") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature), hostile(false) { }
        bool hostile;
        void Reset() OVERRIDE
        {
            // Players in this quest chain carry 78284 (quest invisibility 1).
            // Detect its channel instead of stripping the player's phase aura.
            if (!me->HasAura(79229))
                me->CastSpell(me, 79229, true);
        }
        void DoAction(int32 action) OVERRIDE { if (action == 2) hostile = true; }
        void EnterEvadeMode() OVERRIDE
        {
            // The controller owns encounter cancellation. One actor losing
            // its target must not delete the other three combatants.
            ScriptedAI::EnterEvadeMode();
            if (hostile)
            {
                me->setFaction(14);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            }
        }
        void UpdateAI(uint32 /*diff*/) OVERRIDE
        {
            if (UpdateVictim())
                DoMeleeAttackIfReady();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_lous_parting_thoughts_trigger : public CreatureScript
{
public:
    npc_lous_parting_thoughts_trigger() : CreatureScript("npc_lous_parting_thoughts_trigger") { }
    struct AI : public ScriptedAI
    {
        enum Phase { Waiting, Conversation, Combat, Aftermath, Cooldown };
        AI(Creature* creature) : ScriptedAI(creature), summons(creature), phase(Cooldown),
            owner(0), timer(1), lifetime(0), step(0), deaths(0)
        {
            for (uint8 i = 0; i < 4; ++i)
                actors[i] = 0;
        }

        void Reset() OVERRIDE { DoAction(LousPartingThoughts::Abort); timer = 1; }

        void DoAction(int32 action) OVERRIDE
        {
            if (action != LousPartingThoughts::Abort)
                return;
            // Set the phase before despawning: removal callbacks must not
            // re-enter cleanup while SummonList is being traversed.
            phase = Cooldown;
            timer = 60000;
            owner = 0;
            participants.clear();
            summons.DespawnAll();
            for (uint8 i = 0; i < 4; ++i)
                actors[i] = 0;
            deaths = 0;
            lifetime = 0;
            step = 0;
        }

        void JustSummoned(Creature* summon) OVERRIDE
        {
            summons.Summon(summon);
            summon->SetReactState(REACT_PASSIVE);
            summon->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
        }

        void SummonedCreatureDespawn(Creature* summon) OVERRIDE
        {
            if ((phase == Conversation || phase == Combat) && summon->IsAlive())
                DoAction(LousPartingThoughts::Abort);
        }

        void SetGUID(uint64 guid, int32 /*id*/) OVERRIDE
        {
            if (phase != Waiting)
                return;
            Player* player = ObjectAccessor::GetPlayer(*me, guid);
            if (!Eligible(player, 30.0f))
                return;
            for (uint8 i = 0; i < 4; ++i)
            {
                Creature* thug = ObjectAccessor::GetCreature(*me, actors[i]);
                if (!thug || !thug->IsAlive())
                {
                    DoAction(LousPartingThoughts::Abort);
                    return;
                }
            }
            owner = guid;
            participants.push_back(guid);
            if (Group* group = player->GetGroup())
                for (GroupReference* itr = group->GetFirstMember(); itr; itr = itr->next())
                    if (Player* member = itr->GetSource())
                        if (member != player && Eligible(member, 30.0f))
                            participants.push_back(member->GetGUID());
            phase = Conversation;
            timer = 1;
            lifetime = 0;
            step = 0;
        }

        bool Eligible(Player* player, float distance) const
        {
            return player && player->IsAlive() && player->GetQuestStatus(LousPartingThoughts::Quest) == QUEST_STATUS_INCOMPLETE &&
                me->IsWithinDistInMap(player, distance) && me->IsPhased(player);
        }

        void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) OVERRIDE
        {
            if (phase != Combat)
                return;
            for (uint8 i = 0; i < 4; ++i)
                if (actors[i] == summon->GetGUID() && !(deaths & (1 << i)))
                {
                    deaths |= 1 << i;
                    break;
                }
            if (deaths != 15)
                return;
            // Credit only the player who started the scene and nearby group
            // members who were eligible when the conversation began.
            for (uint64 guid : participants)
                if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                    if (Eligible(player, 75.0f))
                        player->CastSpell(player, 79184, true);
            phase = Aftermath;
            timer = 1500;
            step = 0;
        }

        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (phase == Waiting)
                return;
            Player* player = owner ? ObjectAccessor::GetPlayer(*me, owner) : nullptr;
            if (phase == Conversation)
            {
                lifetime += diff;
                if (!Eligible(player, 75.0f) || lifetime >= 300000)
                {
                    DoAction(LousPartingThoughts::Abort);
                    return;
                }
            }
            if (phase == Combat)
            {
                if (timer > diff) { timer -= diff; return; }
                timer = 1000;
                // Combat has no expiry. Keep survivors available even when the
                // original player dies, leaves, or disconnects.
                if (!Eligible(player, 75.0f))
                {
                    player = nullptr;
                    for (uint64 guid : participants)
                        if (Player* member = ObjectAccessor::GetPlayer(*me, guid))
                            if (Eligible(member, 75.0f)) { player = member; break; }
                }
                for (uint8 i = 0; i < 4; ++i)
                    if (Creature* thug = ObjectAccessor::GetCreature(*me, actors[i]))
                        if (thug->IsAlive() && !thug->GetVictim())
                        {
                            thug->setFaction(14);
                            thug->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
                            if (player)
                            {
                                thug->AddThreat(player, 1.0f);
                                thug->AI()->AttackStart(player);
                            }
                        }
                return;
            }
            if (timer > diff)
            {
                timer -= diff;
                return;
            }
            if (phase == Cooldown)
            {
                for (uint8 i = 0; i < 4; ++i)
                {
                    Creature* thug = me->SummonCreature(LousPartingThoughts::Thug, LousPartingThoughts::Positions[i]);
                    if (!thug)
                    {
                        DoAction(LousPartingThoughts::Abort);
                        return;
                    }
                    actors[i] = thug->GetGUID();
                }
                phase = Waiting;
                return;
            }
            if (phase == Aftermath)
            {
                if (player)
                {
                    switch (step)
                    {
                        case 0: case 1: me->PlayDistanceSound(15071, player); break;
                        case 2: me->PlayDistanceSound(17852, player); break;
                        case 3: Talk(0, player); break;
                    }
                }
                timer = step == 2 ? 2500 : 1200;
                if (++step >= 4)
                    DoAction(LousPartingThoughts::Abort);
                return;
            }
            Creature* thugs[4];
            for (uint8 i = 0; i < 4; ++i)
            {
                thugs[i] = ObjectAccessor::GetCreature(*me, actors[i]);
                if (!thugs[i] || !thugs[i]->IsAlive())
                {
                    DoAction(LousPartingThoughts::Abort);
                    return;
                }
            }
            uint8 const speaker[] = { 0, 1, 1, 2, 0, 0, 0 };
            uint32 const delay[] = { 5000, 5000, 8500, 5000, 8500, 5000, 0 };
            thugs[speaker[step]]->AI()->Talk(step, player);
            if (step == 4)
                for (Creature* thug : thugs)
                    thug->SetFacingToObject(player);
            timer = delay[step];
            if (++step == 7)
            {
                phase = Combat;
                for (Creature* thug : thugs)
                {
                    thug->AI()->DoAction(2);
                    thug->setFaction(14);
                    thug->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
                    thug->SetReactState(REACT_AGGRESSIVE);
                    thug->AddThreat(player, 1.0f);
                    thug->AI()->AttackStart(player);
                    SF_LOG_INFO("server", "LousPartingThoughts start: thug=%u flags=%u faction=%u targetFaction=%u targetFlags=%u gm=%u valid=%u visible=%u unattackable=%u reaction=%u reverseReaction=%u obscured=%u accessible=%u victim=%u", thug->GetGUIDLow(), thug->GetUInt32Value(UNIT_FIELD_FLAGS), thug->getFaction(), player->getFaction(), player->GetUInt32Value(UNIT_FIELD_FLAGS), uint32(player->IsGameMaster()), uint32(thug->IsValidAttackTarget(player)), uint32(thug->CanSeeOrDetect(player)), uint32(player->HasUnitState(UNIT_STATE_UNATTACKABLE)), uint32(thug->GetReactionTo(player)), uint32(player->GetReactionTo(thug)), uint32(thug->HasVisionObscured(player)), uint32(player->isInAccessiblePlaceFor(thug)), thug->GetVictim() ? thug->GetVictim()->GetGUIDLow() : 0);
                }
            }
        }

    private:
        SummonList summons;
        Phase phase;
        uint64 owner, actors[4];
        std::vector<uint64> participants;
        uint32 timer, lifetime;
        uint8 step, deaths;
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class at_lous_parting_thoughts : public AreaTriggerScript
{
public:
    at_lous_parting_thoughts() : AreaTriggerScript("at_lous_parting_thoughts") { }
    bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/) OVERRIDE
    {
        if (player->IsAlive() && player->GetQuestStatus(LousPartingThoughts::Quest) == QUEST_STATUS_INCOMPLETE)
            if (Creature* trigger = player->FindNearestCreature(LousPartingThoughts::Trigger, 30.0f))
                trigger->AI()->SetGUID(player->GetGUID());
        return true;
    }
};


class npc_westfall_stew : public CreatureScript
{
public:
    npc_westfall_stew() : CreatureScript("npc_westfall_stew") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            if (!summoner || !summoner->ToPlayer())
                return;
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE |
                UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            std::list<Creature*> citizens;
            uint32 const entries[] = { 42383, 42384, 42386, 42391, 42400 };
            for (uint32 entry : entries)
                me->GetCreatureListWithEntryInGrid(citizens, entry, 8.0f);
            for (Creature* citizen : citizens)
                if (citizen->IsAIEnabled && !citizen->HasAura(WestfallFeeding::FullBelly))
                    citizen->AI()->SetGUID(me->GetGUID(), WestfallFeeding::Quest);
        }
        void UpdateAI(uint32 /*diff*/) OVERRIDE { }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

// Cart-pushing drifters have a vehicle kit, so keep their feeding AI separate
// from the gossip/clue script used by the other homeless citizens.
class npc_westfall_stew_drifter : public CreatureScript
{
public:
    npc_westfall_stew_drifter() : CreatureScript("npc_westfall_stew_drifter") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature), feeding(creature) { }
        WestfallFeeding::Citizen feeding;
        void Reset() OVERRIDE { feeding.Reset(); }
        void SetGUID(uint64 guid, int32 id) OVERRIDE { if (id == WestfallFeeding::Quest) feeding.Begin(guid); }
        void MovementInform(uint32 type, uint32 point) OVERRIDE { feeding.MovementInform(type, point); }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!feeding.Update(diff) && UpdateVictim())
                DoMeleeAttackIfReady();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};


namespace SecretsOfTheTower
{
    uint32 const Quest = 26290;
    uint32 const Shrouding = 79528;
    uint32 const Figure = 42662;
}

// A shared scene admits listeners before its first line. Late arrivals wait
// for the next performance, so credit always follows a complete conversation.
class npc_mortwakes_tower_oaf : public CreatureScript
{
public:
    npc_mortwakes_tower_oaf() : CreatureScript("npc_mortwakes_tower_oaf") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { Reset(); }
        std::vector<uint64> listeners;
        uint32 timer, checkTimer;
        uint8 step;

        void Reset() OVERRIDE
        {
            listeners.clear();
            timer = 2000;
            checkTimer = 1000;
            step = 0;
            me->SetReactState(REACT_PASSIVE);
        }

        bool Eligible(Player* player) const
        {
            // The potion makes players more invisible than the actors can
            // detect. Check the aura directly instead of CanSeeOrDetect.
            return player && player->IsAlive() && !player->IsInCombat() &&
                player->GetQuestStatus(SecretsOfTheTower::Quest) == QUEST_STATUS_INCOMPLETE &&
                player->HasAura(SecretsOfTheTower::Shrouding) && me->IsPhased(player) &&
                me->IsWithinDistInMap(player, 18.0f) &&
                std::abs(player->GetPositionZ() - me->GetPositionZ()) < 5.0f &&
                me->IsWithinLOSInMap(player);
        }

        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (checkTimer <= diff)
            {
                checkTimer = 1000;
                for (auto it = listeners.begin(); it != listeners.end();)
                    if (!Eligible(ObjectAccessor::GetPlayer(*me, *it)))
                        it = listeners.erase(it);
                    else
                        ++it;
                if (listeners.empty() && step)
                    Reset();
            }
            else
                checkTimer -= diff;

            if (timer > diff)
            {
                timer -= diff;
                return;
            }
            timer = 1000;
            Unit* passenger = me->GetVehicleKit() ? me->GetVehicleKit()->GetPassenger(0) : nullptr;
            Creature* helix = passenger ? passenger->ToCreature() : nullptr;
            Creature* figure = me->FindNearestCreature(SecretsOfTheTower::Figure, 10.0f);
            if (!helix || !figure || !helix->IsAlive() || !figure->IsAlive())
            {
                Reset();
                return;
            }
            if (step == 0)
            {
                std::list<Player*> players;
                me->GetPlayerListInGrid(players, 18.0f);
                for (Player* player : players)
                    if (Eligible(player))
                        listeners.push_back(player->GetGUID());
                if (listeners.empty())
                    return;
            }
            switch (step++)
            {
                case 0: helix->AI()->Talk(0); timer = 5000; break;
                case 1: figure->AI()->Talk(0); timer = 7000; break;
                case 2: helix->AI()->Talk(1); timer = 4000; break;
                case 3: figure->AI()->Talk(1); timer = 6000; break;
                case 4: helix->AI()->Talk(2); timer = 4000; break;
                case 5: figure->AI()->Talk(2); timer = 6000; break;
                case 6: figure->AI()->Talk(3); timer = 10000; break;
                case 7: helix->AI()->Talk(3); timer = 5000; break;
                case 8: figure->AI()->Talk(4); timer = 3000; break;
                default:
                    for (uint64 guid : listeners)
                        if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                            if (Eligible(player))
                                player->AreaExploredOrEventHappens(SecretsOfTheTower::Quest);
                    Reset();
                    break;
            }
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

// Kearnen covers players (and their pets) who engage the tower mercenaries.
class npc_mortwakes_tower_mercenary : public CreatureScript
{
public:
    npc_mortwakes_tower_mercenary() : CreatureScript("npc_mortwakes_tower_mercenary") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature), shotTimer(1500) { }
        uint32 shotTimer;
        void Reset() OVERRIDE { shotTimer = 1500; }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!UpdateVictim())
                return;
            if (shotTimer <= diff)
            {
                shotTimer = 2000;
                Player* player = me->GetVictim()->GetCharmerOrOwnerPlayerOrPlayerItself();
                if (player && player->GetQuestStatus(SecretsOfTheTower::Quest) == QUEST_STATUS_INCOMPLETE)
                    if (Creature* kearnen = me->FindNearestCreature(7024, 200.0f))
                        kearnen->CastSpell(me, 79525, true);
            }
            else
                shotTimer -= diff;
            DoMeleeAttackIfReady();
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

// Core targeting applies the potion to the caster and nearby summons.
// Keep the pet aura synchronized when the owner cancels their potion.
class spell_westfall_potion_of_shrouding : public SpellScriptLoader
{
public:
    spell_westfall_potion_of_shrouding() : SpellScriptLoader("spell_westfall_potion_of_shrouding") { }
    class Aura : public AuraScript
    {
        PrepareAuraScript(Aura);
        void Remove(AuraEffect const* /*effect*/, AuraEffectHandleModes /*mode*/)
        {
            if (Player* player = GetTarget()->ToPlayer())
                if (Pet* pet = player->GetPet())
                    pet->RemoveAurasDueToSpell(SecretsOfTheTower::Shrouding, player->GetGUID());
        }
        void Register() OVERRIDE
        {
            AfterEffectRemove += AuraEffectRemoveFn(Aura::Remove, EFFECT_0, SPELL_AURA_MOD_INVISIBILITY, AURA_EFFECT_HANDLE_REAL);
        }
    };
    AuraScript* GetAuraScript() const OVERRIDE { return new Aura(); }
};


class player_secrets_of_the_tower : public PlayerScript
{
public:
    player_secrets_of_the_tower() : PlayerScript("player_secrets_of_the_tower") { }
    void OnQuestReward(Player* player, Quest const* quest, Object* /*giver*/) OVERRIDE
    {
        if (quest->GetQuestId() == SecretsOfTheTower::Quest)
        {
            player->RemoveAurasDueToSpell(SecretsOfTheTower::Shrouding);
            if (Pet* pet = player->GetPet())
                pet->RemoveAurasDueToSpell(SecretsOfTheTower::Shrouding);
        }
    }
};


// The Dawning of a New Day (26297): a shared rally at the existing event dummy.
class npc_moonbrook_rally : public CreatureScript
{
public:
    npc_moonbrook_rally() : CreatureScript("npc_moonbrook_rally") { }

    struct AI : public ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature), summons(me) { }

        SummonList summons;
        std::vector<uint64> audience;
        uint64 speaker = 0;
        uint32 timer = 1000;
        uint32 attendanceTimer = 1000;
        uint8 step = 0;
        bool running = false;

        void Reset() OVERRIDE
        {
            running = false;
            summons.DespawnAll();
            audience.clear();
            speaker = 0;
            step = 0;
            timer = 1000;
            attendanceTimer = 1000;
            me->SetReactState(REACT_PASSIVE);
            me->SetDisplayId(11686);
        }

        bool Eligible(Player* player) const
        {
            return player && player->IsAlive() && player->GetQuestStatus(26297) == QUEST_STATUS_INCOMPLETE &&
                me->IsWithinDistInMap(player, 35.0f) && me->IsPhased(player);
        }

        void JustSummoned(Creature* summon) OVERRIDE
        {
            summons.Summon(summon);
            summon->SetReactState(REACT_PASSIVE);
            summon->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
            summon->RemoveFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
            summon->RemoveAurasDueToSpell(78677);
            summon->SetStandState(UNIT_STAND_STATE_STAND);
            summon->GetMotionMaster()->MoveIdle();
        }

        void Finish()
        {
            Reset();
            timer = 15000;
        }

        void Begin()
        {
            std::list<Player*> players;
            me->GetPlayerListInGrid(players, 25.0f);
            for (Player* player : players)
                if (Eligible(player))
                    audience.push_back(player->GetGUID());
            if (audience.empty())
                return;

            Creature* figure = me->SummonCreature(42680, -11016.31f, 1478.82f, 47.80f, 2.016f,
                TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 120000);
            if (!figure)
            {
                Finish();
                return;
            }
            speaker = figure->GetGUID();
            figure->CastSpell(figure, 79192, true);
            running = true;
            step = 0;
            timer = 2000;
            Talk(0);

            // Dedicated listeners avoid changing nearby quest actors or feeding AI.
            Position const positions[] =
            {
                { -11009.036f, 1490.47f, 43.58f, 4.16f },
                { -11010.76f, 1488.21f, 43.57f, 4.33f },
                { -11017.39f, 1491.76f, 43.19f, 4.78f },
                { -11021.73f, 1493.054f, 43.184f, 5.09f },
                { -11025.74f, 1487.70f, 43.17f, 5.45f },
                { -11025.25f, 1482.23f, 43.03f, 6.04f },
                { -11029.68f, 1481.255f, 43.185f, 6.20f },
                { -11024.46f, 1473.88f, 43.02f, 0.43f },
                { -11019.49f, 1471.70f, 43.21f, 1.09f },
                { -11021.56f, 1497.053f, 43.20f, 5.00f },
                { -11012.29f, 1488.14f, 43.77f, 4.16f },
                { -11014.67f, 1493.14f, 43.23f, 4.60f }
            };
            for (Position const& position : positions)
                if (Creature* listener = me->SummonCreature(42383, position, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 120000))
                {
                    listener->SetFacingToObject(figure);
                    listener->HandleEmoteCommand(EMOTE_ONESHOT_CHEER);
                }
        }

        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (running && step < 9)
            {
                if (attendanceTimer <= diff)
                {
                    attendanceTimer = 1000;
                    for (auto itr = audience.begin(); itr != audience.end();)
                        if (!Eligible(ObjectAccessor::GetPlayer(*me, *itr)))
                            itr = audience.erase(itr);
                        else
                            ++itr;
                    if (audience.empty())
                    {
                        Finish();
                        return;
                    }
                }
                else
                    attendanceTimer -= diff;
            }

            if (timer > diff)
            {
                timer -= diff;
                return;
            }
            timer = 1000;
            if (!running)
            {
                Begin();
                return;
            }
            Creature* figure = ObjectAccessor::GetCreature(*me, speaker);
            if (!figure)
            {
                Finish();
                return;
            }
            if (step < 8)
            {
                figure->AI()->Talk(step);
                timer = step == 0 ? 5000 : (step == 4 ? 10000 : 7000);
                ++step;
            }
            else if (step == 8)
            {
                figure->HandleEmoteCommand(EMOTE_ONESHOT_ROAR);
                for (uint64 guid : summons)
                    if (Creature* listener = ObjectAccessor::GetCreature(*me, guid))
                        if (listener->GetEntry() == 42383)
                            listener->HandleEmoteCommand(urand(0, 1) ? EMOTE_ONESHOT_APPLAUD : EMOTE_ONESHOT_CHEER);
                for (uint64 guid : audience)
                    if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                        if (Eligible(player))
                            player->KilledMonsterCredit(42680);
                ++step;
                timer = 8000;
            }
            else
                Finish();
        }
    };

    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};


namespace VisionOfThePast
{
    uint32 const Quest = 26320;
    uint32 const Vehicle = 42693;
    uint32 const Ride = 79587;
    uint32 const Phase = 231;
    // Players in one dungeon instance share the historical stage. Reserve it
    // until the current spectator has finished or cancelled the vision.
    std::mutex sceneMutex;
    std::map<uint32, uint64> scenes;

    bool Reserve(uint32 instance, uint64 guid)
    {
        std::lock_guard<std::mutex> lock(sceneMutex);
        return scenes.emplace(instance, guid).second;
    }

    bool Busy(uint32 instance)
    {
        std::lock_guard<std::mutex> lock(sceneMutex);
        return scenes.find(instance) != scenes.end();
    }

    void Release(uint32 instance, uint64 guid)
    {
        std::lock_guard<std::mutex> lock(sceneMutex);
        auto itr = scenes.find(instance);
        if (itr != scenes.end() && itr->second == guid)
            scenes.erase(itr);
    }
}

class spell_westfall_vision_of_the_past : public SpellScriptLoader
{
public:
    spell_westfall_vision_of_the_past() : SpellScriptLoader("spell_westfall_vision_of_the_past") { }
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        SpellCastResult Check()
        {
            Player* player = GetCaster()->ToPlayer();
            if (!player || !player->IsAlive() || player->IsInCombat() || player->GetMapId() != 36 ||
                player->GetQuestStatus(VisionOfThePast::Quest) != QUEST_STATUS_INCOMPLETE)
                return SpellCastResult::SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;
            if (player->GetVehicleBase() || player->HasAura(VisionOfThePast::Ride) ||
                VisionOfThePast::Busy(player->GetInstanceId()))
                return SpellCastResult::SPELL_FAILED_ALREADY_HAVE_SUMMON;
            return SpellCastResult::SPELL_CAST_OK;
        }
        void Register() OVERRIDE { OnCheckCast += SpellCheckCastFn(Script::Check); }
    };
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

// The fight is historical theatre: actors animate and cast normally, while the
// scene controls health and death so outside damage cannot skip the reveal.
class npc_westfall_vision_actor : public CreatureScript
{
public:
    npc_westfall_vision_actor() : CreatureScript("npc_westfall_vision_actor") { }
    struct AI : public ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { me->SetReactState(REACT_PASSIVE); }
        uint32 timer = 1500;
        void DamageTaken(Unit*, uint32& damage) OVERRIDE { damage = 0; }
        void AttackStart(Unit*) OVERRIDE { }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!me->GetVictim() || !me->GetVictim()->IsAlive())
                return;
            if (timer > diff)
            {
                timer -= diff;
                return;
            }
            timer = 2000;
            switch (me->GetEntry())
            {
                case 42701: me->CastSpell(me->GetVictim(), 6660, true); break; // hunter: Shoot
                case 42702: me->CastSpell(me->GetVictim(), 133, true); break; // mage: Fireball
                case 42703: me->CastSpell(me, 2050, true); break; // priest: Lesser Heal
                default: me->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK1H); break;
            }
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_westfall_vision_of_the_past : public CreatureScript
{
public:
    npc_westfall_vision_of_the_past() : CreatureScript("npc_westfall_vision_of_the_past") { }
    struct AI : public ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature), summons(me) { }
        ~AI() { VisionOfThePast::Release(me->GetInstanceId(), me->GetGUID()); }
        SummonList summons;
        uint64 owner = 0;
        uint64 edwin = 0;
        uint64 vanessa = 0;
        std::vector<uint64> party;
        std::vector<uint64> guards;
        Position entrance;
        uint32 timer = 1000;
        uint32 elapsed = 0;
        uint8 step = 0;
        bool boarded = false;
        bool exitPending = false;
        bool finished = false;

        Creature* Actor(uint64 guid) { return ObjectAccessor::GetCreature(*me, guid); }

        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            Player* player = summoner ? summoner->ToPlayer() : nullptr;
            if (!player || player->GetMapId() != 36 ||
                player->GetQuestStatus(VisionOfThePast::Quest) != QUEST_STATUS_INCOMPLETE ||
                !VisionOfThePast::Reserve(me->GetInstanceId(), me->GetGUID()))
            {
                finished = true;
                me->DespawnOrUnsummon(100);
                return;
            }
            owner = player->GetGUID();
            entrance = *player;
            me->SetReactState(REACT_PASSIVE);
            me->SetDisplayId(11686);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
            me->SetDisableGravity(true);
            me->SetCanFly(true);
            me->SetWalk(false);
        }

        // The native control seat charms the vehicle. Keep the scene AI instead
        // of replacing it with PossessedAI, which has no flight or cleanup timer.
        void OnCharmed(bool /*apply*/) OVERRIDE { }

        void GetPassengerExitPosition(Unit* passenger, int8, Position& position) OVERRIDE
        {
            if (passenger->GetGUID() == owner)
                position.Relocate(entrance);
        }

        void PassengerBoarded(Unit* passenger, int8, bool apply) OVERRIDE
        {
            if (passenger->GetGUID() != owner || finished)
                return;
            if (!apply)
            {
                // Vehicle::RemovePassenger has not cleared the rider's vehicle
                // pointer yet. Defer cleanup to avoid recursively exiting it.
                exitPending = true;
                return;
            }
            boarded = true;
            timer = 1000; // allow every effect of the native ride aura to finish
        }

        void DoAction(int32) OVERRIDE { Finish(false); }

        void JustSummoned(Creature* summon) OVERRIDE
        {
            summons.Summon(summon);
            summon->ClearPhases();
            summon->SetPhased(VisionOfThePast::Phase, true, true);
            summon->SetReactState(REACT_PASSIVE);
            summon->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
            summon->RemoveFlag(UNIT_FIELD_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
        }

        Creature* Spawn(uint32 entry, float x, float y, float z, float orientation)
        {
            return me->SummonCreature(entry, x, y, z, orientation,
                TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 240000);
        }

        bool SpawnParty()
        {
            Creature* boss = Spawn(42697, -87.37f, -819.90f, 39.30f, 0.0f);
            if (!boss)
                return false;
            edwin = boss->GetGUID();
            Position const positions[] =
            {
                { -63.066f, -819.165f, 41.354f, 3.054f },
                { -61.401f, -821.882f, 41.523f, 3.107f },
                { -58.538f, -819.134f, 41.800f, 3.072f },
                { -61.441f, -816.724f, 41.510f, 2.967f },
                { -60.696f, -819.195f, 41.588f, 3.054f }
            };
            for (uint32 i = 0; i < 5; ++i)
            {
                Position const& p = positions[i];
                Creature* member = Spawn(42699 + i, p.GetPositionX(), p.GetPositionY(), p.GetPositionZ(), p.GetOrientation());
                if (!member)
                    return false;
                party.push_back(member->GetGUID());
            }
            return true;
        }

        void AddGuards()
        {
            for (float y : { -824.78f, -815.10f })
                if (Creature* guard = Spawn(42698, -78.28f, y, 40.0f, 0.0f))
                {
                    guards.push_back(guard->GetGUID());
                    guard->AI()->Talk(0);
                    guard->setFaction(14);
                    if (Creature* warrior = Actor(party[0]))
                    {
                        guard->Attack(warrior, true);
                        guard->GetMotionMaster()->MoveChase(warrior);
                    }
                }
        }

        void StopActors()
        {
            for (uint64 guid : summons)
                if (Creature* actor = Actor(guid))
                {
                    actor->CombatStop(true);
                    actor->GetMotionMaster()->MoveIdle();
                }
        }

        void Finish(bool credit)
        {
            if (finished)
                return;
            finished = true; // removing the ride calls PassengerBoarded again
            Player* player = ObjectAccessor::GetPlayer(*me, owner);
            if (player)
            {
                if (credit && player->GetQuestStatus(VisionOfThePast::Quest) == QUEST_STATUS_INCOMPLETE)
                    player->CastSpell(player, 79620, true); // native scripted-event quest credit
                player->RemoveAurasDueToSpell(VisionOfThePast::Ride);
                if (player->GetVehicleBase() == me)
                    player->ExitVehicle();
                player->SetClientControl(player, 1);
                if (player->GetMapId() == 36 && player->GetInstanceId() == me->GetInstanceId())
                    player->NearTeleportTo(entrance.GetPositionX(), entrance.GetPositionY(),
                        entrance.GetPositionZ(), entrance.GetOrientation());
            }
            summons.DespawnAll();
            VisionOfThePast::Release(me->GetInstanceId(), me->GetGUID());
            me->DespawnOrUnsummon(100);
        }

        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (finished)
                return;
            elapsed += diff;
            Player* player = ObjectAccessor::GetPlayer(*me, owner);
            if (exitPending || !player || !player->IsAlive() || elapsed > 210000 ||
                player->GetQuestStatus(VisionOfThePast::Quest) != QUEST_STATUS_INCOMPLETE ||
                (!boarded && elapsed > 5000) || (boarded && player->GetVehicleBase() != me))
            {
                Finish(false);
                return;
            }
            if (!boarded)
                return;
            if (timer > diff)
            {
                timer -= diff;
                return;
            }
            timer = 6000;
            Creature* boss = Actor(edwin);
            Creature* warrior = party.empty() ? nullptr : Actor(party[0]);
            if ((step >= 2 && step <= 13 && !boss) || (step >= 2 && step <= 11 && !warrior))
            {
                Finish(false);
                return;
            }
            switch (step++)
            {
                case 0:
                {
                    // This is a guided spectator ride, not a player-driven ghost.
                    player->SetClientControl(me, 0);
                    me->ClearPhases();
                    me->SetPhased(VisionOfThePast::Phase, true, true);
                    me->NearTeleportTo(-97.8f, -690.0f, 24.4f, 4.5f);
                    Talk(0, player);
                    timer = 1500;
                    break;
                }
                case 1:
                {
                    Movement::MoveSplineInit flight(me);
                    Movement::PointsArray path;
                    path.push_back(G3D::Vector3(-97.8f, -690.0f, 24.4f));
                    path.push_back(G3D::Vector3(-87.0f, -730.0f, 30.0f));
                    path.push_back(G3D::Vector3(-49.0f, -770.0f, 45.0f));
                    path.push_back(G3D::Vector3(-30.0f, -807.0f, 55.0f));
                    path.push_back(G3D::Vector3(-52.0f, -837.0f, 52.0f));
                    path.push_back(G3D::Vector3(-68.0f, -831.0f, 47.0f));
                    flight.MovebyPath(path);
                    flight.SetFly();
                    flight.SetSmooth();
                    flight.SetVelocity(12.0f);
                    flight.SetFacing(2.6f);
                    timer = std::max<int32>(1000, flight.Launch()) + 1000;
                    if (!SpawnParty())
                        Finish(false);
                    break;
                }
                case 2: warrior->AI()->Talk(0); break;
                case 3: warrior->AI()->Talk(1); break;
                case 4:
                    boss->AI()->Talk(0);
                    boss->GetMotionMaster()->MovePoint(0, -75.0f, -819.8f, 40.4f);
                    break;
                case 5:
                    boss->setFaction(14);
                    boss->Attack(warrior, true);
                    for (uint64 guid : party)
                        if (Creature* member = Actor(guid))
                        {
                            member->Attack(boss, true);
                            if (member->GetEntry() <= 42700)
                                member->GetMotionMaster()->MoveChase(boss);
                        }
                    AddGuards();
                    timer = 8000;
                    break;
                case 6:
                    boss->SetHealth(boss->GetMaxHealth() * 3 / 4);
                    boss->AI()->Talk(1);
                    timer = 8000;
                    break;
                case 7:
                    boss->SetHealth(boss->GetMaxHealth() / 2);
                    boss->AI()->Talk(2);
                    AddGuards();
                    timer = 8000;
                    break;
                case 8:
                    boss->SetHealth(boss->GetMaxHealth() / 4);
                    boss->AI()->Talk(3);
                    timer = 8000;
                    break;
                case 9:
                    boss->SetHealth(std::max<uint32>(1, boss->GetMaxHealth() / 10));
                    boss->AI()->Talk(4);
                    break;
                case 10:
                    StopActors();
                    boss->setDeathState(DeathState::JUST_DIED);
                    boss->RemoveFlag(OBJECT_FIELD_DYNAMIC_FLAGS, UNIT_DYNFLAG_LOOTABLE);
                    for (uint64 guid : guards)
                        if (Creature* guard = Actor(guid))
                            guard->setDeathState(DeathState::JUST_DIED);
                    warrior->AI()->Talk(2);
                    break;
                case 11:
                    warrior->AI()->Talk(3);
                    for (uint64 guid : party)
                        if (Creature* member = Actor(guid))
                            member->GetMotionMaster()->MoveJump(-56.0f, -795.0f, 19.0f, 14.0f, 12.0f);
                    timer = 8000;
                    break;
                case 12:
                    for (uint64 guid : party)
                        if (Creature* member = Actor(guid))
                            member->DespawnOrUnsummon();
                    if (Creature* girl = Spawn(42371, -94.0f, -819.5f, 39.2f, 0.0f))
                    {
                        vanessa = girl->GetGUID();
                        girl->SetWalk(true);
                        girl->GetMotionMaster()->MovePoint(0, -78.0f, -819.7f, 40.0f);
                    }
                    else
                        Finish(false);
                    timer = 8000;
                    break;
                case 13:
                    if (Creature* girl = Actor(vanessa))
                    {
                        girl->SetFacingToObject(boss);
                        girl->HandleEmoteCommand(EMOTE_ONESHOT_CRY);
                        girl->AI()->Talk(0);
                    }
                    else
                        Finish(false);
                    timer = 8000;
                    break;
                default: Finish(true); break;
            }
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class player_westfall_vision_of_the_past : public PlayerScript
{
public:
    player_westfall_vision_of_the_past() : PlayerScript("player_westfall_vision_of_the_past") { }
    void OnLogout(Player* player) OVERRIDE
    {
        if (Creature* vehicle = player->GetVehicleCreatureBase())
            if (vehicle->GetEntry() == VisionOfThePast::Vehicle)
                vehicle->AI()->DoAction(0);
    }
    void OnLogin(Player* player, bool) OVERRIDE
    {
        // Recover a saved ride aura after a crash without granting scene credit.
        if (player->HasAura(VisionOfThePast::Ride) && !player->GetVehicleBase())
        {
            player->RemoveAurasDueToSpell(VisionOfThePast::Ride);
            if (player->GetMapId() == 36)
                player->NearTeleportTo(-16.0f, -383.0f, 61.0f, 3.1f);
        }
    }
    void OnMapChanged(Player* player) OVERRIDE
    {
        if (player->GetMapId() != 36)
            player->RemoveAurasDueToSpell(VisionOfThePast::Ride);
    }
};


namespace RiseOfTheBrotherhood
{
    uint32 const Quest = 26322;
    uint32 const ScenePhase = 26322; // script-owned visibility phase; no terrain swap
    uint32 const TiedUp = 79724;
    std::mutex phaseMutex;
    std::map<uint64, std::set<uint32>> savedPhases;

    void Enter(Player* player)
    {
        std::lock_guard<std::mutex> lock(phaseMutex);
        if (!savedPhases.emplace(player->GetGUID(), player->GetPhases()).second)
            return;
        player->ClearPhases();
        player->SetPhased(ScenePhase, true, true);
    }

    void Leave(Player* player)
    {
        std::lock_guard<std::mutex> lock(phaseMutex);
        auto itr = savedPhases.find(player->GetGUID());
        if (itr == savedPhases.end())
            return;
        player->RemoveAurasDueToSpell(TiedUp);
        player->ClearPhases();
        for (uint32 phase : itr->second)
            player->SetPhased(phase, false, true);
        player->UpdateAreaPhase(false);
        player->UpdateObjectVisibility();
        savedPhases.erase(itr);
    }
}

// The finale uses temporary copies of its actors. Ordinary Sentinel Hill
// residents remain available to players who are not watching the event.
// Choreography/spell references: ArkCORE-NG zone_westfall.cpp (GPL v2+).
class npc_westfall_brotherhood_actor : public CreatureScript
{
public:
    npc_westfall_brotherhood_actor() : CreatureScript("npc_westfall_brotherhood_actor") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature) { }
        void AttackStart(Unit*) OVERRIDE { }
        void UpdateAI(uint32) OVERRIDE { }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class npc_westfall_brotherhood : public CreatureScript
{
public:
    npc_westfall_brotherhood() : CreatureScript("npc_westfall_brotherhood") { }
    struct AI : public ScriptedAI
    {
        AI(Creature* creature) : ScriptedAI(creature), summons(me) { }
        SummonList summons;
        std::vector<uint64> audience;
        std::map<uint32, uint64> actors;
        std::vector<uint64> guards;
        uint32 timer = 1000;
        uint32 attendanceTimer = 1000;
        uint8 step = 0;
        bool running = false;
        bool completed = false;

        void Reset() OVERRIDE
        {
            Finish();
            me->SetReactState(REACT_PASSIVE);
            me->SetDisplayId(11686);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
        }

        void Finish()
        {
            for (uint64 guid : audience)
                if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                    RiseOfTheBrotherhood::Leave(player);
            audience.clear();
            summons.DespawnAll();
            actors.clear();
            guards.clear();
            running = false;
            completed = false;
            step = 0;
            timer = 5000;
        }

        bool Present(Player* player) const
        {
            return player && player->IsAlive() && me->GetMap() == player->GetMap() && me->GetExactDist(player) <= 110.0f &&
                (player->GetQuestStatus(RiseOfTheBrotherhood::Quest) == QUEST_STATUS_INCOMPLETE ||
                 (completed && player->GetQuestStatus(RiseOfTheBrotherhood::Quest) == QUEST_STATUS_COMPLETE));
        }

        Creature* Actor(uint32 entry) const
        {
            auto itr = actors.find(entry);
            return itr == actors.end() ? nullptr : ObjectAccessor::GetCreature(*me, itr->second);
        }

        void JustSummoned(Creature* summon) OVERRIDE
        {
            summons.Summon(summon);
            summon->ClearPhases();
            summon->SetPhased(RiseOfTheBrotherhood::ScenePhase, false, true);
            summon->SetReactState(REACT_PASSIVE);
            summon->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
            // Thor remains usable throughout the escape to Stormwind.
            if (summon->GetEntry() != 523)
                summon->SetUInt32Value(UNIT_FIELD_NPC_FLAGS, 0);
            summon->GetMotionMaster()->MoveIdle();
            summon->SetWalk(true);
        }

        Creature* Spawn(uint32 entry, float x, float y, float z, float o)
        {
            Creature* actor = me->SummonCreature(entry, x, y, z, o,
                TempSummonType::TEMPSUMMON_TIMED_DESPAWN, 300000);
            if (actor)
                actors[entry] = actor->GetGUID();
            return actor;
        }

        void Say(uint32 entry, uint8 group)
        {
            if (Creature* actor = Actor(entry))
                for (uint64 guid : audience)
                    if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                    {
                        actor->AI()->Talk(group, player);
                        break;
                    }
        }

        void Walk(uint32 entry, float x, float y, float z)
        {
            if (Creature* actor = Actor(entry))
                actor->GetMotionMaster()->MovePoint(1, x, y, z);
        }

        void Begin()
        {
            std::list<Player*> players;
            me->GetPlayerListInGrid(players, 25.0f);
            for (Player* player : players)
                if (player->IsAlive() && !player->IsInCombat() && !player->GetVehicleBase() &&
                    player->GetQuestStatus(RiseOfTheBrotherhood::Quest) == QUEST_STATUS_INCOMPLETE)
                    audience.push_back(player->GetGUID());
            if (audience.empty())
                return;

            running = true;
            bool ready = Spawn(42750, -10508.8f, 1045.23f, 60.518f, 1.29f) &&
                Spawn(42749, -10500.0f, 1043.0f, 60.518f, 3.1f) &&
                Spawn(42748, -10514.8f, 1045.6f, 60.8075f, 0.49f) &&
                Spawn(42744, -10512.5f, 1038.0f, 60.518f, 1.5f) &&
                Spawn(42745, -10510.0f, 1036.5f, 60.518f, 1.5f) &&
                Spawn(42751, -10506.0f, 1041.0f, 60.518f, 1.9f) &&
                Spawn(42752, -10505.0f, 1046.0f, 60.518f, 1.9f) &&
                Spawn(523, -10553.6f, 1034.42f, 57.0394f, 0.01745f);
            if (!ready)
            {
                Finish();
                return;
            }
            Actor(42748)->SetStandState(UNIT_STAND_STATE_KNEEL);
            for (uint64 guid : audience)
                if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                    RiseOfTheBrotherhood::Enter(player);
            step = 0;
            timer = 2000;
        }

        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (running && attendanceTimer <= diff)
            {
                attendanceTimer = 1000;
                for (auto itr = audience.begin(); itr != audience.end();)
                {
                    Player* player = ObjectAccessor::GetPlayer(*me, *itr);
                    if (!Present(player))
                    {
                        if (player)
                            RiseOfTheBrotherhood::Leave(player);
                        itr = audience.erase(itr);
                    }
                    else
                        ++itr;
                }
                if (audience.empty())
                {
                    Finish();
                    return;
                }
            }
            else if (running)
                attendanceTimer -= diff;

            if (timer > diff)
            {
                timer -= diff;
                return;
            }
            timer = 1000;
            if (!running)
            {
                Begin();
                return;
            }
            if (!Actor(42749) || !Actor(42750))
            {
                Finish();
                return;
            }
            switch (step++)
            {
                case 0:
                    Say(42750, 0);
                    Walk(42749, -10507.4f, 1042.33f, 60.518f);
                    timer = 5000;
                    break;
                case 1:
                    Actor(42750)->SetFacingToObject(Actor(42749));
                    Say(42749, 0); timer = 3000; break;
                case 2: Say(42750, 1); timer = 2000; break;
                case 3: Say(42749, 1); timer = 6000; break;
                case 4: Say(42749, 2); timer = 9000; break;
                case 5:
                    Actor(42749)->CastSpell(Actor(42749), 79709, true);
                    timer = 2000; break;
                case 6:
                    Say(42749, 3);
                    for (uint8 i = 0; i < 12; ++i)
                    {
                        float angle = float(i) * float(M_PI) / 6.0f;
                        if (Creature* guard = Spawn(42769, -10509.0f + 8.0f * std::cos(angle),
                            1043.0f + 7.0f * std::sin(angle), 60.518f, angle + float(M_PI)))
                        {
                            guards.push_back(guard->GetGUID());
                            guard->CastSpell(guard, 79705, true);
                        }
                    }
                    if (!Spawn(42755, -10503.0f, 1038.0f, 60.518f, 1.5f) ||
                        !Spawn(42753, -10502.0f, 1040.0f, 60.518f, 1.5f) || guards.size() != 12)
                    {
                        Finish();
                        return;
                    }
                    Actor(42755)->CastSpell(Actor(42755), 64195, true);
                    timer = 5000; break;
                case 7:
                    Say(42749, 4);
                    for (uint32 entry : {42750u, 42744u, 42745u, 42751u, 42752u})
                        if (Creature* actor = Actor(entry))
                            actor->CastSpell(actor, RiseOfTheBrotherhood::TiedUp, true);
                    for (uint64 guid : audience)
                        if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                            player->CastSpell(player, RiseOfTheBrotherhood::TiedUp, true);
                    Walk(42749, -10512.44f, 1044.438f, 60.518f);
                    timer = 4000; break;
                case 8:
                    Say(42749, 5);
                    Actor(42748)->SetStandState(UNIT_STAND_STATE_STAND);
                    Actor(42748)->CastSpell(Actor(42748), 79745, true);
                    timer = 4000; break;
                case 9:
                    Say(42748, 0);
                    Actor(42748)->CastSpell(Actor(42748), 79750, true);
                    Walk(42748, -10516.03f, 1062.179f, 55.7894f);
                    timer = 5000; break;
                case 10: Say(42749, 6); timer = 11000; break;
                case 11:
                    Walk(42749, -10515.0f, 1052.0f, 58.0f);
                    Say(42744, 0); timer = 3000; break;
                case 12: Say(42744, 1); timer = 4000; break;
                case 13:
                    Actor(42749)->SetFacingToObject(Actor(42744));
                    Say(42749, 7); timer = 10000; break;
                case 14: Say(42749, 8); timer = 5000; break;
                case 15:
                    Say(42749, 9);
                    Walk(42749, -10518.14f, 1067.859f, 54.8666f);
                    Walk(42753, -10519.46f, 1061.701f, 55.5351f);
                    Walk(42755, -10522.0f, 1065.0f, 54.9f);
                    for (uint64 guid : guards)
                        if (Creature* guard = ObjectAccessor::GetCreature(*me, guid))
                            guard->CastSpell(guard, 79778, true);
                    // Cosmetic fire has no damage aura and is restricted to the scene.
                    for (uint8 i = 0; i < 6; ++i)
                        if (Creature* fire = Spawn(42793, -10502.0f + float(i % 3) * 4.0f,
                            1038.0f + float(i / 3) * 9.0f, 61.0f, 0.0f))
                        {
                            fire->SetDisplayId(11686);
                            fire->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                            fire->CastSpell(fire, 78573, true);
                        }
                    timer = 6000; break;
                case 16:
                    Say(42750, 2);
                    completed = true;
                    for (uint64 guid : audience)
                        if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                            if (Present(player))
                            {
                                player->RemoveAurasDueToSpell(RiseOfTheBrotherhood::TiedUp);
                                if (player->GetQuestStatus(RiseOfTheBrotherhood::Quest) == QUEST_STATUS_INCOMPLETE)
                                    player->AreaExploredOrEventHappens(RiseOfTheBrotherhood::Quest);
                            }
                    timer = 120000; break;
                default: Finish(); break;
            }
        }
    };
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

// Tied Up is a dummy aura in the client data. Its movement restriction must
// follow the aura's lifetime, including cancellation, death and logout cleanup.
class spell_westfall_tied_up : public SpellScriptLoader
{
public:
    spell_westfall_tied_up() : SpellScriptLoader("spell_westfall_tied_up") { }
    class Aura : public AuraScript
    {
        PrepareAuraScript(Aura);
        void Apply(AuraEffect const*, AuraEffectHandleModes)
        {
            GetTarget()->SetControlled(true, UNIT_STATE_ROOT);
        }
        void Remove(AuraEffect const*, AuraEffectHandleModes)
        {
            GetTarget()->SetControlled(false, UNIT_STATE_ROOT);
        }
        void Register() OVERRIDE
        {
            AfterEffectApply += AuraEffectApplyFn(Aura::Apply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            AfterEffectRemove += AuraEffectRemoveFn(Aura::Remove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        }
    };
    AuraScript* GetAuraScript() const OVERRIDE { return new Aura(); }
};


class player_westfall_brotherhood : public PlayerScript
{
public:
    player_westfall_brotherhood() : PlayerScript("player_westfall_brotherhood") { }
    void OnLogin(Player* player, bool) OVERRIDE
    {
        // A crash may have saved the cosmetic binding before scene cleanup.
        player->RemoveAurasDueToSpell(RiseOfTheBrotherhood::TiedUp);
    }
    void OnLogout(Player* player) OVERRIDE { RiseOfTheBrotherhood::Leave(player); }
    void OnMapChanged(Player* player) OVERRIDE { RiseOfTheBrotherhood::Leave(player); }
};


void AddSC_westfall()
{
    new spell_westfall_tied_up();
    new npc_westfall_brotherhood_actor();
    new npc_westfall_brotherhood();
    new player_westfall_brotherhood();
    new spell_westfall_vision_of_the_past();
    new npc_westfall_vision_actor();
    new npc_westfall_vision_of_the_past();
    new player_westfall_vision_of_the_past();
    new npc_moonbrook_rally();
    new npc_transient();
    new npc_two_shoed_lous_old_house();
    new spell_two_shoed_lous_old_house();
    new npc_lous_parting_thoughts_thug();
    new npc_lous_parting_thoughts_trigger();
    new at_lous_parting_thoughts();
    new npc_westfall_stew();
    new npc_westfall_stew_drifter();
    new npc_mortwakes_tower_oaf();
    new npc_mortwakes_tower_mercenary();
    new player_secrets_of_the_tower();
    new spell_westfall_potion_of_shrouding();
}
