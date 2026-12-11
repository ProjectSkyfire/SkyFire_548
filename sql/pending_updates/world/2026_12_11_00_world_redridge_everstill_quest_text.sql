-- Restore missing turn-in dialogue for the Camp Everstill and final Redridge quests.
-- Existing dialogue is preserved. Journal text, rewards and quest progression are unchanged.

-- It's Never Over
-- https://www.wowhead.com/mop-classic/quest=26616
UPDATE `quest_template`
SET `OfferRewardText` = 'It''s orc killin'' time.'
WHERE `Id` = 26616 AND (`OfferRewardText` IS NULL OR `OfferRewardText` = '');

-- Bravo Company Field Kit: Camouflage
-- https://www.wowhead.com/mop-classic/quest=26636
UPDATE `quest_template`
SET `OfferRewardText` = 'Nice job, rookie. I''m gonna go ahead and put the camo in the box. We should be ready soon.'
WHERE `Id` = 26636 AND (`OfferRewardText` IS NULL OR `OfferRewardText` = '');
UPDATE `quest_template`
SET `RequestItemsText` = 'Leaves and poop - that''s what I need.'
WHERE `Id` = 26636 AND (`RequestItemsText` IS NULL OR `RequestItemsText` = '');

-- Bravo Company Field Kit: Chloroform
-- https://www.wowhead.com/mop-classic/quest=26637
UPDATE `quest_template`
SET `OfferRewardText` = 'Perfect. Those orcs won''t know what hit ''em - literally. I''ll need a few minutes to get these in working order and then I''ll put them in the Bravo Company field kit.'
WHERE `Id` = 26637 AND (`OfferRewardText` IS NULL OR `OfferRewardText` = '');
UPDATE `quest_template`
SET `RequestItemsText` = 'Did you recover the glands?'
WHERE `Id` = 26637 AND (`RequestItemsText` IS NULL OR `RequestItemsText` = '');

-- Hunting the Hunters
-- https://www.wowhead.com/mop-classic/quest=26638
UPDATE `quest_template`
SET `OfferRewardText` = 'Great work, $N. We need to move quickly before they send for reinforcements.'
WHERE `Id` = 26638 AND (`OfferRewardText` IS NULL OR `OfferRewardText` = '');

-- Point of Contact: Brubaker
-- https://www.wowhead.com/mop-classic/quest=26639
UPDATE `quest_template`
SET `OfferRewardText` = 'Brubaker is dead. It looks like the orcs are attempting to send a message with this grisly display. Upon closer examination you notice something in Brubaker''s pouch.'
WHERE `Id` = 26639 AND (`OfferRewardText` IS NULL OR `OfferRewardText` = '');

-- Unspeakable Atrocities
-- https://www.wowhead.com/mop-classic/quest=26640
UPDATE `quest_template`
SET `OfferRewardText` = '<Keeshan reads the report.>$B$BDAMN IT! This just got complicated. We''ve got prisoners of war to rescue before we can blow up the valley. Not to mention the orcs have black dragons on their side.$B$BAre you ready, $N?'
WHERE `Id` = 26640 AND (`OfferRewardText` IS NULL OR `OfferRewardText` = '');
UPDATE `quest_template`
SET `RequestItemsText` = 'They got Brubaker?'
WHERE `Id` = 26640 AND (`RequestItemsText` IS NULL OR `RequestItemsText` = '');

-- Prisoners of War
-- https://www.wowhead.com/mop-classic/quest=26646
UPDATE `quest_template`
SET `OfferRewardText` = '<The radio on the Bravo Company field kit crackles.>$B$BLooks like the P.O.W.s are free. Time to initiate Operation: End All.'
WHERE `Id` = 26646 AND (`OfferRewardText` IS NULL OR `OfferRewardText` = '');

-- To Win a War, You Gotta Become War
-- https://www.wowhead.com/mop-classic/quest=26651
UPDATE `quest_template`
SET `OfferRewardText` = 'And now, we blow the whole damned thing up.'
WHERE `Id` = 26651 AND (`OfferRewardText` IS NULL OR `OfferRewardText` = '');

-- Detonation
-- https://www.wowhead.com/mop-classic/quest=26668
UPDATE `quest_template`
SET `OfferRewardText` = 'Did you see those orcs explode? THAT''S HOW WE DO IT IN BRAVO COMPANY! Now to clean up the rest of these jackasses.'
WHERE `Id` = 26668 AND (`OfferRewardText` IS NULL OR `OfferRewardText` = '');

