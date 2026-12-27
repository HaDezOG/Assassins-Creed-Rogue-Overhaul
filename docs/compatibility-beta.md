# Rogue Overhaul 2.11.4-beta: compatibility triage

This is an experimental source branch, not a supported public release. Do not
overwrite the shipped ASIs until the runtime matrix below is green.

## Reports investigated

- Debug menu black screen after its log says Ready, with third-party trainers
  and texture replacement mods: successful fingerprint scanning does not prove
  successful graphics hook installation. Previous fallback changed the shared
  DXGI Present table; the beta instead captures the game swap chain through
  its factory/device creation, preserves the original per instance, and does
  not follow guessed wrapper pointers or patch the shared table. It deliberately
  refuses to install the overlay if the game swap chain was missed. The menu
  may therefore be unavailable on some late-loading configurations.
- Steam overlay / FPS counter appears invisible: test Steam Shift+Tab, the
  built-in counter, RTSS and ReShade separately. The HUD now restores temporary
  pixel and geometry constant-buffer bindings, restores other modified bindings
  even when a replacement fails, and keeps the original draw when painting fails.
- Intermittent HUD: initialization now checks device identity, avoids competing
  background re-hooks and does not permanently classify a failed texture readback.
  Device recreation may fall back to vanilla rather than reusing stale resources.
- Red swords / pink materials: both creation hooks validate dimensions, BC1
  row pitch, all mip allocations and preserve the original texture on failure.
  BC1 endpoint order and transparent index meaning are maintained. The debug
  menu waits for streamed texture references (bounded retry), avoids caching
  an empty material before streaming, and skips new red-material mutations
  during detected cinematics. Since recent crashes also followed material replacement, the default is now the safer shared atlas route; NPC blades may be tinted too. The original player-only clone feature is disabled by default and opt-in via [Compatibility] PlayerOnlyRedBlades=1. A missing or unrecognized signature is not
  treated as proof that a texture should be modified.
- Crash log: execute access violation 0xC0000005 at 0x40125E20. This is a bad
  branch target, not proof that PatchFix caused the crash. An ambiguous signature
  now fails closed; startup callback targets must be executable, and a bad
  weather/red-blades operation is quarantined after its first caught fault. The local installation also logged an execute fault at 0x100000001 after material replacement; this is correlation, not proof of causation.
  The actual root cause of this crash is still unconfirmed.
- Installer: preserves ChartMinimap=0 rather than overriding the user.

## Testing procedure (save a backup of your game and configuration first)

1. Clean official game, no plugins; load an existing save, open map, enter a
   cinematic, close game. Record exe SHA-256 and PE timestamp.
2. ASI loader only; then each plugin separately: Menu-Background, Cheats,
   Red-Blades, Sharp-Textures, Templar-Outfit and PatchFix. Restart between
   configurations. Do not combine the standalone red-blades plugin with debug
   menu red blades in player-only experimental mode. In safe mode the HUD or standalone plugin is elected as the sole atlas owner automatically.
3. Each prior combination with Steam Overlay (Shift+Tab + FPS counter), RTSS,
   ReShade, Resorep PS buttons, AC5Tool and trainer, one additional mod at a time.
4. For the HUD: open map, pause, inventory, map again, fast travel, naval combat,
   loading screens, cinematic transition, alt-tab and resolution change. Test
   16:9, 21:9, 32:9; windowed and fullscreen.
5. Red blades: equip/unequip both swords, switch outfits, fast travel, reload
   save and play cutscenes. Ensure transparency and other textures remain correct.
6. Weather: default/auto then each weather on land and sea; storyline-controlled
   weather should remain automatic, with no repeated exceptions.
7. Repeat with Steam and Ubisoft Connect executables, languages incl. Polish,
   Windows 10/11 and NVIDIA/AMD/Intel if available. Proton is a separate matrix.

## Troubleshooting toggles

Use INIs in plugins/ and restart when changing the rendering stack:
- Menu-Background INI: [Game] Enabled=0 bypasses replacements; [HUD]
  ChartMinimap=0 and Colours=0 test vanilla map/icons; [Menu] Buttons=0 for
  another controller texture mod; [Weapons] RedBlades=0; [Outfit]
  BlackNeckerchief=0. Stop the game before changing .asi files.
- Cheats INI: [Compatibility] DirectInputHooks=0 avoids the shared DirectInput
  hook (keyboard/mouse capture may be less complete). [Menu] RedBlades=0. [Compatibility] PlayerOnlyRedBlades=0 is the default safe atlas mode; setting 1 is experimental and should not be used for release testing. Restart after toggling.
- If cutscenes remain pink, isolate the outfit plugin as it modifies the forge
  archive. Restore the archive using the mod's documented undo procedure or
  a verified backup; simply removing its ASI does not undo file changes.
- Do not rename third-party files or delete saves automatically. Collect
  logs before reinstalling. Include the executable hash, plugin versions,
  Windows/GPU/driver details, monitor mode, mods list and exact reproduction
  steps. For crashes include the minidump if available (review for personal data).

## Validation

Local Windows C syntax and compile/link checks: HUD, debug menu and standalone
red-blades plugin. BC1 regression test: passed opaque/index mode, alpha-index
preservation, equal endpoints, padded pitch, invalid pitch and tiny mip tests.
No in-game runtime verification on this branch, no claim of complete compatibility.
The shipped ASIs on main remain unchanged; the CI workflow builds test artifacts
using the checked-in signature table. Verify the native MinGW build too.
