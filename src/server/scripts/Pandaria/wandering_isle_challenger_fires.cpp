/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "GameObjectAI.h"
#include "Player.h"
#include "QuestDef.h"
#include "ChallengerFireVisibility.h"

// Retail uses separate, active-state objects for the lit braziers. Keep their
// visibility personal; lighting a shared object must not light another player's.
class go_challenger_brazier_visibility : public GameObjectScript
{
public:
    go_challenger_brazier_visibility() : GameObjectScript("go_challenger_brazier_visibility") { }

    bool OnGossipHello(Player*, GameObject* object) OVERRIDE
    {
        // The lit button is a visual replacement. Do not let a click toggle
        // its shared state or affect another player's flame.
        return object->GetEntry() == 209372 || object->GetEntry() == 209373 ||
            object->GetEntry() == 209374;
    }

    struct AI : GameObjectAI
    {
        explicit AI(GameObject* object) : GameObjectAI(object) { }
        uint32 visibilityTimer = 500;

        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            // The existing duel-phase copies belong to the following quest.
            if (GameObjectData const* data = go->GetGOData())
                if (data->phaseid || data->phaseGroup)
                    return true;

            // Later scenes already have their own lit copies in these phases.
            if (player->GetPhases().count(631) || player->GetPhases().count(632))
                return false;

            QuestStatus status = player->GetQuestStatus(29664);
            uint8 mask = WanderingIsle::ChallengerFlameMask(
                status == QUEST_STATUS_INCOMPLETE, status == QUEST_STATUS_COMPLETE,
                player->GetQuestRewardStatus(29664), player->GetQuestObjectiveCounter(255752),
                player->GetQuestObjectiveCounter(255753), player->GetQuestObjectiveCounter(255754));
            uint8 color = 0;
            bool lit = false;
            switch (go->GetEntry())
            {
                case 209374: lit = true; color = 1; break;
                case 209373: lit = true; color = 2; break;
                case 209372: lit = true; color = 4; break;
                case 209801: color = 1; break;
                case 209802: color = 2; break;
                case 209803: color = 4; break;
                default: return true;
            }
            return bool(mask & color) == lit;
        }

        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (visibilityTimer > diff)
            {
                visibilityTimer -= diff;
                return;
            }
            visibilityTimer = 500;
            // Objective credit, abandonment and turn-in can change visibility
            // without movement. No spell casts or extra credit are needed.
            go->UpdateObjectVisibility();
        }
    };

    GameObjectAI* GetAI(GameObject* object) const OVERRIDE { return new AI(object); }
};

void AddSC_challenger_fires()
{
    new go_challenger_brazier_visibility();
}
