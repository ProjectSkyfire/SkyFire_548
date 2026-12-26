-- Retail build 18019 lit-brazier creates (packets 96884, 97296, 97465)
-- carry type BUTTON (1), active state (0), and animation progress 255.
-- Spell-focus type (8) does not describe these animated visual objects.
-- Keep the existing displays, faction, placements and phase assignments.
UPDATE `gameobject_template` SET `type`=1
WHERE `entry` IN(209372,209373,209374) AND `type` IN(1,8);
