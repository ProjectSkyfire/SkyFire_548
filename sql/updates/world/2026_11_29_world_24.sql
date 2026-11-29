-- Register accessory boarding for scripted Twilight Highlands vehicles.
-- Passive transports retain no public spellclick interaction.
INSERT INTO `npc_spellclick_spells` (`npc_entry`,`spell_id`,`cast_flags`,`user_type`) VALUES
(45768,46598,1,0),
(46485,46598,1,0),
(47225,46598,1,0),
(47241,46598,1,0),
(47315,46598,1,0),
(47316,46598,1,0),
(48476,46598,1,0),
(48739,46598,1,0),
(48790,46598,1,0),
(48794,46598,1,0),
(48796,46598,1,0),
(50266,46598,1,0),
(50425,46598,1,0),
(50426,46598,1,0)
ON DUPLICATE KEY UPDATE `spell_id`=VALUES(`spell_id`),`cast_flags`=VALUES(`cast_flags`),`user_type`=VALUES(`user_type`);
UPDATE `creature_template` SET npcflag=1 WHERE entry=47241;
UPDATE `creature_template` SET npcflag=1 WHERE entry=47316;
UPDATE `creature_template` SET npcflag=1 WHERE entry=50426;
