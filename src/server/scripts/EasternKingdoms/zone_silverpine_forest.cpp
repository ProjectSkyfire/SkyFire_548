/*
* This file is part of Project SkyFire https://www.projectskyfire.org. 
* See LICENSE.md file for Copyright information
*/

/* ScriptData
SDName: Silverpine_Forest
SD%Complete: 100
SDComment: Quest support: 435, 27097
SDCategory: Silverpine Forest
EndScriptData */

/* ContentData
npc_deathstalker_erland
npc_agatha_rise_forsaken
EndContentData */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedEscortAI.h"
#include "Player.h"
#include "PetDefines.h"
#include "SpellInfo.h"

/*######
## npc_deathstalker_erland
######*/

enum eErland
{
    SAY_QUESTACCEPT     = 0,
    SAY_START           = 1,
    SAY_AGGRO           = 2,
    SAY_PROGRESS        = 3,
    SAY_LAST            = 4,

    SAY_RANE            = 0,
    SAY_RANE_ANSWER     = 5,
    SAY_MOVE_QUINN      = 6,

    SAY_QUINN           = 7,
    SAY_QUINN_ANSWER    = 0,
    SAY_BYE             = 8,

    QUEST_ESCORTING     = 435,
    NPC_RANE            = 1950,
    NPC_QUINN           = 1951
};

class npc_deathstalker_erland : public CreatureScript
{
public:
    npc_deathstalker_erland() : CreatureScript("npc_deathstalker_erland") { }

    struct npc_deathstalker_erlandAI : public npc_escortAI
    {
        npc_deathstalker_erlandAI(Creature* creature) : npc_escortAI(creature) { }

        void WaypointReached(uint32 waypointId) OVERRIDE
        {
            Player* player = GetPlayerForEscort();
            if (!player)
                return;

            switch (waypointId)
            {
                case 1:
                    Talk(SAY_START, player);
                    break;
                case 10:
                    Talk(SAY_PROGRESS);
                    break;
                case 13:
                    Talk(SAY_LAST, player);
                    player->GroupEventHappens(QUEST_ESCORTING, me);
                    break;
                case 15:
                    if (Creature* rane = me->FindNearestCreature(NPC_RANE, 20.0f))
                        rane->AI()->Talk(SAY_RANE);
                    break;
                case 16:
                    Talk(SAY_RANE_ANSWER);
                    break;
                case 17:
                    Talk(SAY_MOVE_QUINN);
                    break;
                case 24:
                    Talk(SAY_QUINN);
                    break;
                case 25:
                    if (Creature* quinn = me->FindNearestCreature(NPC_QUINN, 20.0f))
                        quinn->AI()->Talk(SAY_QUINN_ANSWER);
                    break;
                case 26:
                    Talk(SAY_BYE);
                    break;
            }
        }

        void Reset() OVERRIDE { }

        void EnterCombat(Unit* who) OVERRIDE
        {
            Talk(SAY_AGGRO, who);
        }
    };

    bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest) OVERRIDE
    {
        if (quest->GetQuestId() == QUEST_ESCORTING)
        {
            creature->AI()->Talk(SAY_QUESTACCEPT, player);

            if (npc_escortAI* pEscortAI = CAST_AI(npc_deathstalker_erland::npc_deathstalker_erlandAI, creature->AI()))
                pEscortAI->Start(true, false, player->GetGUID());
        }

        return true;
    }

    CreatureAI* GetAI(Creature* creature) const OVERRIDE
    {
        return new npc_deathstalker_erlandAI(creature);
    }
};

/*######
## npc_agatha_rise_forsaken
######*/

enum RiseForsaken
{
    SPELL_SUMMON_AGATHA     = 83982,
    SPELL_RAISE_FORSAKEN    = 83993,

    NPC_HILLSBRAD_REFUGEE   = 44954,
    NPC_HILLSBRAD_REFUGEE_2 = 44966,
    NPC_FORSAKEN_TROOPER    = 44958,

