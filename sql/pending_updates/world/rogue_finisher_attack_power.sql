-- Eviscerate: 0.18 attack power per combo point, applied by the damage bonus code
UPDATE `spell_bonus_data` SET `ap_bonus` = 0.18 WHERE `entry` = 2098;
