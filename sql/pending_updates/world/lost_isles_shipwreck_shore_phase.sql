-- Match Shipwreck Shore quest actors and escape pods to captured Lost Isles phase 01 (170).
-- The native 67851 arrival aura changes player visibility to this phase.
-- Preserve later copies of Gizmo and all existing positions and spawn settings.
START TRANSACTION;
UPDATE `creature` SET `phaseId`=170 WHERE `map`=648 AND ((`guid`=8185848 AND `id`=36600) OR (`guid`=8185903 AND `id`=35650));
-- Use one existing pod at each distinct position. Overlapping copies remain untouched.
UPDATE `gameobject` SET `phaseId`=170 WHERE `map`=648 AND `id`=195188 AND `guid` IN(263294,263295,263296,263297,263298,263299,263300,263301,263303,263304,263305,263306,263307,263308,263309,263312,263313,263314,263315,263316,263317,263318,263319,263320,263321,263322,263323,263324,263326,263327,263328,263329,263331,263332,263333,263334,263335);
COMMIT;
