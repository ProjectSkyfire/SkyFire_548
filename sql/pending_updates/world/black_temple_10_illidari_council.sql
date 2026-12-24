-- Illidari Council: texts as TrinityCore has them, the council controller's and Veras' vanish effect's scripts, the spell
-- script bindings (Reflective Shield moves from the old Lady Malande script to the council's) and the spell targets.
DELETE FROM `creature_text` WHERE `entry` IN (22949, 22950, 22951, 22952);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(22949, 0, 0, 'I have better things to do...', 14, 0, 100, 0, 0, 11422, 'council gath AGGRO'),
(22949, 1, 0, 'Enough games!', 14, 0, 100, 0, 0, 11428, 'council gath ENRAGE'),
(22949, 2, 0, 'Enjoy your final moments.', 14, 0, 100, 0, 0, 11426, 'council gath SPECIAL1'),
(22949, 2, 1, 'You are MINE!', 14, 0, 100, 0, 0, 11427, 'council gath SPECIAL2'),
(22949, 3, 0, 'Selama am\'oronor!', 14, 0, 100, 0, 0, 11423, 'council gath SLAY'),
(22949, 4, 0, 'Well done!', 14, 0, 100, 0, 0, 11424, 'council gath SLAY_COMT'),
(22949, 5, 0, 'Lord Illidan, I...', 14, 0, 100, 0, 0, 11425, 'council gath DEATH'),
(22950, 0, 0, 'Common... such a crude language. Bandal!', 14, 0, 100, 0, 0, 11440, 'council zere AGGRO'),
(22950, 1, 0, 'Shal\'mor sinabanal!', 14, 0, 100, 0, 0, 11446, 'council zere ENRAGE'),
(22950, 2, 0, 'Diel fin\'al.', 14, 0, 100, 0, 0, 11444, 'council zere SPECIAL1'),
(22950, 2, 1, 'Sha\'amoor ara mashal?', 14, 0, 100, 0, 0, 11445, 'council zere SPECIAL2'),
(22950, 3, 0, 'Shorel\'aran.', 14, 0, 100, 0, 0, 11441, 'council zere SLAY'),
(22950, 4, 0, 'Belesa menoor!', 14, 0, 100, 0, 0, 11442, 'council zere SLAY_COMT'),
(22950, 5, 0, 'Diel ma\'ahn... orindel\'o.', 14, 0, 100, 0, 0, 11443, 'council zere DEATH'),
(22951, 0, 0, 'Flee or die!', 14, 0, 100, 0, 0, 11482, 'council mala AGGRO'),
(22951, 1, 0, 'For Quel\'Thalas! For the Sunwell!', 14, 0, 100, 0, 0, 11488, 'council mala ENRAGE'),
(22951, 2, 0, 'No second chances!', 14, 0, 100, 0, 0, 11486, 'council mala SPECIAL1'),
(22951, 2, 1, 'I\'m full of surprises!', 14, 0, 100, 0, 0, 11487, 'council mala SPECIAL2'),
(22951, 3, 0, 'My work is done.', 14, 0, 100, 0, 0, 11483, 'council mala SLAY'),
(22951, 4, 0, 'As it should be.', 14, 0, 100, 0, 0, 11484, 'council mala SLAY_COMT'),
(22951, 5, 0, 'Destiny... awaits.', 14, 0, 100, 0, 0, 11485, 'council mala DEATH'),
(22952, 0, 0, 'You wish to test me?', 14, 0, 100, 0, 0, 11524, 'council vera AGGRO'),
(22952, 1, 0, 'You wish to kill me? You first!', 14, 0, 100, 0, 0, 11530, 'council vera ENRAGE'),
(22952, 2, 0, 'You\'re not cut out for this.', 14, 0, 100, 0, 0, 11528, 'council vera SPECIAL1'),
(22952, 2, 1, 'Anar\'alah belore!', 14, 0, 100, 0, 0, 11529, 'council vera SPECIAL2'),
(22952, 3, 0, 'Valiant effort.', 14, 0, 100, 0, 0, 11525, 'council vera SLAY'),
(22952, 4, 0, 'A glorious kill!', 14, 0, 100, 0, 0, 11526, 'council vera SLAY_COMT'),
(22952, 5, 0, 'You got... lucky.', 14, 0, 100, 0, 0, 11527, 'council vera DEATH');
UPDATE `creature_template` SET `ScriptName` = 'boss_illidari_council' WHERE `entry` = 23426;
UPDATE `creature_template` SET `ScriptName` = 'npc_veras_vanish_effect' WHERE `entry` = 23451;
-- TrinityCore gives the council voice trigger no script; the instance only records it.
UPDATE `creature_template` SET `ScriptName` = '' WHERE `entry` = 23499;
DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_boss_lady_malande_shield', 'spell_illidari_council_balance_of_power', 'spell_illidari_council_deadly_poison', 'spell_illidari_council_deadly_strike', 'spell_illidari_council_empyreal_balance', 'spell_illidari_council_empyreal_equivalency', 'spell_illidari_council_judgement', 'spell_illidari_council_reflective_shield', 'spell_illidari_council_seal', 'spell_illidari_council_vanish', 'spell_illidari_dampen_magic');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(41341, 'spell_illidari_council_balance_of_power'),
(41485, 'spell_illidari_council_deadly_poison'),
(41480, 'spell_illidari_council_deadly_strike'),
(41499, 'spell_illidari_council_empyreal_balance'),
(41333, 'spell_illidari_council_empyreal_equivalency'),
(41467, 'spell_illidari_council_judgement'),
(41475, 'spell_illidari_council_reflective_shield'),
(41469, 'spell_illidari_council_seal'),
(41459, 'spell_illidari_council_seal'),
(41476, 'spell_illidari_council_vanish'),
(41478, 'spell_illidari_dampen_magic');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (41333, 41342, 41499);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 41333, 0, 0, 31, 0, 3, 22950, 0, 0, 0, 0, '', 'Empyreal Equivalency - Effect 0 hits High Nethermancer Zerevor'),
(13, 1, 41333, 0, 1, 31, 0, 3, 22949, 0, 0, 0, 0, '', 'Empyreal Equivalency - Effect 0 hits Gathios the Shatterer'),
(13, 1, 41333, 0, 2, 31, 0, 3, 22951, 0, 0, 0, 0, '', 'Empyreal Equivalency - Effect 0 hits Lady Malande'),
(13, 1, 41333, 0, 3, 31, 0, 3, 22952, 0, 0, 0, 0, '', 'Empyreal Equivalency - Effect 0 hits Veras Darkshadow'),
(13, 1, 41342, 0, 0, 31, 0, 3, 23426, 0, 0, 0, 0, '', 'Shared Rule - Effect 0 hits The Illidari Council'),
(13, 1, 41499, 0, 0, 31, 0, 3, 22950, 0, 0, 0, 0, '', 'Empyreal Balance - Effect 0 hits High Nethermancer Zerevor'),
(13, 1, 41499, 0, 1, 31, 0, 3, 22949, 0, 0, 0, 0, '', 'Empyreal Balance - Effect 0 hits Gathios the Shatterer'),
(13, 1, 41499, 0, 2, 31, 0, 3, 22951, 0, 0, 0, 0, '', 'Empyreal Balance - Effect 0 hits Lady Malande'),
(13, 1, 41499, 0, 3, 31, 0, 3, 22952, 0, 0, 0, 0, '', 'Empyreal Balance - Effect 0 hits Veras Darkshadow');
