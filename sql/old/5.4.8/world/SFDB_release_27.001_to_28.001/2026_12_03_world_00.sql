INSERT INTO `command` (`name`, `permission`, `help`) VALUES
('debug quest', 1018, 'Syntax: .debug quest [on|off]\nAdministrator only (security 3). With no argument, show status. Enable to display hidden quest mechanic reward spells and report turn-in reward spell IDs to your character. Disable to restore normal quest displays. Does not change quest effects or other players. Defaults off and resets on logout. Reopen quest dialogue after toggling.')
ON DUPLICATE KEY UPDATE `permission` = VALUES(`permission`), `help` = VALUES(`help`);
