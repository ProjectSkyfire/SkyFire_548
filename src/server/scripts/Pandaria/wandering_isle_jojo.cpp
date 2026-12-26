/* Project SkyFire - see LICENSE.md. */
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "Player.h"
#include "TemporarySummon.h"
#include "ObjectAccessor.h"
#include "Chat.h"
#include "JojoReedScene.h"
#include <unordered_map>

namespace
{
constexpr uint32 Jojo = 57638, Reeds = 57636;
Creature* OwnActor(Player const* player, uint32 entry)
{
    for (TempSummon* actor : player->GetSummons())
        if (actor && actor->GetEntry() == entry && actor->IsInWorld() && actor->IsAlive()) return actor;
    return nullptr;
}
uint64 SceneOwner(Creature* actor)
{
    TempSummon* summon = actor ? actor->ToTempSummon() : nullptr;
    return summon ? summon->GetSummonerGUID() : 0;
}
void Say(Creature* actor, Player* player, char const* text)
{
    WorldPacket packet;
    ChatHandler::BuildChatPacket(packet, ChatMsg::CHAT_MSG_MONSTER_SAY, Language::LANG_UNIVERSAL, actor, player, text);
    player->SendDirectMessage(&packet);
}

class JojoScene : public CreatureScript
{
    struct AI : ScriptedAI
    {
        explicit AI(Creature* creature) : ScriptedAI(creature) { }
        WanderingIsle::JojoClock clock;
        uint64 owner = 0;
        bool ending = false;
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            if (me->GetEntry() == 55021) return !OwnActor(player, Jojo);
            return WanderingIsle::JojoOwns(owner, player->GetGUID());
        }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            if (me->GetEntry() == 55021) return;
            Player* player = summoner ? summoner->ToPlayer() : nullptr;
            if (!player || player->GetMapId() != 860) { me->DespawnOrUnsummon(); return; }
            owner = player->GetGUID();
            // Replaying the scene must not leave another private actor behind.
            std::list<TempSummon*> old = player->GetSummons();
            for (TempSummon* actor : old)
                if (actor != me && actor->GetEntry() == me->GetEntry()) actor->DespawnOrUnsummon();
            me->SetReactState(REACT_PASSIVE);
            me->GetMotionMaster()->Clear();
            me->GetMotionMaster()->MoveIdle();
            me->SetWalk(true);
            me->setActive(true);
            me->DespawnOrUnsummon(180000);
        }
        void End(Player* player)
        {
            if (ending) return;
            ending = true;
            if (player)
                if (Creature* reeds = OwnActor(player, Reeds)) reeds->DespawnOrUnsummon();
            me->DespawnOrUnsummon();
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (me->GetEntry() != Jojo || ending) return;
            Player* player = ObjectAccessor::GetPlayer(*me, owner);
            if (!player || !player->IsAlive() || player->GetMapId() != 860) { End(player); return; }
            clock.Advance(diff);
            WanderingIsle::JojoAction action;
            while (clock.Pop(action))
                switch (action)
                {
                    case WanderingIsle::JojoAction::Boast:
                        me->HandleEmoteCommand(EMOTE_ONESHOT_TALK);
                        Say(me, player, "The reeds of the Singing Pools are the hardest in all of the land, but they are as air before my mighty brow.");
                        break;
                    case WanderingIsle::JojoAction::Step:
                        me->GetMotionMaster()->MovePoint(1,1039.19f,3284.26f,129.3971f);
                        break;
                    case WanderingIsle::JojoAction::Headbash:
                        if (Creature* reeds = OwnActor(player, Reeds))
                        {
                            me->SetFacingToObject(reeds);
                            me->CastSpell(me,129272,false); // Native missile triggers impact 108798.
                        }
                        break;
                    case WanderingIsle::JojoAction::Prove:
                        me->HandleEmoteCommand(EMOTE_ONESHOT_BOW);
                        Say(me, player, "Many have tested my claim, and I yet stand proven.");
                        break;
                    case WanderingIsle::JojoAction::Follow:
                        // The capture retains the personal Jojo as a follower
                        // after the demonstration, until the native summon expires.
                        me->GetMotionMaster()->MoveFollow(player,2.0f,0.0f);
                        break;
                    case WanderingIsle::JojoAction::End:
                        End(player);
                        return;
                }
        }
    };
public:
    JojoScene() : CreatureScript("npc_jojo_reed_scene") { }
    CreatureAI* GetAI(Creature* creature) const OVERRIDE { return new AI(creature); }
};

class JojoImpact : public SpellScriptLoader
{
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        void Filter(std::list<WorldObject*>& targets)
        {
            Creature* caster = GetCaster()->ToCreature();
            uint64 owner = SceneOwner(caster);
            targets.remove_if([owner](WorldObject* object)
            {
                Creature* actor = object->ToCreature();
                return !actor || actor->GetEntry() != Reeds || !WanderingIsle::JojoOwns(owner,SceneOwner(actor));
            });
        }
        void Register() OVERRIDE
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(Script::Filter,EFFECT_0,TARGET_UNIT_DEST_AREA_ENTRY);
        }
    };
public:
    JojoImpact() : SpellScriptLoader("spell_jojo_reed_impact") { }
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class JojoDestination : public SpellScriptLoader
{
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        void Select(SpellDestination& destination)
        {
            if (GetCaster()->GetMapId() != 860) return;
            Position position;
            if (GetSpellInfo()->Id == 108786) position.Relocate(1038.5538f,3286.3855f,128.1765f,4.921828f);
            else position.Relocate(1039.4913f,3283.111f,129.5231f,1.815142f);
            destination.Relocate(position);
        }
        void Register() OVERRIDE
        {
            OnDestinationTargetSelect += SpellDestinationTargetSelectFn(Script::Select,EFFECT_0,TARGET_DEST_NEARBY_ENTRY_OR_DB);
        }
    };
public:
    JojoDestination() : SpellScriptLoader("spell_jojo_reed_destination") { }
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class JojoVisibility : public PlayerScript
{
    struct State { uint32 timer = 0; bool personal = false; };
    std::unordered_map<uint64, State> states;
public:
    JojoVisibility() : PlayerScript("player_jojo_reed_scene") { }
    void OnLogout(Player* player) OVERRIDE { states.erase(player->GetGUID()); }
    void OnUpdate(Player* player, uint32 diff) OVERRIDE
    {
        if (player->GetMapId() != 860) return;
        State& state = states[player->GetGUID()];
        if (state.timer > diff) { state.timer -= diff; return; }
        state.timer = 250;
        bool personal = OwnActor(player, Jojo) != nullptr;
        if (personal != state.personal)
        {
            state.personal = personal;
            player->UpdateObjectVisibility();
        }
    }
};
}
void AddSC_jojo_reed_scene()
{
    new JojoScene();
    new JojoImpact();
    new JojoDestination();
    new JojoVisibility();
}
