-- Capture the selected NPC alongside GM notes; existing notes remain unchanged.
-- Add each nullable column only when absent so staging and promoted imports agree.
SET @gm_note_target_ddl := IF(
    (SELECT COUNT(*) FROM information_schema.COLUMNS
     WHERE TABLE_SCHEMA = DATABASE() AND TABLE_NAME = 'gm_notes' AND COLUMN_NAME = 'target_npc_entry') = 0,
    'ALTER TABLE `gm_notes` ADD COLUMN `target_npc_entry` INT UNSIGNED NULL DEFAULT NULL COMMENT ''Selected NPC creature entry''',
    'DO 0');
PREPARE gm_note_target_stmt FROM @gm_note_target_ddl;
EXECUTE gm_note_target_stmt;
DEALLOCATE PREPARE gm_note_target_stmt;

SET @gm_note_target_ddl := IF(
    (SELECT COUNT(*) FROM information_schema.COLUMNS
     WHERE TABLE_SCHEMA = DATABASE() AND TABLE_NAME = 'gm_notes' AND COLUMN_NAME = 'target_npc_spawn_guid') = 0,
    'ALTER TABLE `gm_notes` ADD COLUMN `target_npc_spawn_guid` INT UNSIGNED NULL DEFAULT NULL COMMENT ''Persistent NPC spawn GUID, if available''',
    'DO 0');
PREPARE gm_note_target_stmt FROM @gm_note_target_ddl;
EXECUTE gm_note_target_stmt;
DEALLOCATE PREPARE gm_note_target_stmt;

-- Keep new and existing notes open until their reported issue is verified fixed.
SET @gm_note_target_ddl := IF(
    (SELECT COUNT(*) FROM information_schema.COLUMNS
     WHERE TABLE_SCHEMA = DATABASE() AND TABLE_NAME = 'gm_notes' AND COLUMN_NAME = 'resolved') = 0,
    'ALTER TABLE `gm_notes` ADD COLUMN `resolved` TINYINT UNSIGNED NOT NULL DEFAULT 0 COMMENT ''Issue verified resolved''',
    'DO 0');
PREPARE gm_note_target_stmt FROM @gm_note_target_ddl;
EXECUTE gm_note_target_stmt;
DEALLOCATE PREPARE gm_note_target_stmt;
