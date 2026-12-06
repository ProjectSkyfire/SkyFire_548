-- Synchronize the island concert; the native actor preserves SmartAI on other maps.
UPDATE creature_template SET ScriptName='npc_darkmoon_concert_actor'
WHERE entry IN (23619,23623,23624,23625,23626,23830);

-- Saved zero health is loaded verbatim when regeneration is disabled.
UPDATE creature SET curhealth=1
WHERE map=974 AND id IN (23619,23623,23624,23625,23626) AND curhealth=0;

-- Also prevent zero-delay flare loops in the existing Shattrath performance.
UPDATE smart_scripts SET event_flags=event_flags | 1
WHERE source_type=0 AND entryorguid IN (23623,23624,23625,23626)
AND event_type=1 AND action_type=11 AND action_param1=42505
AND event_param3=0 AND event_param4=0;

-- Profession jobs are repeatable once per monthly Faire.
UPDATE quest_template SET SpecialFlags=SpecialFlags | 17 WHERE Id BETWEEN 29506 AND 29520;
INSERT INTO creature_queststarter (id,quest)
SELECT 14829,29508 WHERE NOT EXISTS
(SELECT 1 FROM creature_queststarter WHERE id=14829 AND quest=29508);

-- Include the Alliance races added after the original introductory quest.
UPDATE quest_template SET RequiredRaces=RequiredRaces | 2097152 | 16777216 WHERE Id=7905;

-- Repair and bandage targets become usable again after a short respawn.
UPDATE creature_template SET AIName='', ScriptName='npc_darkmoon_profession_patient',
unit_flags=512, RegenHealth=0 WHERE entry=54518;
UPDATE creature_template SET AIName='', ScriptName='npc_darkmoon_profession_patient',
unit_flags=0 WHERE entry=54504;
DELETE FROM spell_script_names WHERE spell_id IN (101847,102053,101838,101883)
AND ScriptName IN ('spell_darkmoon_profession_job','spell_darkmoon_profession_nearby_job');
INSERT INTO spell_script_names (spell_id, ScriptName) VALUES
(101847,'spell_darkmoon_profession_nearby_job'),(102053,'spell_darkmoon_profession_nearby_job'),
(101838,'spell_darkmoon_profession_job'),(101883,'spell_darkmoon_profession_job');

-- Resolve nearby spell targets to the appropriate profession prop.
DELETE FROM conditions WHERE SourceTypeOrReferenceId=13 AND SourceEntry IN (101847,102053)
AND SourceGroup=1 AND ConditionTypeOrReference=31;
INSERT INTO conditions
(SourceTypeOrReferenceId,SourceGroup,SourceEntry,SourceId,ElseGroup,
ConditionTypeOrReference,ConditionTarget,ConditionValue1,ConditionValue2,ConditionValue3,
NegativeCondition,ErrorTextId,ScriptName,Comment) VALUES
(13,1,101847,0,0,31,0,3,54510,0,0,0,'','Shoe Baby targets Baby'),
(13,1,102053,0,0,31,0,3,54551,0,0,0,'','Cook Crunchy Frog targets a Darkmoon Cookpot');
