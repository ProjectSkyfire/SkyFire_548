/*
 * This file is part of Project SkyFire https://www.projectskyfire.org.
 * See LICENSE.md file for Copyright information.
 */
#include "ScriptMgr.h"
#include "DatabaseEnv.h"
#include "GossipDef.h"
#include "Opcodes.h"
#include "WorldPacket.h"
#include "WorldSession.h"
#include <cstdlib>
#include <iostream>
uint32 realmID = 0;
DatabaseWorkerPool<WorldDatabaseConnection> WorldDatabase;
DatabaseWorkerPool<CharacterDatabaseConnection> CharacterDatabase;
DatabaseWorkerPool<LoginDatabaseConnection> LoginDatabase;
std::map<uint32, std::string> realmNameStore;
void Check(bool ok, char const* message) { if (!ok) { std::cerr << message << '\n'; std::exit(1); } }
class Probe : public GlobalScript
{
public:
    bool blockSend = false, blockReceive = false, replaceOpcode = false;
    unsigned sends = 0, receives = 0, lifecycle = 0;
    uint32 castResult = uint32(SpellCastResult::SPELL_CAST_OK);
    uint32 OnCheckCast(Spell*) override { return castResult; }
    Probe() : GlobalScript("hook_adapter_probe") { }
    bool OnPacketSendFilter(WorldSession*, WorldPacket const&) override { ++sends; return !blockSend; }
    bool OnPacketReceiveFilter(WorldSession*, WorldPacket& packet) override
    {
        ++receives;
        if (replaceOpcode) packet.SetOpcode(CMSG_PING);
        else { packet.clear(); packet << uint32(42); }
        return !blockReceive;
    }
    bool OnTradeAccept(Player*, Player*) override { return false; }
    bool OnSendMail(Player*, uint64) override { return false; }
    bool OnGroupAccept(Group*, Player*) override { return false; }
    void OnSkillChange(Player*, uint32, uint32& value) override { value *= 2; }
    void OnBGStart(Battleground*) override { ++lifecycle; }
    void OnBGEnd(Battleground*, uint32) override { ++lifecycle; }
    void OnBGCreate(Battleground*) override { ++lifecycle; }
    void OnBGDestroy(Battleground*) override { ++lifecycle; }
};
class CastProbe : public GlobalScript
{
public:
    uint32 castResult = uint32(SpellCastResult::SPELL_CAST_OK);
    CastProbe() : GlobalScript("hook_cast_probe") { }
    uint32 OnCheckCast(Spell*) override { return castResult; }
};
class Allow : public GlobalScript
{
public:
    Allow() : GlobalScript("hook_adapter_allow") { }
    void OnSkillChange(Player*, uint32, uint32& value) override { value += 3; }
};
int main()
{
    WorldPacket incoming(CMSG_KEEP_ALIVE, 4);
    Check(sScriptMgr->OnAdapterPacketReceiveFilter(nullptr, incoming), "Empty receive registry blocked native traffic");
    Check(sScriptMgr->OnAdapterTradeAccept(nullptr, nullptr), "Empty registry blocked trade");
    Check(sScriptMgr->OnAdapterSendMail(nullptr, 0), "Empty registry blocked mail");
    Check(sScriptMgr->OnAdapterGroupAccept(nullptr, nullptr), "Empty registry blocked group acceptance");
    Check(sScriptMgr->OnGlobalCheckCast(nullptr) == uint32(SpellCastResult::SPELL_CAST_OK), "Empty cast registry rejected a valid spell");
    auto probe = new Probe();
    new Allow();
    Check(sScriptMgr->OnGlobalCheckCast(nullptr) == uint32(SpellCastResult::SPELL_CAST_OK), "Default hook rejected a valid spell");
    probe->castResult = uint32(SpellCastResult::SPELL_FAILED_NOT_READY);
    Check(sScriptMgr->OnGlobalCheckCast(nullptr) == probe->castResult, "Spell rejection was lost");
    probe->castResult = uint32(SpellCastResult::SPELL_CAST_OK);
    auto later = new CastProbe();
    later->castResult = uint32(SpellCastResult::SPELL_FAILED_BAD_TARGETS);
    Check(sScriptMgr->OnGlobalCheckCast(nullptr) == later->castResult, "Earlier success hid a later spell rejection");
    later->castResult = uint32(SpellCastResult::SPELL_CAST_OK);
    Check(!sScriptMgr->OnAdapterTradeAccept(nullptr, nullptr), "Later allow overrode a trade veto");
    Check(!sScriptMgr->OnAdapterSendMail(nullptr, 0), "Later allow overrode a mail veto");
    Check(!sScriptMgr->OnAdapterGroupAccept(nullptr, nullptr), "Later allow overrode an invite veto");
    uint32 skill = 10;
    sScriptMgr->OnAdapterSkillChange(nullptr, 164, skill);
    Check(skill == 23, "Skill modifications were not passed between handlers");
    Check(sScriptMgr->OnAdapterPacketReceiveFilter(nullptr, incoming), "Payload replacement rejected");
    uint32 body; incoming >> body;
    Check(body == 42, "Incoming replacement payload not retained");
    probe->replaceOpcode = true;
    Check(!sScriptMgr->OnAdapterPacketReceiveFilter(nullptr, incoming), "Opcode replacement bypassed selected-handler validation");
    probe->replaceOpcode = false; probe->blockReceive = true;
    Check(!sScriptMgr->OnAdapterPacketReceiveFilter(nullptr, incoming), "Incoming packet veto was ignored");
    WorldSession session(1, nullptr, AccountTypes::SEC_PLAYER, 4, 0, LOCALE_enUS, 0, false, false, false, false, "", SessionKey{});
    unsigned observed = 0;
    session.SetPacketObserver([&](WorldPacket const&) { ++observed; });
    WorldPacket outgoing(SMSG_NOTIFICATION, 0);
    session.SendPacket(&outgoing);
    Check(observed == 1 && probe->sends == 1, "Native send path failed to dispatch once");
    probe->blockSend = true; session.SendPacket(&outgoing);
    Check(observed == 1 && probe->sends == 2, "Blocked packet reached native observer");
    probe->blockSend = false;
    PlayerMenu menu(&session);
    menu.GetGossipMenu().SetMenuId(33);
    menu.GetGossipMenu().AddMenuItem(1, 0, "Test", 0, 0, "", 0);
    menu.SendGossipMenu(0, 123);
    Check(menu.GetGossipSource() == 123, "Gossip source not recorded");
    menu.SendCloseGossip(); Check(menu.GetGossipSource() == 0, "Closed menu retained an actionable sender");
    menu.SendGossipMenu(0, 456); menu.ClearMenus();
    Check(menu.GetGossipSource() == 0, "Cleared menu retained an actionable sender");
    sScriptMgr->OnAdapterBGCreate(nullptr); sScriptMgr->OnAdapterBGStart(nullptr);
    sScriptMgr->OnAdapterBGEnd(nullptr, 0); sScriptMgr->OnAdapterBGDestroy(nullptr);
    Check(probe->lifecycle == 4, "Battleground lifecycle dispatch missing");
    sScriptMgr->Unload();
    Check(sScriptMgr->OnAdapterTradeAccept(nullptr, nullptr), "Unload retained a veto handler");
    Check(sScriptMgr->OnGlobalCheckCast(nullptr) == uint32(SpellCastResult::SPELL_CAST_OK), "Unloaded cast hooks rejected a valid spell");
    std::cout << "Native hook adapters, vetoes, payload replacement, and gossip lifecycle passed\n";
}
