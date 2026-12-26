-- Temple story phases from the build 18019 capture and the client Phase.dbc.
-- Server groups 9004700/9004701 compose existing client cosmetic stages;
-- GetPhasesForGroup resolves them for both world objects and remote quest POIs.
UPDATE `creature` SET `phaseId` = 0, `phaseGroup` = 9004700
WHERE `guid` = 224262 AND `id` = 54786 AND `map` = 860;
UPDATE `creature` SET `phaseId` = 0, `phaseGroup` = 9004701
WHERE `guid` = 225652 AND `id` = 54786 AND `map` = 860;

UPDATE `creature` SET `phaseId` = 1027, `phaseGroup` = 0
WHERE `guid` = 225650 AND `id` = 60917 AND `map` = 860;
UPDATE `creature` SET `phaseId` = 1028, `phaseGroup` = 0
WHERE `guid` = 225651 AND `id` = 60918 AND `map` = 860;
UPDATE `creature` SET `phaseId` = 1029, `phaseGroup` = 0
WHERE `guid` = 225653 AND `id` = 60919 AND `map` = 860;
UPDATE `creature` SET `phaseId` = 1030, `phaseGroup` = 0
WHERE `guid` = 226070 AND `id` = 60920 AND `map` = 860;

-- Elder's personal visibility also waits for Master Shang Xi's farewell.
UPDATE `creature` SET `phaseId` = 1327, `phaseGroup` = 0
WHERE `guid` = 226069 AND `id` = 56012 AND `map` = 860;
UPDATE `creature_template` SET `ScriptName` = 'npc_temple_elder_shaopai'
WHERE `entry` = 56012;

-- These copies belong to the return after healing Shen-zin Su. Delora's
-- earlier shipwreck-camp placement and every legacy class-phase copy remain.
UPDATE `creature` SET `phaseId` = 545, `phaseGroup` = 0
WHERE `map` = 860 AND ((`guid` = 223829 AND `id` = 55944)
 OR (`guid` = 223830 AND `id` = 57720)
 OR (`guid` = 223831 AND `id` = 57721)
 OR (`guid` = 223832 AND `id` = 56013)
 OR (`guid` = 223833 AND `id` = 64593));
