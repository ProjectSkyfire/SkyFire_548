/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "GameObjectAI.h"
#include "Player.h"
#include "TemporarySummon.h"
#include "ObjectAccessor.h"
#include "Chat.h"
#include "JojoReedScene.h"
#include <unordered_map>

namespace
{
constexpr uint32 Jojo = 57638, Reeds = 57636, WoodJojo = 57669, Planks = 57667, StoneJojo = 57670, Blocks = 57668;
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
        explicit AI(Creature* creature) : ScriptedAI(creature), wood(creature->GetEntry() == 55478 || creature->GetEntry() == Planks || creature->GetEntry() == WoodJojo), stone(creature->GetEntry() == 55585 || creature->GetEntry() == Blocks || creature->GetEntry() == StoneJojo), clock(wood,stone) { }
        bool const wood, stone;
        WanderingIsle::JojoClock clock;
        uint64 owner = 0;
        bool ending = false;
        bool CanBeSeenBy(Player const* player) const OVERRIDE
        {
            if (me->GetEntry() == 55021 || me->GetEntry() == 55478 || me->GetEntry() == 55585) return !OwnActor(player, stone ? StoneJojo : wood ? WoodJojo : Jojo);
            // Map insertion precedes IsSummonedBy. The native summoner is already
            // available for the first visibility check, including stationary props.
            return WanderingIsle::JojoOwns(SceneOwner(me), player->GetGUID());
        }
        void IsSummonedBy(Unit* summoner) OVERRIDE
        {
            if (me->GetEntry() == 55021 || me->GetEntry() == 55478 || me->GetEntry() == 55585) return;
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
            me->UpdateObjectVisibility();
        }
        void End(Player* player)
        {
            if (ending) return;
            ending = true;
            if (player)
                if (Creature* reeds = OwnActor(player, stone ? Blocks : wood ? Planks : Reeds)) reeds->DespawnOrUnsummon();
            me->DespawnOrUnsummon();
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (me->GetEntry() != (stone ? StoneJojo : wood ? WoodJojo : Jojo) || ending) return;
            Player* player = ObjectAccessor::GetPlayer(*me, owner);
            if (!player || !player->IsAlive() || player->GetMapId() != 860) { End(player); return; }
            clock.Advance(diff);
            WanderingIsle::JojoAction action;
            while (clock.Pop(action))
                switch (action)
                {
                    case WanderingIsle::JojoAction::Talk:
                        me->HandleEmoteCommand(EMOTE_ONESHOT_TALK);
                        break;
                    case WanderingIsle::JojoAction::Boast:
                        if (!wood && !stone) me->HandleEmoteCommand(EMOTE_ONESHOT_TALK);
                        Say(me, player, stone ?
                            "These are the densest stones across all of Shen-zin Su, yet they are as nothing before my mighty head." : wood ?
                            "Our crafters build the finest wooden planks.  They would weather the most brutal of storms.  But they are as water before the storm of my crushing skull." :
                            "The reeds of the Singing Pools are the hardest in all of the land, but they are as air before my mighty brow.");
                        break;
                    case WanderingIsle::JojoAction::Step:
                        if (stone) me->GetMotionMaster()->MovePoint(1,1077.31f,4179.94f,205.77373f);
                        else if (wood) me->GetMotionMaster()->MovePoint(1,599.215f,3132.27f,89.06574f);
                        else me->GetMotionMaster()->MovePoint(1,1039.19f,3284.26f,129.3971f);
                        break;
                    case WanderingIsle::JojoAction::Headbash:
                        if (Creature* reeds = OwnActor(player, stone ? Blocks : wood ? Planks : Reeds))
                        {
                            me->SetFacingToObject(reeds);
                            me->CastSpell(me,stone ? 129294 : wood ? 129293 : 129272,false); // Native missile triggers the matching stack impact.
                        }
                        break;
                    case WanderingIsle::JojoAction::Bow:
                        me->HandleEmoteCommand(EMOTE_ONESHOT_BOW);
                        break;
                    case WanderingIsle::JojoAction::Prove:
                        if (!wood && !stone) me->HandleEmoteCommand(EMOTE_ONESHOT_BOW);
                        Say(me, player, stone ? "Any who yet doubt my strength are simply foolish." : wood ? "Nothing made by pandaren hands can withstand me." : "Many have tested my claim, and I yet stand proven.");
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
    explicit JojoScene(char const* name) : CreatureScript(name) { }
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
            uint32 material = GetSpellInfo()->Id == 108846 ? Blocks : GetSpellInfo()->Id == 108831 ? Planks : Reeds;
            targets.remove_if([owner,material](WorldObject* object)
            {
                Creature* actor = object->ToCreature();
                return !actor || actor->GetEntry() != material || !WanderingIsle::JojoOwns(owner,SceneOwner(actor));
            });
        }
        void Register() OVERRIDE
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(Script::Filter,EFFECT_0,TARGET_UNIT_DEST_AREA_ENTRY);
        }
    };
