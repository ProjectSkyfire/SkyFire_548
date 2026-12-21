-- Implement Life of the Party activity casts against the selected personal guest.
-- https://www.wowhead.com/mop-classic/quest=14113/life-of-the-party
-- https://www.wowhead.com/mop-classic/quest=14153/life-of-the-party
START TRANSACTION;
DELETE FROM `spell_script_names` WHERE `spell_id` IN(66909,66910,66911,66912,66913) AND `ScriptName`='spell_kezan_party_activity';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(66909,'spell_kezan_party_activity'),
(66910,'spell_kezan_party_activity'),
(66911,'spell_kezan_party_activity'),
(66912,'spell_kezan_party_activity'),
(66913,'spell_kezan_party_activity');
COMMIT;
