-- Implement Fourth and Goal, its personal scene and the MoP quest handoff.
-- https://www.wowhead.com/mop-classic/quest=28414/fourth-and-goal
SET NAMES utf8mb4;
START TRANSACTION;
UPDATE `quest_template` SET `NextQuestIdChain`=28414 WHERE `Id`=24502;
UPDATE `quest_template` SET `NextQuestId`=0,`NextQuestIdChain`=0 WHERE `Id`=24503;
UPDATE `quest_template` SET `RequiredRaces`=256 WHERE `Id`=28414;
UPDATE `creature_template` SET `npcflag`=0,`ScriptName`=CONVERT(X'6e70635f6b657a616e5f676f616c5f6163746f72' USING utf8mb4) WHERE `entry`=37203;
UPDATE `creature_template` SET `VehicleId`=453,`ScriptName`=CONVERT(X'6e70635f6b657a616e5f676f616c5f62756363616e656572' USING utf8mb4) WHERE `entry`=37213;
UPDATE `creature_template` SET `ScriptName`=CONVERT(X'6e70635f6b657a616e5f676f616c5f6163746f72' USING utf8mb4),`InhabitType`=4 WHERE `entry`=48572;
DELETE FROM `npc_spellclick_spells` WHERE npc_entry=48526 AND spell_id=70075;
INSERT INTO `npc_spellclick_spells` (`npc_entry`,`spell_id`,`cast_flags`,`user_type`) VALUES
(48526,70075,3,0);
DELETE FROM `conditions` WHERE SourceTypeOrReferenceId=18 AND SourceGroup=48526 AND SourceEntry IN(70015,70075) AND SourceId=0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(18,48526,70015,0,0,47,0,24502,8,0,0,0,0,CONVERT(X'' USING utf8mb4),CONVERT(X'4b657a616e2042756363616e656572202d20696e636f6d706c657465207175657374203234353032' USING utf8mb4)),
(18,48526,70075,0,0,47,0,28414,8,0,0,0,0,CONVERT(X'' USING utf8mb4),CONVERT(X'4b657a616e2042756363616e656572202d20696e636f6d706c657465207175657374203238343134' USING utf8mb4));
DELETE FROM `spell_script_names` WHERE (spell_id=70075 AND ScriptName='spell_kezan_goal_summon') OR (spell_id=70052 AND ScriptName='spell_kezan_goal_impact');
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(70075,CONVERT(X'7370656c6c5f6b657a616e5f676f616c5f73756d6d6f6e' USING utf8mb4)),
(70052,CONVERT(X'7370656c6c5f6b657a616e5f676f616c5f696d70616374' USING utf8mb4));
DELETE FROM `creature_queststarter` WHERE id=37203 AND quest=28414;
DELETE FROM `creature_questender` WHERE quest=24503;
DELETE FROM `disables` WHERE sourceType=1 AND entry=24503;
INSERT INTO `disables` (`sourceType`,`entry`,`flags`,`params_0`,`params_1`,`comment`) VALUES
(1,24503,0,CONVERT(X'' USING utf8mb4),CONVERT(X'' USING utf8mb4),CONVERT(X'466f7572746820616e6420476f616c202d207375706572736564656420627920616374697665204d6f50207175657374203238343134' USING utf8mb4));
COMMIT;
