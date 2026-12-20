-- Register the parked Buccaneer click and the native nearby-entry destination.
-- https://www.wowhead.com/mop-classic/quest=24502/necessary-roughness
-- Spell 70015 uses target 46, not the fixed database destination target 17.
SET NAMES utf8mb4;
START TRANSACTION;
DELETE FROM `npc_spellclick_spells` WHERE npc_entry=48526 AND spell_id=70015;
INSERT INTO `npc_spellclick_spells` (`npc_entry`,`spell_id`,`cast_flags`,`user_type`) VALUES
(48526,70015,3,0);
DELETE FROM `conditions` WHERE SourceTypeOrReferenceId=13 AND SourceGroup=1 AND SourceEntry=70015 AND SourceId=0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(13,1,70015,0,0,31,0,3,48526,0,0,0,0,CONVERT(X'' USING utf8mb4),CONVERT(X'4e656365737361727920526f7567686e657373202d2073756d6d6f6e20617420746865207061726b65642042696c676577617465722042756363616e656572' USING utf8mb4));
DELETE FROM `spell_target_position` WHERE id=70015 AND effIndex=0;
COMMIT;