public:
    explicit JojoImpact(char const* name) : SpellScriptLoader(name) { }
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(); }
};

class JojoDestination : public SpellScriptLoader
{
    class Script : public SpellScript
    {
        PrepareSpellScript(Script);
        Targets const destinationType;
    public:
        explicit Script(Targets target) : destinationType(target) { }
    private:
        void Select(SpellDestination& destination)
        {
            if (GetCaster()->GetMapId() != 860) return;
            Position position;
            if (GetSpellInfo()->Id == 108786) position.Relocate(1038.5538f,3286.3855f,128.1765f,4.921828f);
            else if (GetSpellInfo()->Id == 108808) position.Relocate(1039.4913f,3283.111f,129.5231f,1.815142f);
            else if (GetSpellInfo()->Id == 108827) position.Relocate(601.6198f,3132.89f,88.097603f,3.3161256f);
            else if (GetSpellInfo()->Id == 108847) position.Relocate(1075.6024f,4177.9688f,204.62984f,0.7853982f);
            else if (GetSpellInfo()->Id == 108845) position.Relocate(1078.0868f,4180.6807f,205.88479f,3.8920841f);
            else position.Relocate(598.3958f,3132.111f,89.17931f,0.12217305f);
            destination.Relocate(position);
        }
        void Register() OVERRIDE
        {
            // Registration also runs during startup, before a spell instance exists.
            OnDestinationTargetSelect += SpellDestinationTargetSelectFn(Script::Select,EFFECT_0,destinationType);
        }
    };
    Targets const destinationType;
public:
    JojoDestination(char const* name, Targets target) : SpellScriptLoader(name), destinationType(target) { }
    SpellScript* GetSpellScript() const OVERRIDE { return new Script(destinationType); }
};

class WisdomScroll : public GameObjectScript
{
    struct AI : GameObjectAI
    {
        explicit AI(GameObject* object) : GameObjectAI(object) { }
        WanderingIsle::ScrollBurnClock burn;
        void OnStateChanged(uint32 state, Unit* user) OVERRIDE
        {
            // Native goober use handles eligibility, animation and credit.
            if (state==uint32(LootState::GO_ACTIVATED) && user && user->ToPlayer() &&
                user->ToPlayer()->GetQuestStatus(29778)==QUEST_STATUS_INCOMPLETE) burn.Start();
        }
        void UpdateAI(uint32 diff) OVERRIDE
        {
            if (!burn.Advance(diff)) return;
            // Retail sends the scroll model's burn/despawn animation about one
            // second after use. Keep its normal two-minute spawn delay.
            go->SendObjectDeSpawnAnim(go->GetGUID());
            go->RemoveFlag(GAMEOBJECT_FIELD_FLAGS,GO_FLAG_IN_USE);
            go->SetGoState(GOState::GO_STATE_READY);
            go->SetLootState(LootState::GO_READY);
            go->ForcedDespawn();
        }
    };
public:
    WisdomScroll() : GameObjectScript("go_defaced_wisdom_scroll") { }
    GameObjectAI* GetAI(GameObject* object) const OVERRIDE { return new AI(object); }
};

class JojoVisibility : public PlayerScript
{
    struct State { uint32 timer = 0; uint8 personal = 0; };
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
        uint8 personal = (OwnActor(player, Jojo) ? 1 : 0) | (OwnActor(player, WoodJojo) ? 2 : 0) | (OwnActor(player, StoneJojo) ? 4 : 0);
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
    new JojoScene("npc_jojo_reed_scene");
    new JojoScene("npc_jojo_wood_scene");
    new JojoScene("npc_jojo_stone_scene");
    new JojoImpact("spell_jojo_reed_impact");
    new JojoImpact("spell_jojo_wood_impact");
    new JojoImpact("spell_jojo_stone_impact");
    new JojoDestination("spell_jojo_reed_destination",TARGET_DEST_NEARBY_ENTRY_OR_DB);
    new JojoDestination("spell_jojo_wood_destination",TARGET_DEST_NEARBY_ENTRY);
    new JojoDestination("spell_jojo_stone_destination",TARGET_DEST_NEARBY_ENTRY);
    new WisdomScroll();
    new JojoVisibility();
}
