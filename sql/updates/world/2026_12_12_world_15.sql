-- Northern Stranglethorn: first Alliance leveling repair wave.
-- References: https://www.wowhead.com/mop-classic/quest=26736/spared-from-madness
-- https://www.wowhead.com/mop-classic/npc=689/crystal-spine-basilisk
-- https://www.wowhead.com/mop-classic/npc=1061/ganzulah
-- https://www.wowhead.com/mop-classic/npc=43911/chief-gaulus
-- https://www.wowhead.com/mop-classic/item=57990/green-hills-of-stranglethorn-page-14
-- Drop sources are verified; quest-only rates below are server tuning, not observed kill percentages.
START TRANSACTION;

-- Both factions may start the neutral hunting introduction directly.
UPDATE quest_template SET PrevQuestId=0 WHERE Id=583 AND PrevQuestId=26340;
-- Connect the existing all-three mastery group to the final hunt.
UPDATE quest_template SET NextQuestId=208 WHERE Id IN(188,193,197) AND NextQuestId=0;
-- The analysis must follow the control sample.
UPDATE quest_template SET PrevQuestId=26733 WHERE Id=26734 AND PrevQuestId=0;
UPDATE quest_template SET NextQuestIdChain=26734 WHERE Id=26733 AND NextQuestIdChain=0;

-- Native visibility predicates keep the rescue and its returned quest givers per player.
UPDATE creature_template SET AIName='', ScriptName='npc_kurzen_rescued_prisoner' WHERE entry IN(43919,43920,43921,43884,43885,43886);
UPDATE gameobject_template SET AIName='', ScriptName='go_kurzen_prison_cage' WHERE entry=204828;

-- Exact duplicate objects have no pool or game-event references in the audit.
DELETE dupe FROM gameobject dupe JOIN gameobject original ON dupe.id=original.id AND dupe.guid>original.guid
 AND dupe.map=original.map AND dupe.position_x=original.position_x AND dupe.position_y=original.position_y AND dupe.position_z=original.position_z
 AND dupe.orientation=original.orientation AND dupe.phaseId=original.phaseId AND dupe.phaseGroup=original.phaseGroup
 AND dupe.rotation0=original.rotation0 AND dupe.rotation1=original.rotation1 AND dupe.rotation2=original.rotation2 AND dupe.rotation3=original.rotation3
 AND dupe.state=original.state AND dupe.spawnMask=original.spawnMask
 WHERE dupe.id IN(204826,204827,204828)
 AND NOT EXISTS(SELECT 1 FROM pool_gameobject p WHERE p.guid=dupe.guid)
 AND NOT EXISTS(SELECT 1 FROM game_event_gameobject e WHERE e.guid=dupe.guid) AND NOT EXISTS(SELECT 1 FROM linked_respawn l WHERE (l.linkType IN(2,3) AND l.guid=dupe.guid) OR (l.linkType IN(1,2) AND l.linkedGuid=dupe.guid)) AND NOT EXISTS(SELECT 1 FROM smart_scripts s WHERE s.source_type=1 AND s.entryorguid=-CAST(dupe.guid AS SIGNED));

-- Returned positions follow the existing turn-in POIs, with native navmesh floor heights.
SET @CGUID := (SELECT COALESCE(MAX(guid),0)+1 FROM creature);
INSERT INTO creature (guid,id,map,spawnMask,phaseId,phaseGroup,position_x,position_y,position_z,orientation,spawntimesecs,spawndist,MovementType)
SELECT @CGUID+0,43884,0,1,0,0,-11305,-189,75.6408,4.4,120,0,0 WHERE NOT EXISTS(SELECT 1 FROM creature WHERE id=43884);
INSERT INTO creature (guid,id,map,spawnMask,phaseId,phaseGroup,position_x,position_y,position_z,orientation,spawntimesecs,spawndist,MovementType)
SELECT @CGUID+1,43885,0,1,0,0,-11299,-211,76.2934,2.7,120,0,0 WHERE NOT EXISTS(SELECT 1 FROM creature WHERE id=43885);
INSERT INTO creature (guid,id,map,spawnMask,phaseId,phaseGroup,position_x,position_y,position_z,orientation,spawntimesecs,spawndist,MovementType)
SELECT @CGUID+2,43886,0,1,0,0,-11345,-223,75.0841,1.3,120,0,0 WHERE NOT EXISTS(SELECT 1 FROM creature WHERE id=43886);

