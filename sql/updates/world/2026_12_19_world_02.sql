-- Restore the looping mining/tool-swing animation for Kaja'mine Troll Slaves.
-- https://www.wowhead.com/mop-classic/npc=35239/troll-slave
-- The existing default equipment set already supplies mining pick 1910.
SET NAMES utf8mb4;
UPDATE `creature_template_addon` SET emote=233 WHERE entry=35239;
