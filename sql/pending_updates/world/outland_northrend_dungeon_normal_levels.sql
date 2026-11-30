-- Outland and Northrend dungeons: normal-mode creature templates carried the heroic maximum level (for example Utgarde
-- Keep trash rolled 70 to 81 in a level 68 dungeon), so every normal spawn rolled a random level up to it, with the health
-- of that level. Maximum levels follow Legends of Azeroth 5.4.8; only rows above both it and the Cataclysm Preservation
-- Project 4.3.4 and with the same minimum level are changed. Heroic templates are separate entries and untouched.
-- map 555
UPDATE `creature_template` SET `maxlevel` = 70 WHERE `entry` = 18631 AND `minlevel` = 69 AND `maxlevel` = 71; -- Cabal Cultist
UPDATE `creature_template` SET `maxlevel` = 69 WHERE `entry` = 18633 AND `minlevel` = 69 AND `maxlevel` = 70; -- Cabal Acolyte
UPDATE `creature_template` SET `maxlevel` = 70 WHERE `entry` = 18635 AND `minlevel` = 69 AND `maxlevel` = 71; -- Cabal Deathsworn
UPDATE `creature_template` SET `maxlevel` = 70 WHERE `entry` = 18637 AND `minlevel` = 69 AND `maxlevel` = 71; -- Cabal Shadow Priest
UPDATE `creature_template` SET `maxlevel` = 70 WHERE `entry` = 18794 AND `minlevel` = 69 AND `maxlevel` = 71; -- Cabal Ritualist
-- map 556
UPDATE `creature_template` SET `maxlevel` = 68 WHERE `entry` = 18318 AND `minlevel` = 67 AND `maxlevel` = 70; -- Sethekk Initiate
UPDATE `creature_template` SET `maxlevel` = 69 WHERE `entry` = 18322 AND `minlevel` = 68 AND `maxlevel` = 71; -- Sethekk Ravenguard
UPDATE `creature_template` SET `maxlevel` = 69 WHERE `entry` = 18326 AND `minlevel` = 69 AND `maxlevel` = 72; -- Sethekk Shaman
UPDATE `creature_template` SET `maxlevel` = 69 WHERE `entry` = 18327 AND `minlevel` = 67 AND `maxlevel` = 70; -- Time-Lost Controller
UPDATE `creature_template` SET `maxlevel` = 69 WHERE `entry` = 18472 AND `minlevel` = 69 AND `maxlevel` = 72; -- Darkweaver Syth
UPDATE `creature_template` SET `maxlevel` = 69 WHERE `entry` = 18473 AND `minlevel` = 69 AND `maxlevel` = 72; -- Talon King Ikiss
UPDATE `creature_template` SET `maxlevel` = 68 WHERE `entry` = 19428 AND `minlevel` = 68 AND `maxlevel` = 71; -- Cobalt Serpent
UPDATE `creature_template` SET `maxlevel` = 68 WHERE `entry` = 19429 AND `minlevel` = 67 AND `maxlevel` = 70; -- Avian Darkhawk
UPDATE `creature_template` SET `maxlevel` = 67 WHERE `entry` = 21891 AND `minlevel` = 67 AND `maxlevel` = 70; -- Avian Ripper
UPDATE `creature_template` SET `maxlevel` = 69 WHERE `entry` = 21904 AND `minlevel` = 68 AND `maxlevel` = 71; -- Avian Warhawk
-- map 574
UPDATE `creature_template` SET `maxlevel` = 72 WHERE `entry` = 23953 AND `minlevel` = 72 AND `maxlevel` = 81; -- Prince Keleseth
UPDATE `creature_template` SET `maxlevel` = 72 WHERE `entry` = 23954 AND `minlevel` = 72 AND `maxlevel` = 81; -- Ingvar the Plunderer
UPDATE `creature_template` SET `maxlevel` = 70 WHERE `entry` = 23956 AND `minlevel` = 70 AND `maxlevel` = 81; -- Dragonflayer Strategist
UPDATE `creature_template` SET `maxlevel` = 71 WHERE `entry` = 23960 AND `minlevel` = 70 AND `maxlevel` = 81; -- Dragonflayer Runecaster
UPDATE `creature_template` SET `maxlevel` = 70 WHERE `entry` = 23961 AND `minlevel` = 70 AND `maxlevel` = 81; -- Dragonflayer Ironhelm
UPDATE `creature_template` SET `maxlevel` = 71 WHERE `entry` = 24069 AND `minlevel` = 70 AND `maxlevel` = 80; -- Dragonflayer Bonecrusher
UPDATE `creature_template` SET `maxlevel` = 71 WHERE `entry` = 24071 AND `minlevel` = 70 AND `maxlevel` = 81; -- Dragonflayer Heartsplitter
UPDATE `creature_template` SET `maxlevel` = 70 WHERE `entry` = 24078 AND `minlevel` = 70 AND `maxlevel` = 81; -- Dragonflayer Metalworker
UPDATE `creature_template` SET `maxlevel` = 70 WHERE `entry` = 24079 AND `minlevel` = 70 AND `maxlevel` = 81; -- Dragonflayer Forge Master
UPDATE `creature_template` SET `maxlevel` = 70 WHERE `entry` = 24080 AND `minlevel` = 70 AND `maxlevel` = 81; -- Dragonflayer Weaponsmith
UPDATE `creature_template` SET `maxlevel` = 70 WHERE `entry` = 24082 AND `minlevel` = 70 AND `maxlevel` = 80; -- Proto-Drake Handler
UPDATE `creature_template` SET `maxlevel` = 70 WHERE `entry` = 24083 AND `minlevel` = 70 AND `maxlevel` = 81; -- Enslaved Proto-Drake
UPDATE `creature_template` SET `maxlevel` = 70 WHERE `entry` = 24084 AND `minlevel` = 70 AND `maxlevel` = 81; -- Tunneling Ghoul
UPDATE `creature_template` SET `maxlevel` = 70 WHERE `entry` = 24085 AND `minlevel` = 70 AND `maxlevel` = 81; -- Dragonflayer Overseer
UPDATE `creature_template` SET `maxlevel` = 72 WHERE `entry` = 24200 AND `minlevel` = 72 AND `maxlevel` = 80; -- Skarvald the Constructor
UPDATE `creature_template` SET `maxlevel` = 72 WHERE `entry` = 24201 AND `minlevel` = 72 AND `maxlevel` = 81; -- Dalronn the Controller
UPDATE `creature_template` SET `maxlevel` = 71 WHERE `entry` = 24849 AND `minlevel` = 70 AND `maxlevel` = 81; -- Proto-Drake Rider
UPDATE `creature_template` SET `maxlevel` = 70 WHERE `entry` = 24864 AND `minlevel` = 70 AND `maxlevel` = 81; -- Dragonflayer Worker
UPDATE `creature_template` SET `maxlevel` = 71 WHERE `entry` = 28410 AND `minlevel` = 70 AND `maxlevel` = 80; -- Dragonflayer Spiritualist
UPDATE `creature_template` SET `maxlevel` = 70 WHERE `entry` = 28419 AND `minlevel` = 70 AND `maxlevel` = 81; -- Frenzied Geist
UPDATE `creature_template` SET `maxlevel` = 70 WHERE `entry` = 29735 AND `minlevel` = 70 AND `maxlevel` = 81; -- Savage Worg
-- map 575
UPDATE `creature_template` SET `maxlevel` = 79 WHERE `entry` = 26536 AND `minlevel` = 78 AND `maxlevel` = 81; -- Mindless Servant
UPDATE `creature_template` SET `maxlevel` = 80 WHERE `entry` = 26550 AND `minlevel` = 79 AND `maxlevel` = 81; -- Dragonflayer Deathseeker
UPDATE `creature_template` SET `maxlevel` = 80 WHERE `entry` = 26553 AND `minlevel` = 79 AND `maxlevel` = 81; -- Dragonflayer Fanatic
UPDATE `creature_template` SET `maxlevel` = 80 WHERE `entry` = 26554 AND `minlevel` = 79 AND `maxlevel` = 81; -- Dragonflayer Seer
UPDATE `creature_template` SET `maxlevel` = 80 WHERE `entry` = 26555 AND `minlevel` = 79 AND `maxlevel` = 81; -- Scourge Hulk
UPDATE `creature_template` SET `maxlevel` = 80 WHERE `entry` = 26669 AND `minlevel` = 79 AND `maxlevel` = 81; -- Ymirjar Savage
UPDATE `creature_template` SET `maxlevel` = 80 WHERE `entry` = 26670 AND `minlevel` = 79 AND `maxlevel` = 81; -- Ymirjar Flesh Hunter
UPDATE `creature_template` SET `maxlevel` = 80 WHERE `entry` = 26672 AND `minlevel` = 79 AND `maxlevel` = 81; -- Bloodthirsty Tundra Wolf
UPDATE `creature_template` SET `maxlevel` = 80 WHERE `entry` = 26683 AND `minlevel` = 80 AND `maxlevel` = 82; -- Frenzied Worgen
UPDATE `creature_template` SET `maxlevel` = 80 WHERE `entry` = 26684 AND `minlevel` = 80 AND `maxlevel` = 82; -- Ravenous Furbolg
UPDATE `creature_template` SET `maxlevel` = 80 WHERE `entry` = 26685 AND `minlevel` = 80 AND `maxlevel` = 82; -- Massive Jormungar
UPDATE `creature_template` SET `maxlevel` = 80 WHERE `entry` = 26686 AND `minlevel` = 80 AND `maxlevel` = 82; -- Ferocious Rhino
UPDATE `creature_template` SET `maxlevel` = 80 WHERE `entry` = 26687 AND `minlevel` = 80 AND `maxlevel` = 82; -- Gortok Palehoof
UPDATE `creature_template` SET `maxlevel` = 80 WHERE `entry` = 26693 AND `minlevel` = 80 AND `maxlevel` = 82; -- Skadi the Ruthless
UPDATE `creature_template` SET `maxlevel` = 80 WHERE `entry` = 26694 AND `minlevel` = 79 AND `maxlevel` = 81; -- Ymirjar Dusk Shaman
UPDATE `creature_template` SET `maxlevel` = 80 WHERE `entry` = 26696 AND `minlevel` = 79 AND `maxlevel` = 81; -- Ymirjar Berserker
UPDATE `creature_template` SET `maxlevel` = 80 WHERE `entry` = 26893 AND `minlevel` = 80 AND `maxlevel` = 82; -- Grauf
UPDATE `creature_template` SET `maxlevel` = 73 WHERE `entry` = 27327 AND `minlevel` = 73 AND `maxlevel` = 81; -- Ritual Target
UPDATE `creature_template` SET `maxlevel` = 80 WHERE `entry` = 28368 AND `minlevel` = 79 AND `maxlevel` = 81; -- Ymirjar Necromancer
UPDATE `creature_template` SET `maxlevel` = 80 WHERE `entry` = 29281 AND `minlevel` = 80 AND `maxlevel` = 82; -- Svala
-- map 578
UPDATE `creature_template` SET `maxlevel` = 81 WHERE `entry` = 27447 AND `minlevel` = 81 AND `maxlevel` = 82; -- Varos Cloudstrider
UPDATE `creature_template` SET `maxlevel` = 80 WHERE `entry` = 27633 AND `minlevel` = 79 AND `maxlevel` = 81; -- Azure Inquisitor
UPDATE `creature_template` SET `maxlevel` = 80 WHERE `entry` = 27635 AND `minlevel` = 79 AND `maxlevel` = 81; -- Azure Spellbinder
UPDATE `creature_template` SET `maxlevel` = 80 WHERE `entry` = 27636 AND `minlevel` = 79 AND `maxlevel` = 81; -- Azure Ley-Whelp
UPDATE `creature_template` SET `maxlevel` = 80 WHERE `entry` = 27638 AND `minlevel` = 79 AND `maxlevel` = 81; -- Azure Ring Guardian
UPDATE `creature_template` SET `maxlevel` = 80 WHERE `entry` = 27639 AND `minlevel` = 79 AND `maxlevel` = 81; -- Ring-Lord Sorceress
UPDATE `creature_template` SET `maxlevel` = 80 WHERE `entry` = 27640 AND `minlevel` = 79 AND `maxlevel` = 81; -- Ring-Lord Conjurer
UPDATE `creature_template` SET `maxlevel` = 81 WHERE `entry` = 27654 AND `minlevel` = 81 AND `maxlevel` = 82; -- Drakos the Interrogator
UPDATE `creature_template` SET `maxlevel` = 81 WHERE `entry` = 27655 AND `minlevel` = 81 AND `maxlevel` = 82; -- Mage-Lord Urom
UPDATE `creature_template` SET `maxlevel` = 81 WHERE `entry` = 27656 AND `minlevel` = 81 AND `maxlevel` = 82; -- Ley-Guardian Eregos
UPDATE `creature_template` SET `maxlevel` = 80 WHERE `entry` = 28276 AND `minlevel` = 79 AND `maxlevel` = 81; -- Greater Ley-Whelp
-- map 599
UPDATE `creature_template` SET `maxlevel` = 78 WHERE `entry` = 27960 AND `minlevel` = 77 AND `maxlevel` = 81; -- Dark Rune Warrior
UPDATE `creature_template` SET `maxlevel` = 78 WHERE `entry` = 27961 AND `minlevel` = 77 AND `maxlevel` = 81; -- Dark Rune Worker
UPDATE `creature_template` SET `maxlevel` = 78 WHERE `entry` = 27962 AND `minlevel` = 77 AND `maxlevel` = 81; -- Dark Rune Elementalist
UPDATE `creature_template` SET `maxlevel` = 78 WHERE `entry` = 27963 AND `minlevel` = 77 AND `maxlevel` = 81; -- Dark Rune Theurgist
UPDATE `creature_template` SET `maxlevel` = 78 WHERE `entry` = 27964 AND `minlevel` = 77 AND `maxlevel` = 80; -- Dark Rune Scholar
UPDATE `creature_template` SET `maxlevel` = 78 WHERE `entry` = 27965 AND `minlevel` = 77 AND `maxlevel` = 80; -- Dark Rune Shaper
UPDATE `creature_template` SET `maxlevel` = 78 WHERE `entry` = 27966 AND `minlevel` = 78 AND `maxlevel` = 81; -- Dark Rune Controller
UPDATE `creature_template` SET `maxlevel` = 78 WHERE `entry` = 27969 AND `minlevel` = 77 AND `maxlevel` = 81; -- Dark Rune Giant
UPDATE `creature_template` SET `maxlevel` = 78 WHERE `entry` = 27970 AND `minlevel` = 78 AND `maxlevel` = 81; -- Raging Construct
UPDATE `creature_template` SET `maxlevel` = 78 WHERE `entry` = 27971 AND `minlevel` = 77 AND `maxlevel` = 81; -- Unrelenting Construct
UPDATE `creature_template` SET `maxlevel` = 78 WHERE `entry` = 27972 AND `minlevel` = 78 AND `maxlevel` = 81; -- Lightning Construct
UPDATE `creature_template` SET `maxlevel` = 79 WHERE `entry` = 27975 AND `minlevel` = 79 AND `maxlevel` = 82; -- Maiden of Grief
UPDATE `creature_template` SET `maxlevel` = 79 WHERE `entry` = 27977 AND `minlevel` = 79 AND `maxlevel` = 82; -- Krystallus
UPDATE `creature_template` SET `maxlevel` = 79 WHERE `entry` = 27978 AND `minlevel` = 79 AND `maxlevel` = 82; -- Sjonnir The Ironshaper
-- map 600
UPDATE `creature_template` SET `maxlevel` = 76 WHERE `entry` = 26620 AND `minlevel` = 75 AND `maxlevel` = 81; -- Drakkari Guardian
UPDATE `creature_template` SET `maxlevel` = 73 WHERE `entry` = 26621 AND `minlevel` = 72 AND `maxlevel` = 81; -- Ghoul Tormentor
UPDATE `creature_template` SET `maxlevel` = 76 WHERE `entry` = 26622 AND `minlevel` = 75 AND `maxlevel` = 80; -- Drakkari Bat
UPDATE `creature_template` SET `maxlevel` = 76 WHERE `entry` = 26623 AND `minlevel` = 76 AND `maxlevel` = 81; -- Scourge Brute
UPDATE `creature_template` SET `maxlevel` = 75 WHERE `entry` = 26624 AND `minlevel` = 74 AND `maxlevel` = 81; -- Wretched Belcher
UPDATE `creature_template` SET `maxlevel` = 75 WHERE `entry` = 26625 AND `minlevel` = 74 AND `maxlevel` = 81; -- Darkweb Recluse
UPDATE `creature_template` SET `maxlevel` = 75 WHERE `entry` = 26626 AND `minlevel` = 74 AND `maxlevel` = 81; -- Scourge Reanimator
UPDATE `creature_template` SET `maxlevel` = 74 WHERE `entry` = 26628 AND `minlevel` = 74 AND `maxlevel` = 81; -- Drakkari Scytheclaw
UPDATE `creature_template` SET `maxlevel` = 76 WHERE `entry` = 26630 AND `minlevel` = 76 AND `maxlevel` = 82; -- Trollgore
UPDATE `creature_template` SET `maxlevel` = 76 WHERE `entry` = 26631 AND `minlevel` = 76 AND `maxlevel` = 82; -- Novos the Summoner
UPDATE `creature_template` SET `maxlevel` = 76 WHERE `entry` = 26632 AND `minlevel` = 76 AND `maxlevel` = 82; -- The Prophet Tharon'ja
UPDATE `creature_template` SET `maxlevel` = 76 WHERE `entry` = 26635 AND `minlevel` = 74 AND `maxlevel` = 81; -- Risen Drakkari Warrior
UPDATE `creature_template` SET `maxlevel` = 75 WHERE `entry` = 26636 AND `minlevel` = 74 AND `maxlevel` = 81; -- Risen Drakkari Soulmage
UPDATE `creature_template` SET `maxlevel` = 75 WHERE `entry` = 26637 AND `minlevel` = 74 AND `maxlevel` = 81; -- Risen Drakkari Handler
UPDATE `creature_template` SET `maxlevel` = 76 WHERE `entry` = 26638 AND `minlevel` = 75 AND `maxlevel` = 81; -- Risen Drakkari Bat Rider
UPDATE `creature_template` SET `maxlevel` = 76 WHERE `entry` = 26639 AND `minlevel` = 75 AND `maxlevel` = 81; -- Drakkari Shaman
UPDATE `creature_template` SET `maxlevel` = 75 WHERE `entry` = 26641 AND `minlevel` = 74 AND `maxlevel` = 81; -- Drakkari Gutripper
UPDATE `creature_template` SET `maxlevel` = 74 WHERE `entry` = 26674 AND `minlevel` = 74 AND `maxlevel` = 80; -- Darkweb Hatchling
UPDATE `creature_template` SET `maxlevel` = 76 WHERE `entry` = 26830 AND `minlevel` = 76 AND `maxlevel` = 81; -- Risen Drakkari Death Knight
UPDATE `creature_template` SET `maxlevel` = 76 WHERE `entry` = 27483 AND `minlevel` = 76 AND `maxlevel` = 82; -- King Dred
UPDATE `creature_template` SET `maxlevel` = 75 WHERE `entry` = 27871 AND `minlevel` = 74 AND `maxlevel` = 81; -- Flesheating Ghoul
-- map 604
UPDATE `creature_template` SET `maxlevel` = 78 WHERE `entry` = 29304 AND `minlevel` = 78 AND `maxlevel` = 82; -- Slad'ran
UPDATE `creature_template` SET `maxlevel` = 78 WHERE `entry` = 29305 AND `minlevel` = 78 AND `maxlevel` = 82; -- Moorabi
UPDATE `creature_template` SET `maxlevel` = 78 WHERE `entry` = 29306 AND `minlevel` = 78 AND `maxlevel` = 82; -- Gal'darah
UPDATE `creature_template` SET `maxlevel` = 78 WHERE `entry` = 29307 AND `minlevel` = 78 AND `maxlevel` = 82; -- Drakkari Colossus
UPDATE `creature_template` SET `maxlevel` = 70 WHERE `entry` = 29637 AND `minlevel` = 70 AND `maxlevel` = 80; -- Crafty Snake
UPDATE `creature_template` SET `maxlevel` = 77 WHERE `entry` = 29768 AND `minlevel` = 77 AND `maxlevel` = 81; -- Unyielding Constrictor
UPDATE `creature_template` SET `maxlevel` = 77 WHERE `entry` = 29774 AND `minlevel` = 77 AND `maxlevel` = 81; -- Spitting Cobra
UPDATE `creature_template` SET `maxlevel` = 77 WHERE `entry` = 29819 AND `minlevel` = 77 AND `maxlevel` = 81; -- Drakkari Lancer
UPDATE `creature_template` SET `maxlevel` = 77 WHERE `entry` = 29820 AND `minlevel` = 77 AND `maxlevel` = 81; -- Drakkari God Hunter
UPDATE `creature_template` SET `maxlevel` = 77 WHERE `entry` = 29822 AND `minlevel` = 77 AND `maxlevel` = 81; -- Drakkari Fire Weaver
UPDATE `creature_template` SET `maxlevel` = 77 WHERE `entry` = 29829 AND `minlevel` = 77 AND `maxlevel` = 81; -- Drakkari Earthshaker
UPDATE `creature_template` SET `maxlevel` = 76 WHERE `entry` = 29830 AND `minlevel` = 76 AND `maxlevel` = 81; -- Living Mojo
UPDATE `creature_template` SET `maxlevel` = 77 WHERE `entry` = 29832 AND `minlevel` = 77 AND `maxlevel` = 81; -- Drakkari Golem
UPDATE `creature_template` SET `maxlevel` = 77 WHERE `entry` = 29834 AND `minlevel` = 77 AND `maxlevel` = 81; -- Drakkari Frenzy
UPDATE `creature_template` SET `maxlevel` = 77 WHERE `entry` = 29838 AND `minlevel` = 77 AND `maxlevel` = 81; -- Drakkari Rhino
UPDATE `creature_template` SET `maxlevel` = 77 WHERE `entry` = 29874 AND `minlevel` = 77 AND `maxlevel` = 81; -- Drakkari Inciter
UPDATE `creature_template` SET `maxlevel` = 77 WHERE `entry` = 29931 AND `minlevel` = 77 AND `maxlevel` = 81; -- Drakkari Rhino
-- map 608
UPDATE `creature_template` SET `maxlevel` = 77 WHERE `entry` = 29266 AND `minlevel` = 77 AND `maxlevel` = 82; -- Xevozz
UPDATE `creature_template` SET `maxlevel` = 77 WHERE `entry` = 29312 AND `minlevel` = 77 AND `maxlevel` = 82; -- Lavanthor
UPDATE `creature_template` SET `maxlevel` = 77 WHERE `entry` = 29313 AND `minlevel` = 77 AND `maxlevel` = 82; -- Ichoron
UPDATE `creature_template` SET `maxlevel` = 77 WHERE `entry` = 29314 AND `minlevel` = 77 AND `maxlevel` = 82; -- Zuramat the Obliterator
UPDATE `creature_template` SET `maxlevel` = 77 WHERE `entry` = 29315 AND `minlevel` = 77 AND `maxlevel` = 82; -- Erekem
UPDATE `creature_template` SET `maxlevel` = 77 WHERE `entry` = 29316 AND `minlevel` = 77 AND `maxlevel` = 82; -- Moragg
UPDATE `creature_template` SET `maxlevel` = 76 WHERE `entry` = 29395 AND `minlevel` = 76 AND `maxlevel` = 80; -- Erekem Guard
