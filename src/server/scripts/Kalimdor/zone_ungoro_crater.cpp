/*
 * Copyright (C) 2008-2012 TrinityCore <http://www.trinitycore.org/>
 * Copyright (C) 2006-2009 ScriptDev2 <https://scriptdev2.svn.sourceforge.net/>
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedFollowerAI.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "GameObject.h"
#include "WorldSession.h"
#include "Player.h"

// Restored from this core's 2012 npc_ringo for the Cataclysm quest ID.
enum RingoData
{
    QUEST_A_LITTLE_HELP  = 24735,
    SPELL_REVIVE_RINGO   = 15591,
    NPC_SPRAGGLE         = 9997,
    FACTION_ESCORTEE     = 113
};

class npc_ringo : public CreatureScript
{
public:
    npc_ringo() : CreatureScript("npc_ringo") { }

    bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest) OVERRIDE
    {
        if (quest->GetQuestId() == QUEST_A_LITTLE_HELP)
        {
            if (npc_ringoAI* ai = CAST_AI(npc_ringo::npc_ringoAI, creature->AI()))
            {
                creature->SetStandState(UNIT_STAND_STATE_STAND);
                ai->StartFollow(player, FACTION_ESCORTEE, quest);
                ai->Talk(0);
            }
        }
        return true;
    }

    CreatureAI* GetAI(Creature* creature) const OVERRIDE
    {
        return new npc_ringoAI(creature);
    }

    struct npc_ringoAI : public FollowerAI
    {
        npc_ringoAI(Creature* creature) : FollowerAI(creature) { }

        uint32 FaintTimer;
        uint32 EndEventProgress;
        uint32 EndEventTimer;
        uint64 SpraggleGUID;

        void Reset() OVERRIDE
        {
            FaintTimer = urand(30000, 60000);
            EndEventProgress = 0;
            EndEventTimer = 1000;
            SpraggleGUID = 0;
        }

        void MoveInLineOfSight(Unit* who) OVERRIDE
        {
            FollowerAI::MoveInLineOfSight(who);

            if (!me->GetVictim() && HasFollowState(STATE_FOLLOW_INPROGRESS) &&
                !HasFollowState(STATE_FOLLOW_COMPLETE) && who->GetEntry() == NPC_SPRAGGLE &&
                who->ToCreature() && me->IsWithinDistInMap(who, INTERACTION_DISTANCE))
            {
                if (Player* player = GetLeaderForFollower())
                    if (player->GetQuestStatus(QUEST_A_LITTLE_HELP) == QUEST_STATUS_INCOMPLETE)
                        player->GroupEventHappens(QUEST_A_LITTLE_HELP, me);

                SpraggleGUID = who->GetGUID();
                SetFollowComplete(true);
            }
        }

        void SpellHit(Unit* /*caster*/, SpellInfo const* spell) OVERRIDE
        {
            if (HasFollowState(STATE_FOLLOW_INPROGRESS | STATE_FOLLOW_PAUSED) && spell->Id == SPELL_REVIVE_RINGO)
                ClearFaint();
        }

        void SetFaint()
        {
            if (!HasFollowState(STATE_FOLLOW_POSTEVENT))
            {
                SetFollowPaused(true);
                Talk(1);
            }
            me->SetStandState(UNIT_STAND_STATE_SLEEP);
        }

        void ClearFaint()
        {
            me->SetStandState(UNIT_STAND_STATE_STAND);
            if (HasFollowState(STATE_FOLLOW_POSTEVENT))
                return;

            Talk(2);
            SetFollowPaused(false);
        }

        void UpdateFollowerAI(uint32 diff) OVERRIDE
        {
            if (!UpdateVictim())
            {
                if (HasFollowState(STATE_FOLLOW_POSTEVENT))
                {
                    if (EndEventTimer <= diff)
                    {
                        Unit* spraggle = Unit::GetUnit(*me, SpraggleGUID);
                        if (!spraggle || !spraggle->IsAlive() || !spraggle->ToCreature())
                        {
                            SetFollowComplete();
                            return;
                        }

                        switch (EndEventProgress)
                        {
                            case 1:
                                Talk(3);
                                EndEventTimer = 3000;
                                break;
                            case 2:
                                spraggle->ToCreature()->AI()->Talk(0);
                                EndEventTimer = 5000;
                                break;
                            case 3:
                                Talk(4);
                                EndEventTimer = 1000;
                                break;
                            case 4:
                                Talk(5);
                                SetFaint();
                                EndEventTimer = 9000;
                                break;
                            case 5:
                                Talk(6);
                                ClearFaint();
                                EndEventTimer = 1000;
                                break;
                            case 6:
                                Talk(7);
                                EndEventTimer = 3000;
                                break;
                            case 7:
                                spraggle->ToCreature()->AI()->Talk(1);
                                EndEventTimer = 10000;
                                break;
                            case 8:
                                Talk(8);
                                EndEventTimer = 5000;
                                break;
                            case 9:
                                SetFollowComplete();
                                break;
                        }
                        ++EndEventProgress;
                    }
                    else
                        EndEventTimer -= diff;
                }
                else if (HasFollowState(STATE_FOLLOW_INPROGRESS) && !HasFollowState(STATE_FOLLOW_PAUSED))
                {
                    if (FaintTimer <= diff)
                    {
                        SetFaint();
                        FaintTimer = urand(60000, 120000);
                    }
                    else
                        FaintTimer -= diff;
                }
                return;
            }

            DoMeleeAttackIfReady();
        }
    };
};

// The Fossil-Finder 3000 (quest 24708) has only a dummy effect: point the player to the nearest Suspicious Mound of Dirt.
// The retail wording is not known, so it names the compass direction and the distance.
enum FossilFinder
{
    GO_SUSPICIOUS_MOUND_OF_DIRT = 202165
};

float const FOSSIL_FINDER_RANGE = 1000.0f;

class spell_fossil_finder_3000 : public SpellScriptLoader
{
    public:
        spell_fossil_finder_3000() : SpellScriptLoader("spell_fossil_finder_3000") { }

        class spell_fossil_finder_3000_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_fossil_finder_3000_SpellScript);

            void HandleDummy(SpellEffIndex /*effIndex*/)
            {
                Player* player = GetCaster()->ToPlayer();
                if (!player)
                    return;

                GameObject* mound = player->FindNearestGameObject(GO_SUSPICIOUS_MOUND_OF_DIRT, FOSSIL_FINDER_RANGE);
                if (!mound)
                {
                    player->GetSession()->SendNotification("The Fossil-Finder 3000 finds nothing nearby.");
                    return;
                }

                // World x points north and y points west; split the bearing into eight compass sectors.
                static char const* const directions[] = { "north", "northwest", "west", "southwest", "south", "southeast", "east", "northeast" };
                float const angle = std::atan2(mound->GetPositionY() - player->GetPositionY(), mound->GetPositionX() - player->GetPositionX());
                int sector = int(std::floor((angle + float(M_PI) / 8.0f) / (float(M_PI) / 4.0f)));
                sector = ((sector % 8) + 8) % 8;
                player->GetSession()->SendNotification("The Fossil-Finder 3000 points %s, %u yards.", directions[sector],
                    uint32(player->GetDistance(mound)));
            }

            void Register() OVERRIDE
            {
                OnEffectHit += SpellEffectFn(spell_fossil_finder_3000_SpellScript::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const OVERRIDE
        {
            return new spell_fossil_finder_3000_SpellScript();
        }
};

void AddSC_ungoro_crater()
{
    new npc_ringo();
    new spell_fossil_finder_3000();
}