    RAISE_CHECK_TIMER       = 2000,
    TROOPER_DESPAWN_TIME    = 15000
};

float const RaiseSearchRange = 30.0f;

// Agatha follows the player who holds Rise, Forsaken (spell_area summons her) and raises the refugees that player
// or the player's group killed; Raise Forsaken gives the credit to her master and the master's group nearby, and the
// raised corpse rises as a Forsaken Trooper.
class npc_agatha_rise_forsaken : public CreatureScript
{
public:
    npc_agatha_rise_forsaken() : CreatureScript("npc_agatha_rise_forsaken") { }

    struct npc_agatha_rise_forsakenAI : public ScriptedAI
    {
        npc_agatha_rise_forsakenAI(Creature* creature) : ScriptedAI(creature)
        {
            _checkTimer = RAISE_CHECK_TIMER;
        }

        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            me->GetMotionMaster()->MoveFollow(summoner, PET_FOLLOW_DIST, PET_FOLLOW_ANGLE);
        }

        void JustDied(Unit* /*killer*/) OVERRIDE
        {
            // The marker would keep spell_area from summoning her again
            if (Player* player = GetMaster())
                player->RemoveAurasDueToSpell(SPELL_SUMMON_AGATHA);
        }

        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (_checkTimer > diff)
            {
                _checkTimer -= diff;
                return;
            }

            _checkTimer = RAISE_CHECK_TIMER;

            // The marker goes when the quest is turned in or abandoned, or the player leaves the zone
            Player* player = GetMaster();
            if (!player || !player->HasAura(SPELL_SUMMON_AGATHA))
            {
                me->DespawnOrUnsummon();
                return;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (Creature* corpse = FindRaisableCorpse(player))
                DoCast(corpse, SPELL_RAISE_FORSAKEN);
        }

        void SpellHitTarget(Unit* target, SpellInfo const* spell) OVERRIDE
        {
            // Its second effect hits her master, who gets the credit
            if (spell->Id != SPELL_RAISE_FORSAKEN || target->GetTypeId() != TypeID::TYPEID_UNIT)
                return;

            Creature* corpse = target->ToCreature();
            if (corpse->GetEntry() != NPC_HILLSBRAD_REFUGEE && corpse->GetEntry() != NPC_HILLSBRAD_REFUGEE_2)
                return;

            // Raise Forsaken's aura lasts only 2 seconds, so the corpse is removed on the hit, before any Agatha can raise
            // it again; the trooper is only the sight of it rising
            corpse->SummonCreature(NPC_FORSAKEN_TROOPER, *corpse, TempSummonType::TEMPSUMMON_TIMED_DESPAWN, TROOPER_DESPAWN_TIME);
            corpse->DespawnOrUnsummon();
        }

    private:
        Player* GetMaster() const
        {
            Unit* owner = me->GetCharmerOrOwner();
            return owner ? owner->ToPlayer() : NULL;
        }

        Creature* FindRaisableCorpse(Player* player) const
        {
            std::list<Creature*> refugees;
            GetCreatureListWithEntryInGrid(refugees, me, NPC_HILLSBRAD_REFUGEE, RaiseSearchRange);
            GetCreatureListWithEntryInGrid(refugees, me, NPC_HILLSBRAD_REFUGEE_2, RaiseSearchRange);

            for (Creature* refugee : refugees)
                // A removed corpse stays in the grid as dead until it respawns
                if (refugee->getDeathState() == DeathState::CORPSE && refugee->isTappedBy(player))
                    return refugee;

            return NULL;
        }

        uint32 _checkTimer;
    };

    CreatureAI* GetAI(Creature* creature) const OVERRIDE
    {
        return new npc_agatha_rise_forsakenAI(creature);
    }
};

/*######
## AddSC
######*/

void AddSC_silverpine_forest()
{
    new npc_deathstalker_erland();
    new npc_agatha_rise_forsaken();
}