-- The four chiefs and Braddok need ordinary humanoid loot as well as quest loot.
INSERT IGNORE INTO creature_loot_template (entry,item,ChanceOrQuestChance,lootmode,groupid,mincountOrRef,maxcount)
SELECT 43910,item,ChanceOrQuestChance,lootmode,groupid,mincountOrRef,maxcount FROM creature_loot_template WHERE entry=939;
UPDATE creature_template t JOIN creature_template source ON source.entry=939 SET t.lootid=43910, t.mingold=source.mingold,t.maxgold=source.maxgold WHERE t.entry=43910 AND t.lootid=0;
INSERT IGNORE INTO creature_loot_template (entry,item,ChanceOrQuestChance,lootmode,groupid,mincountOrRef,maxcount)
SELECT 43911,item,ChanceOrQuestChance,lootmode,groupid,mincountOrRef,maxcount FROM creature_loot_template WHERE entry=939;
UPDATE creature_template t JOIN creature_template source ON source.entry=939 SET t.lootid=43911, t.mingold=source.mingold,t.maxgold=source.maxgold WHERE t.entry=43911 AND t.lootid=0;
INSERT IGNORE INTO creature_loot_template (entry,item,ChanceOrQuestChance,lootmode,groupid,mincountOrRef,maxcount)
SELECT 43912,item,ChanceOrQuestChance,lootmode,groupid,mincountOrRef,maxcount FROM creature_loot_template WHERE entry=939;
UPDATE creature_template t JOIN creature_template source ON source.entry=939 SET t.lootid=43912, t.mingold=source.mingold,t.maxgold=source.maxgold WHERE t.entry=43912 AND t.lootid=0;
INSERT IGNORE INTO creature_loot_template (entry,item,ChanceOrQuestChance,lootmode,groupid,mincountOrRef,maxcount)
SELECT 43913,item,ChanceOrQuestChance,lootmode,groupid,mincountOrRef,maxcount FROM creature_loot_template WHERE entry=939;
UPDATE creature_template t JOIN creature_template source ON source.entry=939 SET t.lootid=43913, t.mingold=source.mingold,t.maxgold=source.maxgold WHERE t.entry=43913 AND t.lootid=0;
INSERT IGNORE INTO creature_loot_template (entry,item,ChanceOrQuestChance,lootmode,groupid,mincountOrRef,maxcount)
SELECT 42858,item,ChanceOrQuestChance,lootmode,groupid,mincountOrRef,maxcount FROM creature_loot_template WHERE entry=781;
UPDATE creature_template t JOIN creature_template source ON source.entry=781 SET t.lootid=42858, t.mingold=source.mingold,t.maxgold=source.maxgold WHERE t.entry=42858 AND t.lootid=0;

-- Quest-only items stop dropping as soon as the player no longer needs them.
INSERT INTO creature_loot_template (entry,item,ChanceOrQuestChance,lootmode,groupid,mincountOrRef,maxcount) VALUES
(681,57990,-50,1,0,1,1),
(682,57990,-50,1,0,1,1),
(683,57990,-50,1,0,1,1),
(684,57990,-50,1,0,1,1),
(685,57990,-50,1,0,1,1),
(686,57990,-50,1,0,1,1),
(687,57990,-50,1,0,1,1),
(688,57990,-50,1,0,1,1),
(689,57990,-50,1,0,1,1),
(690,57990,-50,1,0,1,1),
(728,57990,-50,1,0,1,1),
(729,57990,-50,1,0,1,1),
(730,57990,-50,1,0,1,1),
(731,57990,-50,1,0,1,1),
(736,57990,-50,1,0,1,1),
(1085,57990,-50,1,0,1,1),
(937,57990,-50,1,0,1,1),
(938,57990,-50,1,0,1,1),
(939,57990,-50,1,0,1,1),
(940,57990,-50,1,0,1,1),
(941,57990,-50,1,0,1,1),
(942,57990,-50,1,0,1,1),
(943,57990,-50,1,0,1,1),
(976,57990,-50,1,0,1,1),
(977,57990,-50,1,0,1,1),
(978,57990,-50,1,0,1,1),
(979,57990,-50,1,0,1,1),
(588,57990,-50,1,0,1,1),
(595,57990,-50,1,0,1,1),
(597,57990,-50,1,0,1,1),
(660,57990,-50,1,0,1,1),
(697,57990,-50,1,0,1,1),
(699,57990,-50,1,0,1,1),
(701,57990,-50,1,0,1,1),
(1061,57990,-50,1,0,1,1),
(1096,57990,-50,1,0,1,1),
(4457,57990,-50,1,0,1,1),
(4458,57990,-50,1,0,1,1),
(4460,57990,-50,1,0,1,1),
(4461,57990,-50,1,0,1,1),
(43910,57990,-50,1,0,1,1),
(43911,57990,-50,1,0,1,1),
(43912,57990,-50,1,0,1,1),
(43913,57990,-50,1,0,1,1),
(42858,57990,-50,1,0,1,1),
(689,60213,-50,1,0,1,1),
(1061,58179,-100,1,0,1,1),
(42858,58225,-100,1,0,1,1),
(939,60263,-20,1,0,1,1),
(941,60263,-20,1,0,1,1),
(942,60263,-20,1,0,1,1),
(978,60263,-20,1,0,1,1),
(979,60263,-20,1,0,1,1),
(43910,60263,-100,1,0,1,1),
(43911,60263,-100,1,0,1,1),
(43912,60263,-100,1,0,1,1),
(43913,60263,-100,1,0,1,1),
(4457,60274,-50,1,0,1,1),
(4458,60274,-50,1,0,1,1),
(4460,60274,-50,1,0,1,1),
(4461,60274,-50,1,0,1,1),
(697,60270,-35,1,0,1,1),
(697,60271,-35,1,0,1,1),
(697,60272,-35,1,0,1,1)
ON DUPLICATE KEY UPDATE ChanceOrQuestChance=VALUES(ChanceOrQuestChance),lootmode=VALUES(lootmode),groupid=VALUES(groupid),mincountOrRef=VALUES(mincountOrRef),maxcount=VALUES(maxcount);

