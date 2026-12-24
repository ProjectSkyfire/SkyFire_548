-- Innkeepers whose gossip showed the shop line twice, the second one binding the hearthstone or opening the help text,
-- and in menus 9733, 10139, 10201 and 10202 had no visible "Make this inn your home." line.
UPDATE `gossip_menu_option` SET `OptionType` = 8, `OptionNpcflag` = 65536
    WHERE `MenuID` IN (2890, 9733, 10139, 10201, 10202) AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 3, `OptionNpcflag` = 128
    WHERE `MenuID` IN (9733, 10139, 10201, 10202) AND `OptionID` = 1;
DELETE FROM `gossip_menu_option` WHERE (`MenuID`, `OptionID`) IN ((1290, 2), (2890, 1), (9733, 2), (10139, 2), (10201, 2), (10202, 2));

-- Option 2 of menus 1294 and 7468 reads like a second shop line but opens the help text (menu 1221).
UPDATE `gossip_menu_option` SET `OptionText` = 'What can I do at an inn?', `OptionBroadcastTextID` = 4308
    WHERE `MenuID` IN (1294, 7468) AND `OptionID` = 2 AND `ActionMenuID` = 1221;

-- Option 1 of menu 7481 binds the hearthstone under the shop text.
UPDATE `gossip_menu_option` SET `OptionIcon` = 5, `OptionText` = 'Make this inn your home.', `OptionBroadcastTextID` = 2822
    WHERE `MenuID` = 7481 AND `OptionID` = 1 AND `OptionType` = 8;

-- A reagent vendor with two shop lines, and two trainers with the same training line twice.
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 8058 AND `OptionID` = 1;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcflag` = 0 WHERE (`MenuID`, `OptionID`) IN ((141, 1), (10694, 1));
