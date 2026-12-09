-- Dedicated permission for delivering the caller's pending auction-sale payments.
INSERT INTO `rbac_permissions` (`id`, `name`) VALUES
(1019, 'Command: auction mail now')
ON DUPLICATE KEY UPDATE `name`=VALUES(`name`);

-- Gamemaster command role; administrators inherit this role.
INSERT IGNORE INTO `rbac_linked_permissions` (`id`, `linkedId`) VALUES (197, 1019);
