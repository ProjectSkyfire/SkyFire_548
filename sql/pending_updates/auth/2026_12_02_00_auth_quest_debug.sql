-- In-game quest debugging is restricted to administrator accounts (security 3).
INSERT INTO `rbac_permissions` (`id`, `name`) VALUES
(1018, 'Command: debug quest')
ON DUPLICATE KEY UPDATE `name` = VALUES(`name`);

INSERT IGNORE INTO `rbac_linked_permissions` (`id`, `linkedId`) VALUES (196, 1018);
