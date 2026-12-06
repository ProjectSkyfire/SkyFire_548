-- Allow interaction with the quest documents; preserve other object flags and loot rules.
UPDATE `gameobject_template` SET `flags`=`flags` & ~4
WHERE `entry` IN(204345,204346,204347) AND `type`=3;
