-- Check escape-pod eligibility before the shared Opening spell begins casting.
-- The script restricts only pod entry 195188 and permits other objects and item targets.
INSERT IGNORE INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES(3365,'spell_lost_isles_pod_opening');
