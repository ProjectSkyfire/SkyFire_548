-- Explain optional selected-NPC capture for the existing GM note command.
UPDATE `command` SET `help`='Syntax: .gm note $note  Saves a GM note with realm, account, character, timestamp, and current location. If an NPC is selected, also captures its entry and persistent spawn GUID when available. Notes are limited to 255 characters.' WHERE `name`='gm note';
