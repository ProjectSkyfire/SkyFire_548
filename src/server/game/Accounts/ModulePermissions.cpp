/*
 * This file is part of Project SkyFire https://www.projectskyfire.org.
 * See LICENSE.md file for Copyright information.
 */
#include "ModulePermissions.h"
#include <algorithm>
#include <charconv>
#include <cstdio>
#include <fstream>
#include <sstream>
#include <system_error>
#ifdef _WIN32
#include <Windows.h>
#else
#include <fcntl.h>
#include <unistd.h>
#endif

namespace rbac
{
    std::optional<int> ModulePermissionRegistry::ParseSecurityLevel(std::string_view value)
    {
        int security = -1;
        auto [end, error] = std::from_chars(value.data(), value.data() + value.size(), security);
        if (error != std::errc() || end != value.data() + value.size() || security < 0 || security > 4)
            return std::nullopt;
        return security;
    }

    bool ModulePermissionRegistry::Fail(std::string message)
    {
        _error = std::move(message);
        return false;
    }

    std::string ModulePermissionRegistry::Error() const
    {
        std::lock_guard lock(_mutex);
        return _error;
    }

    bool ModulePermissionRegistry::Configure(std::filesystem::path directory)
    {
        std::lock_guard lock(_mutex);
        directory = std::filesystem::absolute(directory).lexically_normal();
        if (!_directory.empty() && _directory != directory)
            return Fail("Changing ModuleRBAC.StatePath requires a worldserver restart.");
        _directory = std::move(directory);
        return true;
    }

