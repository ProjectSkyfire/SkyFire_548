-- Hammer of Wrath generates Holy Power for Retribution only, the spell script casts it now
DELETE FROM `spell_linked_spell` WHERE `spell_trigger` = 24275 AND `spell_effect` = 141459 AND `type` = 0;
