-- Demonic Rebirth: the buff starts the cooldown marker that stops the next death from giving it again
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` = 88448 AND `spell_effect` = 89140;
INSERT INTO `spell_linked_spell` (`spell_trigger`, `spell_effect`, `type`, `comment`) VALUES
(88448, 89140, 0, 'Demonic Rebirth - Demonic Rebirth: Cooldown');
