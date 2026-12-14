-- Remove obsolete poison vials and engineering junk from Ironforge shops.
-- References: https://www.wowhead.com/mop-classic/item=2892/empty-poison-vial
-- https://www.wowhead.com/mop-classic/item=4361/bent-copper-tube
-- https://www.wowhead.com/mop-classic/item=4363/broken-modulator
SET NAMES utf8mb4;
DELETE FROM `npc_vendor` WHERE (entry=5169 AND item IN(2892,3775,5237,6947,10918)) OR (entry=5175 AND item IN(4361,4363));
