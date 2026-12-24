-- Blindside: only the main hand strike of Mutilate rolls the 30 percent
UPDATE `spell_proc_event` SET `SpellFamilyMask1` = 2 WHERE `entry` = 121152;
