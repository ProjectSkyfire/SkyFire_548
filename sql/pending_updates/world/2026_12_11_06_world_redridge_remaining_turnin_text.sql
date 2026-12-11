-- Fill missing Redridge turn-in dialogue without replacing existing text.
-- Reuse the existing dialogue for the equivalent introductory quests.
UPDATE `quest_template` AS target
JOIN `quest_template` AS original ON original.`Id` = 34
SET target.`OfferRewardText` = original.`OfferRewardText`
WHERE target.`Id` = 26509 AND COALESCE(target.`OfferRewardText`,'') = '';
UPDATE `quest_template` AS target
JOIN `quest_template` AS original ON original.`Id` = 28563
SET target.`OfferRewardText` = original.`OfferRewardText`
WHERE target.`Id` = 26365 AND COALESCE(target.`OfferRewardText`,'') = '';

-- https://www.wowhead.com/mop-classic/quest=26519/he-who-controls-the-ettins
UPDATE `quest_template` SET `OfferRewardText` = '<The orb hisses as you touch it.>'
WHERE `Id` = 26519 AND COALESCE(`OfferRewardText`,'') = '';
-- https://www.wowhead.com/mop-classic/quest=26560/jorgensen
UPDATE `quest_template` SET `OfferRewardText` = 'I know where they''re holding Krakauer and Danforth. We gotta hurry. They were prepping those two for a sacrifice!'
WHERE `Id` = 26560 AND COALESCE(`OfferRewardText`,'') = '';
-- https://www.wowhead.com/mop-classic/quest=26561/krakauer
UPDATE `quest_template` SET `OfferRewardText` = 'Wha... Where am I? What happened? Messner? Jorgensen?$B$BOH MY GOSH! We have to get to Danforth! It might already be too late!'
WHERE `Id` = 26561 AND COALESCE(`OfferRewardText`,'') = '';
-- https://www.wowhead.com/mop-classic/quest=26562/and-last-but-not-least-danforth
UPDATE `quest_template` SET `OfferRewardText` = 'About damn time you sissies showed up. My arms were gettin'' tired.'
WHERE `Id` = 26562 AND COALESCE(`OfferRewardText`,'') = '';
-- https://www.wowhead.com/mop-classic/quest=26567/john-j-keeshan
UPDATE `quest_template` SET `OfferRewardText` = 'Help you? Help these people? These people that would rather spit on me than crack a smile?'
WHERE `Id` = 26567 AND COALESCE(`OfferRewardText`,'') = '';
-- https://www.wowhead.com/mop-classic/quest=26568/this-aint-my-war
UPDATE `quest_template` SET `OfferRewardText` = '<Troteman sighs.>$B$BI''m not giving up on him, $N, and I''m not giving up on Redridge.'
WHERE `Id` = 26568 AND COALESCE(`OfferRewardText`,'') = '';
-- https://www.wowhead.com/mop-classic/quest=26573/his-heart-must-be-in-it
UPDATE `quest_template` SET `OfferRewardText` = 'I hope with these items and with his crew all rescued he''ll have a change of heart. We can''t do this without Keeshan.'
WHERE `Id` = 26573 AND COALESCE(`OfferRewardText`,'') = '';
-- https://www.wowhead.com/mop-classic/quest=26586/in-search-of-bravo-company
UPDATE `quest_template` SET `OfferRewardText` = 'Keeshan? You mean JOHNNY''S ALIVE? You bet your sweet behind I''ll help, but first you gotta get me out of this damned cage.'
WHERE `Id` = 26586 AND COALESCE(`OfferRewardText`,'') = '';
-- https://www.wowhead.com/mop-classic/quest=26587/breaking-out-is-hard-to-do
UPDATE `quest_template` SET `OfferRewardText` = 'IT''S PAYBACK TIME!'
WHERE `Id` = 26587 AND COALESCE(`OfferRewardText`,'') = '';
