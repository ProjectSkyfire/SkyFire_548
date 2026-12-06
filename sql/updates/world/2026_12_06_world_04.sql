-- Start Solomon's remote transmission on arrival at the Lakeshire Graveyard.
DELETE FROM `areatrigger_scripts` WHERE `entry`=6034;
INSERT INTO `areatrigger_scripts` (`entry`,`ScriptName`) VALUES (6034,'at_redridge_gnomecorder_transmission');
-- The static sound is played at reception instead of a second time on turn-in.
UPDATE `quest_template` SET `RewardSpellCast`=0 WHERE `Id`=26512 AND `RewardSpellCast`=81769;
