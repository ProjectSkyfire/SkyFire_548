/*
 * This file is part of Project SkyFire https://www.projectskyfire.org.
 * See LICENSE.md file for Copyright information.
 */
#ifndef SKYFIRE_MODULE_PERMISSIONS_H
#define SKYFIRE_MODULE_PERMISSIONS_H

#include <cstdint>
#include <filesystem>
#include <map>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <tuple>
#include <vector>

namespace rbac
{
    struct ModulePermissionDefinition
    {
        std::uint32_t Id;
        std::string Name;
        int DefaultSecurity;
    };

    // Definitions and account overrides belong to installed modules, never to auth SQL.
    // One stable block of 100 IDs per module. IDs must never be reassigned to new actions.
    class ModulePermissionRegistry
    {
    public:
        static std::optional<int> ParseSecurityLevel(std::string_view value);
        static bool IsModulePermission(std::uint32_t id) { return id >= 10000 && id < 60000; }
        bool Configure(std::filesystem::path directory);
        bool Register(std::string const& module, std::vector<ModulePermissionDefinition> const& definitions);
        bool Reload();
        std::optional<ModulePermissionDefinition> Definition(std::uint32_t id) const;
        std::vector<ModulePermissionDefinition> Definitions() const;
        bool IsHealthy(std::uint32_t id) const;
        std::vector<std::uint32_t> Defaults(std::uint8_t security) const;
        std::map<std::uint32_t, bool> AccountPermissions(std::uint32_t account, std::int32_t realm) const;
        std::optional<bool> Override(std::uint32_t account, std::uint32_t permission, std::int32_t realm) const;
        bool Save(std::uint32_t account, std::uint32_t permission, std::int32_t realm, bool granted);
        bool Revoke(std::uint32_t account, std::uint32_t permission, std::int32_t realm);
        bool RemoveAccount(std::uint32_t account);
        std::string Error() const;

    private:
        using Key = std::tuple<std::uint32_t, std::uint32_t, std::int32_t>;
        using Records = std::map<Key, bool>;
        struct Module
        {
            std::uint32_t Block = 0;
            bool Healthy = true;
            std::map<std::uint32_t, ModulePermissionDefinition> Definitions;
            Records Overrides;
        };
        bool Load(std::string const& name, Module& module);
        bool Persist(std::string const& name, Records const& records);
        bool Fail(std::string message);
        Module* Owner(std::uint32_t permission);
        Module const* Owner(std::uint32_t permission) const;
        mutable std::mutex _mutex;
        std::filesystem::path _directory;
        std::map<std::string, Module> _modules;
        std::string _error;
    };
}
#endif
