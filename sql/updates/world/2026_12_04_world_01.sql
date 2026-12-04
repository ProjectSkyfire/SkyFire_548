-- Furlbrow's Deed (184): the Jansen Stead turn-in belongs to Horatio Laine.
DELETE FROM `creature_questender` WHERE `id`=42309 AND `quest`=184;
-- Keep questgiver flags only if another quest still uses the investigators.
UPDATE `creature_template` t SET t.`npcflag`=t.`npcflag` & ~2 WHERE t.`entry`=42309
AND NOT EXISTS (SELECT 1 FROM `creature_queststarter` s WHERE s.`id`=t.`entry`)
AND NOT EXISTS (SELECT 1 FROM `creature_questender` e WHERE e.`id`=t.`entry`);
UPDATE `creature` c SET c.`npcflag`=c.`npcflag` & ~2 WHERE c.`id`=42309 AND c.`npcflag`<>0
AND NOT EXISTS (SELECT 1 FROM `creature_queststarter` s WHERE s.`id`=c.`id`)
AND NOT EXISTS (SELECT 1 FROM `creature_questender` e WHERE e.`id`=c.`id`);

-- Replace the pre-Cataclysm farmer dialogue with the crime-scene response.
UPDATE `quest_template` SET
`RequestItemsText`='We don''t need any civilian vigilante types getting involved, kid. Leave this one to the professionals.',
`OfferRewardText`='This is useless. Look at the date on this letter. The Furlbrows have been squatting on the Jansen Stead for five years. They never could quite get their wagon... fixed.'
WHERE `Id`=184;
