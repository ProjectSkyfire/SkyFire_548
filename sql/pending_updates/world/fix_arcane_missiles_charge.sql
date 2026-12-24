-- Arcane Missiles: a spell_linked_spell row left from 3.x removed the Arcane Charge aura whenever the channel aura ended.
-- That killed the charge the spell script grants at the end of the channel and every charge built by Arcane Blast; only Arcane Barrage consumes them.
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` = -5143 AND `spell_effect` = -36032;