-- Shadowhide Extinction
-- https://www.wowhead.com/mop-classic/quest=26692
UPDATE `quest_template`
SET `OfferRewardText` = '<Danforth''s voice comes in over the Bravo Company field kit.>$B$BHello? Is this thing on?$B$B<You hear Keeshan''s voice in the background, and some muffled scrapes as they adjust the signal.>$B$BThere we go. Good work, $N. We''re closing in on the Blackrock high command. There''s nowhere left for those dogs to run.'
WHERE `Id` = 26692 AND (`OfferRewardText` IS NULL OR `OfferRewardText` = '');

-- The Dark Tower
-- https://www.wowhead.com/mop-classic/quest=26693
UPDATE `quest_template`
SET `OfferRewardText` = '<Keeshan comes in over the Bravo Company field kit.>$B$BNow that the easy part is over, it''s time for phase two.'
WHERE `Id` = 26693 AND (`OfferRewardText` IS NULL OR `OfferRewardText` = '');
UPDATE `quest_template`
SET `RequestItemsText` = 'I hear you loud and clear, $N.'
WHERE `Id` = 26693 AND (`RequestItemsText` IS NULL OR `RequestItemsText` = '');

-- The Grand Magus Doane
-- https://www.wowhead.com/mop-classic/quest=26694
UPDATE `quest_template`
SET `OfferRewardText` = 'He teleported away? Mentioned Darkblaze? What the hell is going on here.$B$BLooks like it''s time to strap in and finish this nonsense.'
WHERE `Id` = 26694 AND (`OfferRewardText` IS NULL OR `OfferRewardText` = '');
UPDATE `quest_template`
SET `RequestItemsText` = 'I hear you loud and clear, $N.'
WHERE `Id` = 26694 AND (`RequestItemsText` IS NULL OR `RequestItemsText` = '');

-- AHHHHHHHHHHHH! AHHHHHHHHH!!!
-- https://www.wowhead.com/mop-classic/quest=26708
UPDATE `quest_template`
SET `OfferRewardText` = 'The only thing left to deal with now are the orcs holding out at Stonewatch Keep.'
WHERE `Id` = 26708 AND (`OfferRewardText` IS NULL OR `OfferRewardText` = '');
UPDATE `quest_template`
SET `RequestItemsText` = 'We''re ready for the final assault.'
WHERE `Id` = 26708 AND (`RequestItemsText` IS NULL OR `RequestItemsText` = '');

-- Showdown at Stonewatch
-- https://www.wowhead.com/mop-classic/quest=26713
UPDATE `quest_template`
SET `OfferRewardText` = '<The Bravo Company field kit beeps loudly.>$B$BCome in, $N. Are you there? If you can hear me: Blackrock has the upper hand. I repeat. Blackrock has the upper hand. GET BRAVO COMPANY OUT OF TH...'
WHERE `Id` = 26713 AND (`OfferRewardText` IS NULL OR `OfferRewardText` = '');
UPDATE `quest_template`
SET `RequestItemsText` = 'This doesn''t look good.'
WHERE `Id` = 26713 AND (`RequestItemsText` IS NULL OR `RequestItemsText` = '');

-- Darkblaze, Brood of the Worldbreaker
-- https://www.wowhead.com/mop-classic/quest=26714
UPDATE `quest_template`
SET `OfferRewardText` = '<A single tear rolls down Troteman''s left cheek.>$B$BThey died in defense of the Alliance. In defense of our kingdom! Heroes, all of them, and they will be laid to rest as such.'
WHERE `Id` = 26714 AND (`OfferRewardText` IS NULL OR `OfferRewardText` = '');

-- Triumphant Return
-- https://www.wowhead.com/mop-classic/quest=26726
UPDATE `quest_template`
SET `OfferRewardText` = 'They will never be forgotten, $N. What you and the rest of Bravo Company sacrificed in order to save Redridge will be a tale told for ages to come.$B$BWhile I can in no way make up for the loss of your friends, I feel that you must be rewarded for such a heroic deed. These are Keeshan''s possessions - the only things we found when we dredged the lake for his body. Troteman has informed me that Keeshan would have wanted you to take something as the lone surviving member of Bravo Company. Remember them, $N!'
WHERE `Id` = 26726 AND (`OfferRewardText` IS NULL OR `OfferRewardText` = '');