-- Restore missing completion dialogue with concise text consistent with the existing quest narrative.
-- Existing nonempty dialogue, descriptions and objectives are preserved.
UPDATE quest_template SET OfferRewardText='At last, the missing page! Now I can put the manuscript back in order.' WHERE Id=26269 AND (OfferRewardText IS NULL OR OfferRewardText='');
UPDATE quest_template SET OfferRewardText='These bracers should give me enough elemental material for the next part of my research.' WHERE Id=26729 AND (OfferRewardText IS NULL OR OfferRewardText='');
UPDATE quest_template SET OfferRewardText='This salt is just what I needed. Now we can put the elemental reagents to use.' WHERE Id=26730 AND (OfferRewardText IS NULL OR OfferRewardText='');
UPDATE quest_template SET OfferRewardText='The heart of Naias! Your efforts have given me a remarkable specimen to study.' WHERE Id=26731 AND (OfferRewardText IS NULL OR OfferRewardText='');
UPDATE quest_template SET OfferRewardText='These remedies will help us discover what happened to the men in the compound.' WHERE Id=26732 AND (OfferRewardText IS NULL OR OfferRewardText='');
UPDATE quest_template SET OfferRewardText='Good. With pure basilisk blood to compare against the remedy, I can isolate what was added.' WHERE Id=26733 AND (OfferRewardText IS NULL OR OfferRewardText='');
UPDATE quest_template SET OfferRewardText='This is the substance I found in the remedy. We must learn more about its influence over Kurzen''s men.' WHERE Id=26734 AND (OfferRewardText IS NULL OR OfferRewardText='');
UPDATE quest_template SET OfferRewardText='These records suggest that there are prisoners in the compound who resisted the madness. We must find them.' WHERE Id=26735 AND (OfferRewardText IS NULL OR OfferRewardText='');
UPDATE quest_template SET OfferRewardText='The prisoners are safe. Emerine took them to Stormwind to recover, and they have promised to return to help us.' WHERE Id=26736 AND (OfferRewardText IS NULL OR OfferRewardText='');
UPDATE quest_template SET OfferRewardText='The chiefs are dead. Without their leadership, Kurzen''s forces will have a harder time threatening this camp.' WHERE Id=26737 AND (OfferRewardText IS NULL OR OfferRewardText='');
UPDATE quest_template SET OfferRewardText='A hatchling! She seems to have taken quite a liking to you. We should find her something to eat.' WHERE Id=26738 AND (OfferRewardText IS NULL OR OfferRewardText='');
UPDATE quest_template SET OfferRewardText='She certainly looks better fed now. Keep an eye on her while you explore the jungle.' WHERE Id=26739 AND (OfferRewardText IS NULL OR OfferRewardText='');
UPDATE quest_template SET OfferRewardText='My old cooking pot! Thank you for bringing it all this way. Let me see what I can do with it.' WHERE Id=26740 AND (OfferRewardText IS NULL OR OfferRewardText='');
UPDATE quest_template SET OfferRewardText='These markings should tell us more about the spirits the Bloodscalps honor.' WHERE Id=26742 AND (OfferRewardText IS NULL OR OfferRewardText='');
UPDATE quest_template SET OfferRewardText='These icons will help me make sense of the Bloodscalps'' beliefs. Thank you for collecting them.' WHERE Id=26743 AND (OfferRewardText IS NULL OR OfferRewardText='');
UPDATE quest_template SET OfferRewardText='This tablet should give us a better understanding of the Bloodscalps and their history.' WHERE Id=26744 AND (OfferRewardText IS NULL OR OfferRewardText='');
UPDATE quest_template SET OfferRewardText='That is an unusual skull your hatchling has found. Let me take a closer look.' WHERE Id=26745 AND (OfferRewardText IS NULL OR OfferRewardText='');
UPDATE quest_template SET OfferRewardText='These fetishes should help us learn more about the spirit connected to that skull.' WHERE Id=26746 AND (OfferRewardText IS NULL OR OfferRewardText='');
UPDATE quest_template SET OfferRewardText='We have a body to go with the skull. Now to see whether my experiment will work.' WHERE Id=26747 AND (OfferRewardText IS NULL OR OfferRewardText='');
UPDATE quest_template SET OfferRewardText='The hatchling is mine. You have made your choice.' WHERE Id=26748 AND (OfferRewardText IS NULL OR OfferRewardText='');
UPDATE quest_template SET OfferRewardText='Osborn sent you? Tell me what has happened, and I will see what I can learn.' WHERE Id=26749 AND (OfferRewardText IS NULL OR OfferRewardText='');
UPDATE quest_template SET OfferRewardText='Well done. That should put some pressure on the Bloodscalp forces around their ruins.' WHERE Id=26751 AND (OfferRewardText IS NULL OR OfferRewardText='');
UPDATE quest_template SET OfferRewardText='These crystals should do nicely. Your help has saved me a great deal of trouble.' WHERE Id=26763 AND (OfferRewardText IS NULL OR OfferRewardText='');
UPDATE quest_template SET OfferRewardText='My pot is back, and repaired! Thank you for making the journey.' WHERE Id=26765 AND (OfferRewardText IS NULL OR OfferRewardText='');
UPDATE quest_template SET OfferRewardText='These feathers should serve as reagents for the ritual. We can begin when you are ready.' WHERE Id=26772 AND (OfferRewardText IS NULL OR OfferRewardText='');
UPDATE quest_template SET OfferRewardText='You have seen the hatchling. Now we must find a way to help her.' WHERE Id=26773 AND (OfferRewardText IS NULL OR OfferRewardText='');
UPDATE quest_template SET OfferRewardText='A powerful reagent. This should let us reach beyond sight and attempt control.' WHERE Id=26774 AND (OfferRewardText IS NULL OR OfferRewardText='');
UPDATE quest_template SET OfferRewardText='The hatchling is still in Mandokir''s hands. When you are stronger, you may be able to rescue her in Zul''Gurub.' WHERE Id=26775 AND (OfferRewardText IS NULL OR OfferRewardText='');
UPDATE quest_template SET OfferRewardText='You have come from the priestess? There is work here that could use your help.' WHERE Id=26776 AND (OfferRewardText IS NULL OR OfferRewardText='');
UPDATE quest_template SET OfferRewardText='You have struck a serious blow against the Skullsplitters. Well done.' WHERE Id=26779 AND (OfferRewardText IS NULL OR OfferRewardText='');
UPDATE quest_template SET OfferRewardText='That should make things more difficult for our enemies in the jungle.' WHERE Id=26780 AND (OfferRewardText IS NULL OR OfferRewardText='');
UPDATE quest_template SET OfferRewardText='The Eye is ours. Mai''Zoth will trouble us no further.' WHERE Id=26781 AND (OfferRewardText IS NULL OR OfferRewardText='');
UPDATE quest_template SET OfferRewardText='So the ogres really did have something valuable hidden there. Let me take a look.' WHERE Id=26782 AND (OfferRewardText IS NULL OR OfferRewardText='');
UPDATE quest_template SET OfferRewardText='So the ogres really did have something valuable hidden there. Let me take a look.' WHERE Id=26783 AND (OfferRewardText IS NULL OR OfferRewardText='');
UPDATE quest_template SET OfferRewardText='You have reached the Rebel Camp. Let me bring you up to speed on the trouble nearby.' WHERE Id=28699 AND (OfferRewardText IS NULL OR OfferRewardText='');
-- Correct the escape outcome in previously deployed replacement dialogue.
UPDATE quest_template SET OfferRewardText='The hatchling is still in Mandokir''s hands. When you are stronger, you may be able to rescue her in Zul''Gurub.' WHERE Id=26775 AND OfferRewardText='The hatchling has made it through the escape. There is still more to do for her.';

COMMIT;
