-- Correct Hot Rod passenger quest relations and replacement-key recovery.
-- https://www.wowhead.com/mop-classic/quest=14071/rolling-with-my-homies
-- https://www.wowhead.com/mop-classic/quest=28607/the-keys-to-the-hot-rod
SET NAMES utf8mb4;
START TRANSACTION;
DELETE FROM `creature_queststarter` WHERE id IN(34957,34958,34959) AND quest=14071;
-- An accepted, completed or rewarded Homies quest can recover lost keys.
-- Existing missing-key and pre-departure conditions continue to apply.
UPDATE `quest_template` SET PrevQuestId=-14071,SpecialFlags=SpecialFlags|1 WHERE Id=28607;
COMMIT;
