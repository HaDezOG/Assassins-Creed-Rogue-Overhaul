AC5Tools v1.03

Standalone x64 ASI plugin for Assassin's Creed Rogue ACC.exe.
Supported ACC.exe size: 67,873,496 bytes
Supported ACC.exe SHA256: E870D89433297F978DFEB9903F37C0BB1553F35D2E7D4C7847E8C40AB6B77A84

Copy these files into the Assassin's Creed Rogue game folder:
- dinput8.dll
- scripts\AC5Tools.asi
- scripts\AC5Tools.ini

Open/close menu: configured in scripts\AC5Tools.ini under [Hotkeys] MenuOpen. Default is B.
Logging is off by default. Set [Logging] EnableConsole or EnableFile to 1 in scripts\AC5Tools.ini to enable diagnostics.

Current tabs:
- Ship: God Mode, Ally Godmode, Stealth Mode, Instant Reload, Harpoon Godmode, and Wanted Level actions.
- Player: God Mode, Refill Player's Health, Stealth Mode, No Reload, Lock Consumables, Unlimited Resources, Unlimited Selling, No Fall Damage, Notoriety actions, equipment refill, Player Vanish, Desynchronize Yourself, and Inventory Add/Set.
- Animus Hacks: save patch, Complete All Challenges, Unlock All In-Game Cheats, and Allow Saving.
- Game: Player Super Speed, Time Scale, Player Super Jump, Noclip with speed controls, Finish current Abstergo PC Hack, Reset Conflict, map unfog, world upgrades, and Freeze Mission Timer.
- Unlocks: Install Global Unlocks button and queued single unlock checkboxes.
- Hotkeys: configurable menu, feature, and one-shot action hotkeys.
- System: input/window-lock toggles, logging status, process info, executable fingerprint, and patch-safety diagnostics.

Patch safety:
- Ship God Mode, Ally Godmode, Ship Stealth Mode, Ship Instant Reload, Harpoon Godmode, Stealth Mode, Player God Mode, Desynchronize Yourself, No Reload, Lock Consumables, Inventory Add/Set, Unlimited Resources, Unlimited Selling, No Fall Damage, Animus Hacks, native actions, Player Super Speed, Time Scale, Player Super Jump, Noclip, Abstergo PC Hack finish, Freeze Mission Timer, and Unlocks use guarded Rogue signatures/functions.
- Finish current Abstergo PC Hack only acts while the ring hack minigame is open, then lets the game finish the transition normally.
- Inventory Add/Set queues edits until the matching in-game item changes, then auto-clears the queued row.
- Use Install Global Unlocks at the main menu before loading a save; it stays active until the game exits.
- Missing, non-unique, already-hooked, or mismatched targets are refused cleanly.
- Console warnings are yellow and errors are red.
