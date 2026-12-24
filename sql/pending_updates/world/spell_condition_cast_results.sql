-- Spell conditions still named cast results of the 3.3.5 client, so a failed cast showed an unrelated message.
-- Conditions with a custom error (the Blasted Lands portals 65728 and 65729 among them) used 172, which is
-- "Requires Cloud Serpent Riding" here; the custom error is 184.
UPDATE `conditions` SET `ErrorType` = 184 WHERE `SourceTypeOrReferenceId` = 17 AND `ErrorTextId` > 0
 AND `SourceEntry` IN (47431, 48388, 54732, 62767, 65728, 65729);

-- The other cast results: 12 is 13 (bad targets), 13 is 14 (cannot be charmed), 27 is 29 (do not report), 39 is 42
-- (incorrect area), 97 is 100 (out of range), 103 is 106 (rooted), 111 is 114 (target aura state), 173 is 185
-- (cannot do that right now).
UPDATE `conditions` SET `ErrorType` = 13 WHERE `ErrorType` = 12 AND `SourceTypeOrReferenceId` = 17 AND `SourceEntry` IN (34367, 58151, 43315, 50894);
UPDATE `conditions` SET `ErrorType` = 14 WHERE `ErrorType` = 13 AND `SourceTypeOrReferenceId` = 17 AND `SourceEntry` = 65580;
UPDATE `conditions` SET `ErrorType` = 29 WHERE `ErrorType` = 27 AND `SourceTypeOrReferenceId` = 17 AND `SourceEntry` = 52781;
UPDATE `conditions` SET `ErrorType` = 42 WHERE `ErrorType` = 39 AND `SourceTypeOrReferenceId` = 17 AND `SourceEntry` = 43209;
UPDATE `conditions` SET `ErrorType` = 100 WHERE `ErrorType` = 97 AND `SourceTypeOrReferenceId` = 17 AND `SourceEntry` IN (56765, 47634, 47469, 47374);
UPDATE `conditions` SET `ErrorType` = 106 WHERE `ErrorType` = 103 AND `SourceTypeOrReferenceId` = 17 AND `SourceEntry` = 36554;
UPDATE `conditions` SET `ErrorType` = 114 WHERE `ErrorType` = 111 AND `SourceTypeOrReferenceId` = 17 AND `SourceEntry` = 62767 AND `ErrorTextId` = 0;
UPDATE `conditions` SET `ErrorType` = 185 WHERE `ErrorType` = 173 AND `SourceTypeOrReferenceId` = 17
 AND `SourceEntry` IN (41985, 75102, 74222, 44323, 52090, 43381, 50165, 49624);
