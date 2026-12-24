-- Shaman trainer (200007): Call of the Elements (66842), Call of the Ancestors (66843) and Call of the Spirits (66844)
-- cast the totem bar, which 5.4.8 no longer has, and Mail Specialization (87507) is a leftover copy. None of the four is in
-- the shaman skill line of the 5.4.8 client data. Each specialization grants its own Mail Specialization (86099, 86100, 86108).

DELETE FROM `npc_trainer` WHERE `entry` = 200007 AND `spell` IN (66842, 66843, 66844, 87507);
