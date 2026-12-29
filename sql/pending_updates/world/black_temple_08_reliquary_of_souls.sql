-- Reliquary of Souls: the essences' texts in the groups the script uses, as TrinityCore has them, the combat trigger's
-- script and the spell script bindings (Aura of Anger moves from the generic spell script to the Reliquary's).
DELETE FROM `creature_text` WHERE `entry` IN (23418, 23419, 23420);
INSERT INTO `creature_text` (`entry`, `groupid`, `id`, `text`, `type`, `language`, `probability`, `emote`, `duration`, `sound`, `comment`) VALUES
(23418, 0, 0, 'Pain and suffering are all that await you!', 14, 0, 100, 0, 0, 11415, 'SUFF_SAY_AGRO'),
(23418, 1, 0, 'Don\'t leave me alone!', 14, 0, 100, 0, 0, 11416, 'SUFF_SAY_SLAY'),
(23418, 1, 1, 'Look at what you made me do!', 14, 0, 100, 0, 0, 11417, 'SUFF_SAY_SLAY2'),
(23418, 1, 2, 'I didn\'t ask for this!', 14, 0, 100, 0, 0, 11418, 'SUFF_SAY_SLAY3'),
(23418, 2, 0, 'The pain is only beginning...', 14, 0, 100, 0, 0, 11419, 'SUFF_SAY_ENRAGE'),
(23418, 3, 0, 'I don\'t want to go back!', 14, 0, 100, 0, 0, 11420, 'SUFF_SAY_RECAP'),
(23418, 4, 0, 'Now what do I do?', 14, 0, 100, 0, 0, 11421, 'SUFF_SAY_AFTER'),
(23418, 5, 0, '%s becomes enraged!', 41, 0, 100, 0, 0, 0, 'SUFF_EMOTE_ENRAGE'),
(23419, 0, 0, 'You can have anything you desire... for a price.', 14, 0, 100, 0, 0, 11408, 'DESI_SAY_FREED'),
(23419, 1, 0, 'Fulfillment is at hand.', 14, 0, 100, 0, 0, 11409, 'DESI_SAY_SLAY1'),
(23419, 1, 1, 'Yes, you\'ll stay with us now...', 14, 0, 100, 0, 0, 11410, 'DESI_SAY_SLAY2'),
(23419, 1, 2, 'Your reach exceeds your grasp.', 14, 0, 100, 0, 0, 11412, 'DESI_SAY_SLAY3'),
(23419, 2, 0, 'Be careful what you wish for.', 14, 0, 100, 0, 0, 11411, 'DESI_SAY_SPEC'),
(23419, 3, 0, 'I won\'t be far!', 14, 0, 100, 0, 0, 11414, 'DESI_SAY_RECAP'),
(23419, 4, 0, 'I\'ll be waiting.', 14, 0, 100, 0, 0, 11413, 'DESI_SAY_AFTER'),
(23420, 0, 0, 'Beware: I live!', 14, 0, 100, 0, 0, 11399, 'ANGER_SAY_FREED'),
(23420, 1, 0, 'So... foolish.', 14, 0, 100, 0, 0, 11400, 'ANGER_SAY_FREED2'),
(23420, 2, 0, 'Enough! No more!', 14, 0, 100, 0, 0, 11402, 'ANGER_SAY_SEETHE'),
(23420, 3, 0, '%s seethes in anger!', 14, 0, 100, 0, 0, 0, 'ANGER_EMOTE_SEETHE'),
(23420, 4, 0, 'On your knees!', 14, 0, 100, 0, 0, 11403, 'ANGER_SAY_SPEC'),
(23420, 5, 0, 'Beware, coward!', 14, 0, 100, 0, 0, 11405, 'ANGER_SAY_SPITE'),
(23420, 6, 0, 'I won\'t... be... ignored!', 14, 0, 100, 0, 0, 11404, 'ANGER_SAY_DEATH');
UPDATE `creature_template` SET `ScriptName` = 'npc_reliquary_combat_trigger' WHERE `entry` = 23417;
DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_gen_aura_of_anger', 'spell_reliquary_of_souls_aura_of_desire', 'spell_reliquary_of_souls_aura_of_anger', 'spell_reliquary_of_souls_submerge', 'spell_reliquary_of_souls_spite', 'spell_reliquary_of_souls_frenzy');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(41350, 'spell_reliquary_of_souls_aura_of_desire'),
(41337, 'spell_reliquary_of_souls_aura_of_anger'),
(28819, 'spell_reliquary_of_souls_submerge'),
(41376, 'spell_reliquary_of_souls_spite'),
(41305, 'spell_reliquary_of_souls_frenzy');
-- Spite's damage is cast by its aura script now.
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` = -41376 AND `spell_effect` = 41377;
