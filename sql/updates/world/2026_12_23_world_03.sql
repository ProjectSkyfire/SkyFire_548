-- Associate Waltz Right In valuable markers with their MoP item objectives.
-- https://www.wowhead.com/mop-classic/quest=14123/waltz-right-in
START TRANSACTION;
UPDATE `quest_poi` SET `objIndex`=`id` WHERE `questId`=14123 AND `id` IN(0,1,2);
COMMIT;
