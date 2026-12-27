-- Medical Supplies: restore the request-items page separately from its reward text.
-- Reference: https://www.wowhead.com/quest=29797/medical-supplies (Progress).
UPDATE `quest_template` SET `RequestItemsText`='Did you find the boxes I spoke of?' WHERE `Id`=29797 AND COALESCE(`RequestItemsText`,'')='';
