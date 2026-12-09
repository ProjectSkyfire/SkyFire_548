-- Show the existing quest instructions when a pet trainer is asked about progress.
-- Preserve any dialogue already present; quest-log descriptions stay unchanged.
UPDATE `quest_template` q
JOIN (SELECT DISTINCT `quest` FROM `creature_questender` WHERE `id` IN
 (63014,63061,63067,63070,63073,63075,63077,63080,63083,63086,63596,63626,64572,64582)) t ON t.quest=q.Id
SET q.RequestItemsText=q.Details
WHERE COALESCE(q.RequestItemsText,'')='' AND COALESCE(q.Details,'')<>'';
