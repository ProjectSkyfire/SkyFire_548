-- Build 18019: Stronger Than Reeds is accepted at packet 109749, before
-- The Singing Pools is rewarded at packet 110019. A negative prerequisite
-- permits an active, completed or rewarded non-repeatable handoff quest.
UPDATE `quest_template` SET `PrevQuestId` = -29521 WHERE `Id` = 29662;
