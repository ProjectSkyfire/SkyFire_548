/*
* This file is part of Project SkyFire https://www.projectskyfire.org.
* See LICENSE.md file for Copyright information
*/

#include "ModulePermissions.h"
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <iterator>

namespace
{
    void Check(bool value, char const* message)
    {
        if (!value) { std::cerr << message << '\n'; std::exit(1); }
    }
    std::vector<rbac::ModulePermissionDefinition> const Alpha = {
        {10000, "alpha command", 1}, {10001, "alpha update", 3}, {10002, "alpha reload", 2}};
    std::vector<rbac::ModulePermissionDefinition> const Beta = {{10100, "beta command", 3}};
    void Register(rbac::ModulePermissionRegistry& registry, std::filesystem::path const& directory)
    {
        Check(registry.Configure(directory), "state directory rejected");
        Check(registry.Register("test-alpha", Alpha), "alpha registration failed");
        Check(registry.Register("test-beta", Beta), "beta registration failed");
    }
}

int main()
{
    auto root = std::filesystem::temp_directory_path() /
        ("skyfire-module-rbac-test-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    Check(!std::filesystem::exists(root), "test directory already exists");
    std::filesystem::create_directory(root);
    Check(rbac::ModulePermissionRegistry::ParseSecurityLevel("0") == 0, "player policy rejected");
    Check(rbac::ModulePermissionRegistry::ParseSecurityLevel("4") == 4, "explicit-only policy rejected");
    for (auto invalid : {"", "-1", "5", "256", "garbage", "1junk", " 1", "1 "})
        Check(!rbac::ModulePermissionRegistry::ParseSecurityLevel(invalid), "malformed policy enabled player access");
    rbac::ModulePermissionRegistry registry;
    Register(registry, root);
    Check(registry.Definitions().size() == 12, "command and default-role definitions missing");
    Check(registry.Defaults(255).empty(), "unknown security level inherited module permissions");
    Check(registry.Defaults(0) == std::vector<std::uint32_t>({10090, 10190}), "default role IDs are unstable");
    Check(!registry.Register("other-module", {{10020, "collision", 3}}), "duplicate ID block accepted");
    Check(!registry.Register("../escape", {{10200, "escape", 3}}), "unsafe module filename accepted");
    Check(!registry.Register("bad-module", {{500, "core collision", 3}}), "core permission range accepted");
    Check(!registry.Register("bad-module", {{10200, "bad default", -1}}), "invalid security accepted");
    Check(!registry.Register("bad-module", {{10290, "reserved role", 1}}), "module replaced a reserved default role");
    Check(!registry.Register("test-alpha", {{10001, "different action", 3}}), "stable permission reassigned");
    Check(registry.Save(42, 10001, -1, true), "global grant failed");
    Check(registry.Save(42, 10001, 2, false), "realm deny failed");
    Check(registry.Save(42, 10002, 1, true), "separate command grant failed");
    Check(registry.AccountPermissions(42, 1).at(10001), "realm denial affected another realm");
    Check(!registry.AccountPermissions(42, 2).at(10001), "realm deny did not beat global grant");
    Check(registry.AccountPermissions(42, 1).at(10002), "denying update removed reload access");
    Check(!registry.Save(0, 10001, 1, true), "invalid account accepted");
    Check(!registry.Save(42, 10001, 0, true), "invalid realm accepted");
    Check(!registry.Save(42, 10201, 1, true), "uninstalled module permission accepted");
    rbac::ModulePermissionRegistry restarted;
    Register(restarted, root);
    Check(!restarted.AccountPermissions(42, 2).at(10001), "deny lost after process restart");
    Check(restarted.AccountPermissions(42, 1).at(10002), "grant lost after process restart");
    Check(restarted.Revoke(42, 10001, 2), "revoke failed");
    Check(!restarted.AccountPermissions(42, 1).count(10001), "revoke retained global override");
    Check(!restarted.AccountPermissions(42, 2).count(10001), "revoke retained realm override");
    auto temporary = root / "test-alpha.permissions.tmp";
    std::filesystem::create_directory(temporary); // Deterministic write failure on Windows and Unix.
    Check(!restarted.Save(42, 10001, 1, true), "failed write reported success");
    Check(!restarted.AccountPermissions(42, 1).count(10001), "failed write changed effective overrides");
    std::filesystem::remove(temporary);
    auto path = root / "test-alpha.permissions";
    std::ifstream original(path, std::ios::binary);
    std::string saved((std::istreambuf_iterator<char>(original)), {});
    original.close();
    { std::ofstream corrupt(path); corrupt << "invalid header\n"; }
    Check(!restarted.Reload(), "corrupt policy file accepted");
    Check(!restarted.IsHealthy(10002), "corrupt module did not fail closed");
    Check(restarted.Defaults(3) == std::vector<std::uint32_t>({10193}), "corrupt policy fell back to privileged defaults");
    Check(restarted.AccountPermissions(42, 1).empty(), "corrupt policy retained account grants");
    Check(!restarted.Save(42, 10001, 1, true), "corrupt policy overwritten with a grant");
    { std::ofstream repaired(path, std::ios::binary); repaired << saved; }
    Check(restarted.Reload(), "repaired policy did not recover");
    Check(restarted.Save(43, 10002, -1, true), "second account grant failed");
    Check(restarted.RemoveAccount(42), "account cleanup failed");
    Check(restarted.Reload(), "cleanup did not persist");
    Check(restarted.AccountPermissions(42, 1).empty(), "deleted account retained module access");
    Check(restarted.AccountPermissions(43, 1).at(10002), "cleanup changed another account's grants");
    Check(!restarted.Configure(root / "different"), "state path changed while running");
    std::filesystem::remove(path);
    std::filesystem::remove(root);
    std::cout << "Module permission persistence, isolation, deny precedence and failure handling passed.\n";
}
