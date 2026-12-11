# Module-owned RBAC

Modules register stable command permissions at runtime through
`AccountMgr::RegisterModulePermissions`. World database command-help rows cannot replace a module-owned permission ID.
Core command permission overrides keep their existing behavior.
Definitions, default roles, and module
account overrides do not require auth SQL or permission-table rows.

Each module owns one block of 100 IDs in 10000-59999. Command IDs use offsets
0-89; offsets 90-93 are generated default-role bundles for security levels 0-3.
Never reuse an ID for another action. Registration rejects duplicate blocks.

Current blocks:

| Module | Block |
| --- | --- |
| mod-ahbot | 10000-10099 |
| mod-anticheat | 10100-10199 |
| mod-eluna | 10200-10299 |
| mod-playerbots | 10300-10399 |
| mod-qol | 10400-10499 |

Each module documents its command IDs and supplies per-command defaults in its
own config template. Defaults use security levels 0 (player), 1 (moderator),
2 (GM), 3 (administrator), or 4 (explicit grant only). Invalid settings fall
back to explicit grants only. Existing staff defaults are preserved.

`rbac list` includes runtime module permissions. Standard account grant, deny,
and revoke commands work with these IDs, for example:

```text
.rbac account grant USERNAME 10301 -1
.rbac account deny USERNAME 10310 -1
.rbac account revoke USERNAME 10310 -1
```

The first grants playerbot status; the second denies bot population deletion;
the third removes that override and returns to the configured default. Use a
console or an account allowed to administer RBAC. Account security/target
restrictions of the existing RBAC commands still apply.

Module overrides go into `<module>.permissions` under `ModuleRBAC.StatePath`.
The default directory is `module_rbac` beside worldserver.conf. Make the state
directory private and writable by worldserver; include it in config backups.
Use one writer per state directory. State is local to that worldserver; it is
not replicated through auth. Restart after changing the directory. `reload rbac`
reloads module policy files as well as core database definitions. Module config
reloads refresh default-role bundles and invalidate online permission caches.

Files are replaced atomically. A failed save does not change effective access.
Unreadable or malformed files disable that module's permissions until repaired
and reloaded; they never silently restore privileged defaults. Explicit denies
beat default roles and grants, including global grants with realm-specific
denies. Uninstalled modules' IDs are unavailable, while their files remain for
a later reinstall. Account deletion through AccountMgr removes local overrides.

Console access continues to use each command's console flag. The existing
RBAC.FreePermissionMode setting still bypasses RBAC when deliberately enabled.
The `.gear` and `.qol gear` aliases share one action permission. Eluna's
`reload eluna` shortcut checks its own runtime permission before reloading.
