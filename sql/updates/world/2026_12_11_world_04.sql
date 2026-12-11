-- Keep the Redridge chain in the quest log after the remote seaforium turn-in.
-- https://www.wowhead.com/mop-classic/quest=26668/detonation
-- Detonation already permits player-side acceptance; also accept the linked follow-up automatically.
UPDATE `quest_template` SET `Flags` = `Flags` | 0x00080000 WHERE `Id` = 26668;

-- Keeshan's later-stage placement is at Shalewind Canyon, not Camp Everstill.
UPDATE `quest_template`
SET `CompletedText` = 'Speak with John J. Keeshan at Shalewind Canyon in Redridge.'
WHERE `Id` IN (26651, 26668)
    AND `CompletedText` = 'Speak with John J. Keeshan at Camp Everstill in Redridge.';
