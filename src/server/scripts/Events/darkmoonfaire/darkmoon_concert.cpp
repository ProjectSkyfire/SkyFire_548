/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "darkmoon_faire.h"
#include "GameEventMgr.h"
#include "ScriptMgr.h"
#include "SmartAI.h"
#include "SmartScript.h"
#include <algorithm>
#include <chrono>

namespace
{
    uint64 ConcertTime()
    {
        return std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
    }

    class DarkmoonConcertAI : public SmartAI
    {
    public:
        explicit DarkmoonConcertAI(Creature* creature) : SmartAI(creature), _window(ConcertTime()) { }

        void Reset() override
        {
            SmartAI::Reset();
            me->SetFullHealth();
            _window = DarkmoonFaire::ConcertWindow(ConcertTime());
            _cues = sSmartScriptMgr->GetScript(-int32(me->GetDBTableGUIDLow()), SMART_SCRIPT_TYPE_CREATURE);
            if (_cues.empty())
                _cues = sSmartScriptMgr->GetScript(me->GetEntry(), SMART_SCRIPT_TYPE_CREATURE);
            _cues.erase(std::remove_if(_cues.begin(), _cues.end(), [](SmartScriptHolder const& cue)
                { return cue.GetEventType() != SMART_EVENT_UPDATE_OOC; }), _cues.end());
            std::stable_sort(_cues.begin(), _cues.end(), [](SmartScriptHolder const& a, SmartScriptHolder const& b)
                { return a.event.minMaxRepeat.min < b.event.minMaxRepeat.min; });
            UpdateStage(sGameEventMgr->IsActiveEvent(DarkmoonFaire::GameEventId) ? _window.Offset : 3600000);
        }

        void UpdateAI(uint32 /*diff*/) override
        {
            uint64 now = ConcertTime();
            bool active = sGameEventMgr->IsActiveEvent(DarkmoonFaire::GameEventId);
            if (active)
                for (SmartScriptHolder& cue : _cues)
                    if (_window.Crosses(cue.event.minMaxRepeat.min, now))
                        GetScript()->ProcessAction(cue);

            _window = DarkmoonFaire::ConcertWindow(now);
            UpdateStage(active ? _window.Offset : 3600000);
        }

    private:
        void UpdateStage(uint32 offset)
        {
            if (me->GetEntry() == 23830)
                return;

            bool visible = offset >= DarkmoonFaire::GetConcertRevealTime(me->GetEntry()) && offset < 280800;
            if (visible)
                me->RemoveAurasDueToSpell(16380);
            else if (!me->HasAura(16380))
                me->CastSpell(me, 16380, true);

            // Recreate persistent lighting when this actor loads mid-show.
            bool spotlight = me->GetEntry() == 23619 && offset >= 149000 && offset < 213000;
            if (spotlight && !me->HasAura(34126))
                me->CastSpell(me, 34126, true);
            else if (!spotlight)
                me->RemoveAurasDueToSpell(34126);
        }

        DarkmoonFaire::ConcertWindow _window;
        SmartAIEventList _cues;
    };
}

class npc_darkmoon_concert_actor : public CreatureScript
{
public:
    npc_darkmoon_concert_actor() : CreatureScript("npc_darkmoon_concert_actor") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        // Shattrath retains its existing event-driven SmartAI performance.
        if (creature->GetMapId() != DarkmoonFaire::IslandMapId)
            return new SmartAI(creature);
        return new DarkmoonConcertAI(creature);
    }
};

void AddSC_event_darkmoon_concert()
{
    new npc_darkmoon_concert_actor();
}
