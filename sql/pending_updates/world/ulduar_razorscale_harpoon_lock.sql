-- Remove the lock of the four Harpoon Guns.
UPDATE `gameobject_template` SET `data0` = 0 WHERE `entry` IN (194519, 194541, 194542, 194543) AND `data0` = 1635;
