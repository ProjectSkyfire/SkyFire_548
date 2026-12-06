-- Restrict supply crate use to players who still need its quest loot.
UPDATE `gameobject_template` SET `ScriptName`='go_redridge_supply_crate',`data8`=26513
WHERE `entry`=204352 AND `type`=3;
