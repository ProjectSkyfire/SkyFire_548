-- Associate The New You shop POIs with their MoP item objectives.
-- https://www.wowhead.com/mop-classic/quest=14109/the-new-you
-- https://www.wowhead.com/mop-classic/quest=14110/the-new-you
START TRANSACTION;
UPDATE `quest_poi` SET `objIndex`=`id`-1 WHERE `questId` IN(14109,14110) AND `id` IN(1,2,3);
COMMIT;
