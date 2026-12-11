-- Concise, locally written completion responses for the remaining blank turn-ins.
-- These summarize the quest outcome; existing dialogue is preserved.
-- https://www.wowhead.com/mop-classic/quest=26520/saving-foreman-oslow
UPDATE `quest_template` SET `OfferRewardText` = 'Oslow is free! I never expected an ettin to be our answer, $N. You have saved his life.'
WHERE `Id` = 26520 AND COALESCE(`OfferRewardText`,'') = '';
-- https://www.wowhead.com/mop-classic/quest=26563/return-of-the-bravo-company
UPDATE `quest_template` SET `OfferRewardText` = 'You brought all four of them home, $N. With his company safe and his belongings recovered, perhaps Johnny will fight for Lakeshire.'
WHERE `Id` = 26563 AND COALESCE(`OfferRewardText`,'') = '';
-- https://www.wowhead.com/mop-classic/quest=26569/surveying-equipment
UPDATE `quest_template` SET `OfferRewardText` = 'These spyglasses are just what I needed! Next up: a bridge clear across Lake Everstill. Give me another twenty years.'
WHERE `Id` = 26569 AND COALESCE(`OfferRewardText`,'') = '';
-- https://www.wowhead.com/mop-classic/quest=26571/weapons-of-war
UPDATE `quest_template` SET `OfferRewardText` = 'Troteman here, $N. The weapons are recovered. Good work! There is one more job before we can bring Keeshan back into this.'
WHERE `Id` = 26571 AND COALESCE(`OfferRewardText`,'') = '';
-- https://www.wowhead.com/mop-classic/quest=26607/they-drew-first-blood
UPDATE `quest_template` SET `OfferRewardText` = '<Keeshan unwraps the bundle and stares at the amulet.>$B$BJade...$B$B<He reaches for his headband.>$B$BThey drew first blood. Let''s finish this.'
WHERE `Id` = 26607 AND COALESCE(`OfferRewardText`,'') = '';
-- https://www.wowhead.com/mop-classic/quest=26761/threat-to-the-kingdom
UPDATE `quest_template` SET `OfferRewardText` = 'Stoutmantle sent you? Lakeshire could use your help as well. We are under attack, and there are not enough guards to protect everyone.'
WHERE `Id` = 26761 AND COALESCE(`OfferRewardText`,'') = '';
