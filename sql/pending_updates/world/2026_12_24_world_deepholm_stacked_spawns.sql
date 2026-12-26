-- Deepholm: 88 creatures stand on the exact spot of an identical one, so two to five of them look like one.
-- Each removed spawn has the entry, phase, spawn mask, model, equipment, respawn time, wander distance, movement type and
-- flags of the kept one and stands within 0.2 yd of it.
-- Two 5.4.8 world databases (Legends of Azeroth 2024-07-22, alexkulya/pandaria_5.4.8 2026-08-16) hold exactly one spawn of
-- the entry at each spot and no second one within 10 yd. They share an ancestry. The Cataclysm TDB 434.22011 holds nearly all
-- of these stacks as well, which is where they seem to come from.
-- No addon, formation, linked respawn, pool, game event, SmartAI, vehicle or condition row uses a removed guid. None of
-- the entries has a SmartAI or C++ script. Every entry keeps at least as many spawns on the map as both databases have.
-- Not removed: at 9 of the 64 spots a further copy stays, because it differs from the kept one (it wanders 10 yd where
-- the other one stands still). Stacks in the quest phases 252 to 254 are left alone as well: no player can see them yet.
-- Format below: removed guid (kept guid).

-- Jaspertip Borer: 231941 (230465), 231971 (230495), 231972 (230491)
DELETE FROM `creature` WHERE `map` = 646 AND `id` = 42524 AND `guid` IN (231941, 231971, 231972);
-- Jaspertip Ravager: 231923 (227800)
DELETE FROM `creature` WHERE `map` = 646 AND `id` = 42525 AND `guid` IN (231923);
-- Rockslice Ripper: 228957 (227611), 228958 (227608), 228963 (227596), 228966 (227612)
DELETE FROM `creature` WHERE `map` = 646 AND `id` = 42607 AND `guid` IN (228957, 228958, 228963, 228966);
-- Twilight Priestess: 231065 (228060), 231849 (228060), 232469 (228063), 232496 (228060)
DELETE FROM `creature` WHERE `map` = 646 AND `id` = 42823 AND `guid` IN (231065, 231849, 232469, 232496);
-- Twilight Duskwarden: 227971 (226681), 231048 (226681), 231062 (228039), 231072 (228036), 231111 (228054), 231139 (228062), 231145 (228086), 231506 (228091), 231507 (227899), 231528 (228062), 231529 (228054), 231530 (228082), 231531 (228074), 231850 (227903), 232453 (227899), 232458 (227903), 232459 (228086), 232460 (228091), 232464 (228077), 232465 (228082), 232466 (228062), 232473 (228036), 232476 (228074), 232478 (228039), 232479 (228070), 232495 (228010)
DELETE FROM `creature` WHERE `map` = 646 AND `id` = 42917 AND `guid` IN (227971, 231048, 231062, 231072, 231111, 231139, 231145, 231506, 231507, 231528, 231529, 231530, 231531, 231850, 232453, 232458, 232459, 232460, 232464, 232465, 232466, 232473, 232476, 232478, 232479, 232495);
-- Dragul Giantbutcher: 231525 (228079), 231533 (228079), 232483 (228079)
DELETE FROM `creature` WHERE `map` = 646 AND `id` = 42921 AND `guid` IN (231525, 231533, 232483);
-- Twilight Laborer: 227967 (227057), 231046 (227978), 231052 (228000), 231056 (227987), 231104 (227960), 231110 (227057), 231512 (227987), 231513 (228006), 231516 (228000), 231853 (228052)
DELETE FROM `creature` WHERE `map` = 646 AND `id` = 42924 AND `guid` IN (227967, 231046, 231052, 231056, 231104, 231110, 231512, 231513, 231516, 231853);
-- Stone Trogg Ambusher: 230997 (229040)
DELETE FROM `creature` WHERE `map` = 646 AND `id` = 43134 AND `guid` IN (230997);
-- Stone Trogg Digger: 230969 (229172), 230970 (229167), 230974 (229175)
DELETE FROM `creature` WHERE `map` = 646 AND `id` = 43174 AND `guid` IN (230969, 230970, 230974);
-- Stone Trogg Berserker: 230968 (229286)
DELETE FROM `creature` WHERE `map` = 646 AND `id` = 43228 AND `guid` IN (230968);
-- Stone Trogg Geomancer: 230964 (229295)
DELETE FROM `creature` WHERE `map` = 646 AND `id` = 43234 AND `guid` IN (230964);
-- Needlerock Rider: 230965 (229314), 230966 (229355)
DELETE FROM `creature` WHERE `map` = 646 AND `id` = 43250 AND `guid` IN (230965, 230966);
-- Doomshroom: 227368 (227179), 227379 (227176), 232529 (227095), 232531 (227094), 232533 (227093), 232537 (227089), 232545 (227090), 232548 (227096), 232556 (227097), 232578 (227170)
DELETE FROM `creature` WHERE `map` = 646 AND `id` = 43388 AND `guid` IN (227368, 227379, 232529, 232531, 232533, 232537, 232545, 232548, 232556, 232578);
-- Troggzor the Earthinator: 230017 (229613)
DELETE FROM `creature` WHERE `map` = 646 AND `id` = 43456 AND `guid` IN (230017);
-- Verlok Pillartumbler: 227149 (227104)
DELETE FROM `creature` WHERE `map` = 646 AND `id` = 43513 AND `guid` IN (227149);
-- Twilight Dragonstalker: 231129 (228442), 231130 (228445), 231197 (228451), 231198 (228446)
DELETE FROM `creature` WHERE `map` = 646 AND `id` = 43992 AND `guid` IN (231129, 231130, 231197, 231198);
-- Scalesworn Cultist: 231192 (228528), 231195 (228522), 231196 (228525), 231217 (228525), 231220 (228522), 231244 (228531)
DELETE FROM `creature` WHERE `map` = 646 AND `id` = 44221 AND `guid` IN (231192, 231195, 231196, 231217, 231220, 231244);
-- Avalanchion: 229261 (228558)
DELETE FROM `creature` WHERE `map` = 646 AND `id` = 44372 AND `guid` IN (229261);
-- Mariahn the Soulcleanser: 227070 (227059)
DELETE FROM `creature` WHERE `map` = 646 AND `id` = 44647 AND `guid` IN (227070);
-- Haethen Kaul: 227601 (227582), 227724 (227582), 228748 (227582), 229005 (227582)
DELETE FROM `creature` WHERE `map` = 646 AND `id` = 44835 AND `guid` IN (227601, 227724, 228748, 229005);
-- Twilight Bloodsmith: 231010 (228404)
DELETE FROM `creature` WHERE `map` = 646 AND `id` = 45988 AND `guid` IN (231010);
