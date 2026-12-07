# Resident Evil HD Remaster — UI Speed Tweaks

An ASI mod for Resident Evil / Biohazard HD REMASTER that shortens the "Loading..." and "Saving..." messages and the "Load successful." / "Save successful." notices, speeds up the shared screen fades, confirms the notice about the data-access icon, skips the startup logos, opening movie and "Press any key" screen, and shows only the ink ribbon question when you check a typewriter. It changes UI timing; it does not increase rendering FPS or disk throughput.

[한국어](README.ko.md)

## Supported environment

The current Steam version of Resident Evil / Biohazard HD REMASTER (`bhd.exe`, 2026 update), with a 32-bit ASI loader that loads the `scripts` folder. Other builds, including older Steam builds and the GOG version, are not supported: the mod checks the game code first and changes nothing if it does not match.

## Installation

1. Exit the game. Back up your current `scripts` folder.
2. Open the folder containing `bhd.exe`. In Steam, right-click the game and choose **Manage → Browse local files**.
3. Copy `scripts/RE1HD.UISpeedTweaks.asi` and `scripts/RE1HD.UISpeedTweaks.ini` from the package into the game's `scripts` folder. Create that folder if necessary. Keep your existing ASI loader and other mod files.
4. Start the game. When updating, keep your existing INI if you have customized it.

The package does not include an ASI loader. If you do not already use one (for example from Fusion Fix or RE1 HD Annotated Map), put the **Win32** `dinput8.dll` from [Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader) beside `bhd.exe` before starting the game. Back up any existing `dinput8.dll` instead of overwriting it.

## Settings

Edit `scripts/RE1HD.UISpeedTweaks.ini`, then restart the game:

```ini
[Timing]
WaitSeconds=0.3
FadeSpeed=2.0

[Notices]
NoticeSeconds=0.3
AutoConfirm=1
AutoConfirmSeconds=0.2

[Startup]
SkipIntro=1
SkipPressStart=1

[Typewriter]
SkipTypewriterMessage=1
```

- `WaitSeconds`: shortest time the "Loading..." and "Saving..." messages stay on screen. Range `0`–`30` seconds, default `0.3`; `2` is the original. Saving and loading still have to finish before the game continues.
- `FadeSpeed`: speed multiplier for the shared screen fade. Range `0.1`–`20`, default `2`. `1` keeps the original speed, `2` halves the duration and `3` uses one third. Instant transitions stay instant.
- `NoticeSeconds` (`[Notices]` section): how long "Load successful." and "Save successful." stay on screen. Range `0`–`30` seconds, default `0.3`; `2` is the original. Error messages are unchanged.
- `AutoConfirm` (`[Notices]` section): `1` (default) confirms the notice about the data-access icon shown at startup, as if you pressed the action button. Error messages (for example not enough free space) still wait for you. `0` restores the original behavior.
- `AutoConfirmSeconds` (`[Notices]` section): how long that notice stays on screen before it is confirmed. Range `0`–`3` seconds, default `0.2`.
- `SkipIntro` (`[Startup]` section): `1` (default) skips the logos and the opening movie when the game starts. `0` shows them.
- `SkipPressStart` (`[Startup]` section): `1` (default) goes from the "Press any key" screen straight to the title menu, also when you return to the title. `0` waits for a key, and the title demo movie plays when you wait.
- `SkipTypewriterMessage` (`[Typewriter]` section): `1` (default) shows only the last line when you check a typewriter: the question whether to use an ink ribbon, which you still answer yourself, or, without an ink ribbon, the message that you need one. `0` restores the original messages.

Missing or invalid values use the defaults. `RE1HD.UISpeedTweaks.log` in the game folder reports whether the changes were applied and which values were read.

## Scope and removal

Fade speed applies to every caller of the shared black and colored screen fade, including scene transitions that use it. Door animations, cutscenes and other animations are outside this path. Storage and other work can still take longer than the configured UI delay.

To restore the original behavior, exit the game, remove `scripts/RE1HD.UISpeedTweaks.asi`, and restart. The INI and log may also be removed. The mod does not modify the game executable or save files.

## Build

Requires Python 3.10+ and `i686-w64-mingw32-gcc` on the build machine:

```sh
python3 build.py
```

The package is written to `dist/RE1-HD-UI-Speed-Tweaks-1.0.0.zip`. Building does not install or launch the game. The game executable and game assets are not required to build.

## License

[MIT](LICENSE). Resident Evil is owned by Capcom; this is an unofficial mod.
