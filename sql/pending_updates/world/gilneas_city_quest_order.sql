-- Quest requirements of Royal Orders and Old Divisions.
UPDATE `quest_template` SET `ExclusiveGroup` = -14093 WHERE `Id` IN (14093, 14098);
UPDATE `quest_template` SET `NextQuestId` = 14157 WHERE `Id` IN (14285, 14286, 14287, 14288, 14289, 14290, 14291);
