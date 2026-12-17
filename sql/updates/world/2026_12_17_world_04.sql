-- Place the MoP fishing contest NPCs on the measured Booty Bay crate tops.
-- https://www.wowhead.com/mop-classic/npc=15077/riggle-bassbait
-- Each position has a flat supported 0.45-yard footprint and a clear sightline from the deck.
-- Separate corrective update: the previously applied restoration migration is immutable.
UPDATE `creature` SET `position_x`=-14471.3, `position_y`=465.0, `position_z`=19.937, `orientation`=1.57 WHERE `map`=0 AND `id`=15077;
UPDATE `creature` SET `position_x`=-14468.0, `position_y`=462.75, `position_z`=19.0592, `orientation`=1.57 WHERE `map`=0 AND `id`=15078;
UPDATE `creature` SET `position_x`=-14473.75, `position_y`=466.0, `position_z`=19.1645, `orientation`=1.57 WHERE `map`=0 AND `id`=15079;

-- Arcanist Arman's Andorhal introduction is Horde-only. An unrestricted race mask
-- incorrectly shows an Alliance quest marker on an NPC Alliance cannot use.
-- https://www.wowhead.com/mop-classic/quest=28750/the-battle-for-andorhal
-- Horde races include Horde Pandaren; neutral Pandaren are excluded.
UPDATE `quest_template` SET `RequiredRaces`=33555378 WHERE `Id`=28750;
