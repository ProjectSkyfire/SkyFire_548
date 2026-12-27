/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "AccountMgr.h"
#include "Config.h"
#include "Chat.h"
#include "DatabaseEnv.h"
#include "World.h"
#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>

uint32 realmID = 1;
DatabaseWorkerPool<WorldDatabaseConnection> WorldDatabase;
DatabaseWorkerPool<CharacterDatabaseConnection> CharacterDatabase;
DatabaseWorkerPool<LoginDatabaseConnection> LoginDatabase;
std::map<uint32, std::string> realmNameStore;

namespace
{
    void Check(bool value, char const* message)
    {
        if (!value) { std::cerr << message << '\n'; std::exit(1); }
    }
    unsigned UpdateRuns = 0, ReloadRuns = 0;
    bool UpdateCommand(ChatHandler*, char const*) { ++UpdateRuns; return true; }
    bool ReloadCommand(ChatHandler*, char const*) { ++ReloadRuns; return true; }
    class CommandProbe : public ChatHandler
    {
    public:
        explicit CommandProbe(rbac::RBACData& data) : ChatHandler(), _data(data) { }
        bool HasPermission(uint32 permission) const override { return _data.HasPermission(permission); }
        void SendSysMessage(char const*) override { }
        using ChatHandler::SetDataForCommandInTable;
        bool Run(std::vector<ChatCommand> const& table, char const* command)
        {
            return ExecuteCommandInTable(table, command, command);
        }
    private:
        rbac::RBACData& _data;
    };

    uint64 ModuleAuthRows()
    {
        auto result = LoginDatabase.Query("SELECT COUNT(*) FROM rbac_permissions WHERE id BETWEEN 55000 AND 55099");
        Check(bool(result), "cannot inspect auth permission definitions");
        return result->Fetch()[0].GetUInt64();
    }
}

int main()
{
    // Optional integration fixture: auth is read only; all mutations use this test's private files.
    char const* login = std::getenv("SKYFIRE_MODULE_RBAC_TEST_LOGIN");
    if (!login) { std::cout << "Set SKYFIRE_MODULE_RBAC_TEST_LOGIN to run the auth-read integration fixture.\n"; return 77; }
    auto root = std::filesystem::temp_directory_path() /
        ("skyfire-module-rbac-integration-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    Check(!std::filesystem::exists(root), "integration test directory already exists");
    std::filesystem::create_directory(root);
    auto config = root / "worldserver.conf";
    { std::ofstream file(config); file << "[worldserver]\nModuleRBAC.StatePath = \"" << root.generic_string() << "\"\n"; }
    Check(sConfigMgr->LoadInitial(config.string().c_str()), "cannot load integration config");
    sWorld->setIntConfig(WorldIntConfigs::CONFIG_RBAC_FREE_PERMISSION_MODE, 0);
    Check(LoginDatabase.Open(std::string(login), 1, 1), "cannot open auth-read integration connection");
    Check(ModuleAuthRows() == 0, "test module IDs already exist in auth");
    sAccountMgr->LoadRBAC();
    Check(sAccountMgr->RegisterModulePermissions("rbac-integration", {
        {55000, "test module root", 3}, {55001, "test module update", 3},
        {55002, "test module reload", 3}, {55003, "test explicit command", 4}}), "module registration failed");
    constexpr uint32 Account = 4294967288u;
    auto Ok = rbac::RBACCommandResult::RBAC_OK;
    rbac::RBACData admin(Account, "module-test", 1, 3);
    admin.LoadFromDB();
    Check(admin.HasPermission(55001) && admin.HasPermission(55002), "module defaults did not expand");
    Check(!admin.HasPermission(55003), "explicit-only command inherited a default grant");
    Check(admin.DenyPermission(55001, 1) == Ok, "cannot deny a command inherited from the default role");
    Check(!admin.HasPermission(55001) && admin.HasPermission(55002), "deny did not isolate one command");
    std::vector<ChatCommand> commands = {
        {"update", 55001, true, &UpdateCommand, ""}, {"reload", 55002, true, &ReloadCommand, ""}};
    CommandProbe dispatcher(admin);
    Check(!dispatcher.Run(commands, "update") && UpdateRuns == 0, "dispatcher executed a denied module command");
    Check(dispatcher.Run(commands, "reload") && ReloadRuns == 1, "dispatcher blocked an independent permitted command");
    Check(CommandProbe::SetDataForCommandInTable(commands, "update", 371, "updated help", "update"), "module help override failed");
    Check(commands[0].Permission == 55001 && commands[0].Help == "updated help", "world DB override replaced module-owned RBAC");
    std::vector<ChatCommand> coreCommand = {{"core", 371, true, &UpdateCommand, ""}};
    Check(CommandProbe::SetDataForCommandInTable(coreCommand, "core", 725, "core help", "core"), "core override rejected");
    Check(coreCommand[0].Permission == 725, "core command override behavior changed");

    Check(admin.GrantPermission(55003, -1) == Ok, "explicit global grant failed");
    Check(admin.HasPermission(55003), "explicit global grant not effective");
    Check(admin.DenyPermission(55003, 2) == Ok, "realm denial of a global grant failed");
    Check(admin.HasPermission(55003), "another realm's deny changed this realm");
    rbac::RBACData otherRealm(Account, "module-test", 2, 3);
    otherRealm.LoadFromDB();
    Check(!otherRealm.HasPermission(55003), "realm deny did not override global grant");
    Check(otherRealm.HasPermission(55001), "local command deny leaked into another realm");
    sAccountMgr->LoadRBAC();
    rbac::RBACData reloaded(Account, "module-test", 1, 3);
    reloaded.LoadFromDB();
    Check(!reloaded.HasPermission(55001) && reloaded.HasPermission(55002), "RBAC reload lost module policy");
    Check(reloaded.RevokePermission(55001, 1) == Ok && reloaded.HasPermission(55001), "revoke did not restore configured default");
    Check(reloaded.RevokePermission(55003, 2) == Ok && !reloaded.HasPermission(55003), "revoke did not remove global and selected-realm overrides");
    auto temporary = root / "rbac-integration.permissions.tmp";
    std::filesystem::create_directory(temporary);
    Check(reloaded.DenyPermission(55001, 1) == rbac::RBACCommandResult::RBAC_SAVE_FAILED, "write failure reported success");
    Check(reloaded.HasPermission(55001), "write failure changed effective permissions");
    std::filesystem::remove(temporary);
    Check(ModuleAuthRows() == 0, "module definitions were inserted into auth");
    auto grants = LoginDatabase.Query("SELECT COUNT(*) FROM rbac_account_permissions WHERE accountId=4294967288 AND permissionId BETWEEN 55000 AND 55099");
    Check(bool(grants) && grants->Fetch()[0].GetUInt64() == 0, "module grants were inserted into auth");
    Check(sAccountMgr->GetModulePermissions().RemoveAccount(Account), "module account cleanup failed");
    LoginDatabase.Close();
    std::filesystem::remove(root / "rbac-integration.permissions");
    std::filesystem::remove(config);
    std::filesystem::remove(root);
    std::cout << "Actual RBACData grant/deny/revoke, default roles, realm isolation and auth independence passed.\n";
}
