-- These ordinary loot and skinning tables already exist. Group the skinning
-- alternatives so a successful skin produces one result instead of independent rolls.
UPDATE skinning_loot_template SET groupid=1 WHERE entry IN(37083,37091)
AND item IN(2319,4232,4234,4235);

-- Iceflow Lake and its current Dun Morogh parent zone use the existing Dun Morogh pool.
INSERT IGNORE INTO fishing_loot_template
(entry,item,ChanceOrQuestChance,lootmode,groupid,mincountOrRef,maxcount)
SELECT 211,item,ChanceOrQuestChance,lootmode,groupid,mincountOrRef,maxcount
FROM fishing_loot_template WHERE entry=1;
INSERT IGNORE INTO fishing_loot_template
(entry,item,ChanceOrQuestChance,lootmode,groupid,mincountOrRef,maxcount)
SELECT 6457,item,ChanceOrQuestChance,lootmode,groupid,mincountOrRef,maxcount
FROM fishing_loot_template WHERE entry=1;
INSERT IGNORE INTO skill_fishing_base_level (entry,skill)
SELECT 211,skill FROM skill_fishing_base_level WHERE entry=1;
INSERT IGNORE INTO skill_fishing_base_level (entry,skill)
SELECT 6457,skill FROM skill_fishing_base_level WHERE entry=1;

-- Collection uses the existing client cover spells and awards items after a successful cast.
UPDATE creature_template SET npcflag=npcflag | 16777216, AIName='',
ScriptName='npc_quest_loot_collection', IconName='LootAll', unit_flags=unit_flags & ~256
WHERE entry IN(33347,33348,37738);
DELETE FROM npc_spellclick_spells WHERE
(npc_entry=33348 AND spell_id=62837) OR (npc_entry=33347 AND spell_id=62839) OR
(npc_entry=37738 AND spell_id=70441);
INSERT INTO npc_spellclick_spells (npc_entry,spell_id,cast_flags,user_type) VALUES
(33348,62837,1,0),(33347,62839,1,0),(37738,70441,1,0);
DELETE FROM spell_script_names WHERE spell_id IN(62837,62839,70441)
AND ScriptName='spell_quest_loot_collection';
INSERT INTO spell_script_names (spell_id,ScriptName) VALUES
(62837,'spell_quest_loot_collection'),(62839,'spell_quest_loot_collection'),(70441,'spell_quest_loot_collection');
DELETE FROM conditions WHERE SourceTypeOrReferenceId=18 AND
((SourceGroup=33348 AND SourceEntry=62837) OR (SourceGroup=33347 AND SourceEntry=62839) OR
(SourceGroup=37738 AND SourceEntry=70441));
INSERT INTO conditions
(SourceTypeOrReferenceId,SourceGroup,SourceEntry,SourceId,ElseGroup,ConditionTypeOrReference,
ConditionTarget,ConditionValue1,ConditionValue2,ConditionValue3,NegativeCondition,ErrorType,ErrorTextId,ScriptName,Comment) VALUES
(18,33348,62837,0,0,9,0,13626,0,0,0,0,0,'','Feero collection requires Respect for the Fallen'),
(18,33348,62837,0,0,2,0,45042,1,0,1,0,0,'','Feero collection only while the hammer is needed'),
(18,33347,62839,0,0,9,0,13626,0,0,0,0,0,'','Delgren collection requires Respect for the Fallen'),
(18,33347,62839,0,0,2,0,45043,1,0,1,0,0,'','Delgren collection only while the prayer book is needed'),
(18,37738,70441,0,0,9,0,24570,0,0,0,0,0,'','Adder collection requires Adder Subtraction'),
(18,37738,70441,0,0,2,0,49875,5,0,1,0,0,'','Adder collection only until five have been collected');

-- Supply the complete quest cache, including the disguise and pheromones.
DELETE FROM item_loot_template WHERE entry=60681 AND item IN(2596,60502,60503);
INSERT INTO item_loot_template
(entry,item,ChanceOrQuestChance,lootmode,groupid,mincountOrRef,maxcount) VALUES
(60681,2596,100,1,0,1,1),(60681,60502,100,1,0,1,1),(60681,60503,100,1,0,1,1);
UPDATE creature_template SET AIName='', ScriptName='npc_axis_of_awful_actor'
WHERE entry IN(44262,44263,44264);
DELETE FROM spell_script_names WHERE spell_id=82799 AND ScriptName='spell_axis_of_awful_pheromones';
INSERT INTO spell_script_names (spell_id,ScriptName) VALUES(82799,'spell_axis_of_awful_pheromones');
DELETE FROM conditions WHERE SourceTypeOrReferenceId=13 AND SourceEntry=82799
AND SourceGroup=1 AND ConditionTypeOrReference=31;
INSERT INTO conditions
(SourceTypeOrReferenceId,SourceGroup,SourceEntry,SourceId,ElseGroup,ConditionTypeOrReference,
ConditionTarget,ConditionValue1,ConditionValue2,ConditionValue3,NegativeCondition,ErrorType,ErrorTextId,ScriptName,Comment) VALUES
(13,1,82799,0,0,31,0,3,44262,0,0,0,0,'','Pheromones target the Mosshide Representative');

-- Use the original key pouch with the existing prisoner rescue implementation.
UPDATE gameobject_template SET data1=204437,data8=26646,questItem1=59261,
ScriptName='go_redridge_everstill_mission' WHERE entry=204437;
DELETE FROM gameobject_loot_template WHERE entry=204437 AND item=59261;
INSERT INTO gameobject_loot_template
(entry,item,ChanceOrQuestChance,lootmode,groupid,mincountOrRef,maxcount)
VALUES(204437,59261,-100,1,0,1,1);
-- Retire the extra placement beside the original pouch; keep its template for compatibility.
DELETE FROM gameobject WHERE id=9001001 AND map=0;

-- Staked Skins were incorrectly typed as doors. Native goober use grants GO objective credit.
UPDATE gameobject_template SET name='Staked Skins',type=10,data0=0,data1=29519,
data2=0,data3=1000,data4=0,data5=1,data6=0,data7=0,data8=0,data9=0,data10=0,
IconName='Skin',castBarCaption='Scraping' WHERE entry=209276;
UPDATE gameobject SET spawntimesecs=30 WHERE id=209276 AND map=974;
