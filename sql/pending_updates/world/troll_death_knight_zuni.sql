-- Calm of the Novice (71033) is cast on every new troll and summons Zuni (71241), the guide of the troll starting area.
-- The row had no class mask, so a new troll death knight also got Zuni in Ebon Hold. Use the class mask of the 4.3.4
-- data (every troll class but the death knight) plus the monk.
UPDATE `playercreateinfo_spell_cast` SET `classmask` = 2015 WHERE `racemask` = 128 AND `Spell` = 71033 AND `classmask` = 0;