    bool ModulePermissionRegistry::Register(std::string const& name, std::vector<ModulePermissionDefinition> const& definitions)
    {
        std::lock_guard lock(_mutex);
        if (_directory.empty() || name.empty() || !std::all_of(name.begin(), name.end(), [](char c)
            { return (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-'; }) || definitions.empty())
            return Fail("Invalid module permission registration.");
        Module module;
        module.Block = definitions.front().Id / 100;
        for (auto const& [otherName, other] : _modules)
            if (otherName != name && other.Block == module.Block)
                return Fail("Module permission ID block is already owned by " + otherName);
        for (auto const& definition : definitions)
            if (!IsModulePermission(definition.Id) || definition.Id / 100 != module.Block || definition.Id % 100 >= 90 ||
                definition.Name.empty() || definition.DefaultSecurity < 0 || definition.DefaultSecurity > 4 ||
                !module.Definitions.emplace(definition.Id, definition).second)
                return Fail("Invalid or duplicate permission in " + name);
        auto previous = _modules.find(name);
        if (previous != _modules.end())
        {
            if (previous->second.Block != module.Block)
                return Fail("A module cannot change its permission ID block.");
            for (auto const& [id, definition] : module.Definitions)
            {
                auto old = previous->second.Definitions.find(id);
                if (old != previous->second.Definitions.end() && old->second.Name != definition.Name)
                    return Fail("A module permission ID cannot be reassigned to another command.");
            }
        }
        for (std::uint32_t security = 0; security < 4; ++security)
        {
            auto id = module.Block * 100 + 90 + security;
            module.Definitions.emplace(id, ModulePermissionDefinition{id,
                "Default role: " + name + " security " + std::to_string(security), 4});
        }
        bool loaded = Load(name, module);
        _modules[name] = std::move(module);
        return loaded;
    }

    bool ModulePermissionRegistry::Load(std::string const& name, Module& module)
    {
        module.Healthy = false;
        module.Overrides.clear();
        auto path = _directory / (name + ".permissions");
        std::error_code error;
        auto status = std::filesystem::symlink_status(path, error);
        if (status.type() == std::filesystem::file_type::not_found &&
            (!error || error == std::errc::no_such_file_or_directory))
        {
            module.Healthy = true;
            return true;
        }
        if (error || std::filesystem::is_symlink(status) || !std::filesystem::is_regular_file(status))
            return Fail("Unsafe or unreadable module permission file: " + path.string());
        std::ifstream input(path);
        std::string line;
        if (!input || !std::getline(input, line))
            return Fail("Cannot read module permission file: " + path.string());
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line != "SKYFIRE_MODULE_RBAC 1 " + name)
            return Fail("Invalid module permission file header: " + path.string());
        Records records;
        while (std::getline(input, line))
        {
            if (line.empty() || line == "\r") continue;
            std::istringstream row(line);
            std::uint64_t account, permission;
            std::int64_t realm;
            int granted;
            std::string extra;
            if (!(row >> account >> permission >> realm >> granted) || (row >> extra) ||
                !account || account > UINT32_MAX || permission > UINT32_MAX ||
                permission / 100 != module.Block || (realm != -1 && (realm < 1 || realm > INT32_MAX)) ||
                (granted != 0 && granted != 1) ||
                !records.emplace(Key{std::uint32_t(account), std::uint32_t(permission), std::int32_t(realm)}, granted != 0).second)
                return Fail("Invalid module permission record: " + path.string());
        }
        if (!input.eof()) return Fail("Failed reading module permission file: " + path.string());
        module.Overrides = std::move(records);
        module.Healthy = true;
        return true;
    }

    bool ModulePermissionRegistry::Reload()
    {
        std::lock_guard lock(_mutex);
        bool ok = true;
        for (auto& [name, module] : _modules)
            if (!Load(name, module)) ok = false;
        return ok;
    }

    ModulePermissionRegistry::Module* ModulePermissionRegistry::Owner(std::uint32_t id)
    {
        for (auto& [name, module] : _modules)
            if (module.Definitions.count(id)) return &module;
        return nullptr;
    }
    ModulePermissionRegistry::Module const* ModulePermissionRegistry::Owner(std::uint32_t id) const
    {
        for (auto const& [name, module] : _modules)
            if (module.Definitions.count(id)) return &module;
        return nullptr;
    }
    std::optional<ModulePermissionDefinition> ModulePermissionRegistry::Definition(std::uint32_t id) const
    {
        std::lock_guard lock(_mutex);
        if (auto module = Owner(id)) return module->Definitions.at(id);
        return std::nullopt;
    }
    std::vector<ModulePermissionDefinition> ModulePermissionRegistry::Definitions() const
    {
        std::lock_guard lock(_mutex);
        std::vector<ModulePermissionDefinition> definitions;
        for (auto const& [name, module] : _modules)
            for (auto const& [id, definition] : module.Definitions) definitions.push_back(definition);
        return definitions;
    }
    bool ModulePermissionRegistry::IsHealthy(std::uint32_t id) const
    {
        std::lock_guard lock(_mutex);
        auto module = Owner(id);
        return module && module->Healthy;
    }
    std::vector<std::uint32_t> ModulePermissionRegistry::Defaults(std::uint8_t security) const
    {
        std::lock_guard lock(_mutex);
        std::vector<std::uint32_t> permissions;
        if (security > 3) return permissions;
        for (auto const& [name, module] : _modules)
            if (module.Healthy) permissions.push_back(module.Block * 100 + 90 + security);
        return permissions;
    }
    std::map<std::uint32_t, bool> ModulePermissionRegistry::AccountPermissions(std::uint32_t account, std::int32_t realm) const
    {
        std::lock_guard lock(_mutex);
        std::map<std::uint32_t, bool> permissions;
        for (auto const& [name, module] : _modules)
            if (module.Healthy)
                for (auto const& [key, granted] : module.Overrides)
                    if (std::get<0>(key) == account && (std::get<2>(key) == -1 || std::get<2>(key) == realm) &&
                        module.Definitions.count(std::get<1>(key)))
                    {
                        auto [entry, inserted] = permissions.emplace(std::get<1>(key), granted);
                        if (!inserted) entry->second = entry->second && granted; // Deny wins across scopes.
                    }
        return permissions;
    }

    bool ModulePermissionRegistry::Persist(std::string const& name, Records const& records)
    {
        std::error_code error;
        std::filesystem::create_directories(_directory, error);
        if (error) return Fail("Cannot create module permission directory: " + error.message());
        auto path = _directory / (name + ".permissions");
        auto temporary = _directory / (name + ".permissions.tmp");
        if (std::filesystem::is_symlink(path, error) || std::filesystem::is_symlink(temporary, error))
            return Fail("Refusing a symlink module permission file.");
        std::ofstream output(temporary, std::ios::binary | std::ios::trunc);
        if (!output) return Fail("Cannot write module permission file: " + temporary.string());
        output << "SKYFIRE_MODULE_RBAC 1 " << name << '\n';
        for (auto const& [key, granted] : records)
            output << std::get<0>(key) << ' ' << std::get<1>(key) << ' ' << std::get<2>(key) << ' ' << granted << '\n';
        output.flush();
        bool written = output.good();
        output.close();
        if (!written || output.fail()) return Fail("Cannot finish module permission file: " + temporary.string());
#ifdef _WIN32
        HANDLE file = CreateFileW(temporary.c_str(), GENERIC_WRITE, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        bool synced = file != INVALID_HANDLE_VALUE && FlushFileBuffers(file);
        if (file != INVALID_HANDLE_VALUE) CloseHandle(file);
        if (!synced || !MoveFileExW(temporary.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
            return Fail("Cannot atomically save module permission file: " + path.string());
#else
        int file = ::open(temporary.c_str(), O_WRONLY);
        bool synced = file >= 0 && ::fsync(file) == 0;
        if (file >= 0) ::close(file);
        if (!synced || ::rename(temporary.c_str(), path.c_str()) != 0)
            return Fail("Cannot atomically save module permission file: " + path.string());
#endif
        return true;
    }

    std::optional<bool> ModulePermissionRegistry::Override(std::uint32_t account, std::uint32_t permission, std::int32_t realm) const
    {
        std::lock_guard lock(_mutex);
        auto module = Owner(permission);
        if (!module || !module->Healthy) return std::nullopt;
        auto record = module->Overrides.find(Key{account, permission, realm});
        return record == module->Overrides.end() ? std::nullopt : std::optional<bool>(record->second);
    }

    bool ModulePermissionRegistry::Save(std::uint32_t account, std::uint32_t permission, std::int32_t realm, bool granted)
    {
        std::lock_guard lock(_mutex);
        auto owner = Owner(permission);
        if (!account || (realm != -1 && realm < 1) || !owner || !owner->Healthy)
            return Fail("Invalid account/realm or unavailable module permission.");
        Records records = owner->Overrides;
        records[Key{account, permission, realm}] = granted;
        for (auto const& [name, module] : _modules)
            if (&module == owner)
            {
                if (!Persist(name, records)) return false;
                owner->Overrides = std::move(records);
                return true;
            }
        return false;
    }
    bool ModulePermissionRegistry::Revoke(std::uint32_t account, std::uint32_t permission, std::int32_t realm)
    {
        std::lock_guard lock(_mutex);
        auto owner = Owner(permission);
        if (!account || (realm != -1 && realm < 1) || !owner || !owner->Healthy)
            return Fail("Invalid account/realm or unavailable module permission.");
        Records records = owner->Overrides;
        records.erase(Key{account, permission, -1});
        records.erase(Key{account, permission, realm});
        for (auto const& [name, module] : _modules)
            if (&module == owner)
            {
                if (!Persist(name, records)) return false;
                owner->Overrides = std::move(records);
                return true;
            }
        return false;
    }
    bool ModulePermissionRegistry::RemoveAccount(std::uint32_t account)
    {
        std::lock_guard lock(_mutex);
        for (auto& [name, module] : _modules)
        {
            if (!module.Healthy) return Fail("Repair unreadable module permissions before deleting accounts.");
            Records records = module.Overrides;
            for (auto it = records.begin(); it != records.end(); )
                if (std::get<0>(it->first) == account) it = records.erase(it); else ++it;
            if (records.size() != module.Overrides.size())
            {
                if (!Persist(name, records)) return false;
                module.Overrides = std::move(records);
            }
        }
        return true;
    }
}
