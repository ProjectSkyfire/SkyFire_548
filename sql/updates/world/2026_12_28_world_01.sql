-- None Left Behind: the captured injured sailor is alive at 99/396 health.
-- Original build-18019 capture packet 269088; preserve the permanent feign-death pose.
-- The script restores the health pool after the loader's DISABLE_POWERS handling.
UPDATE `creature_template` SET `RegenHealth`=0 WHERE `entry`=55999;
UPDATE `creature` SET `curhealth`=99 WHERE `id`=55999 AND `map`=860;
