# Professor Layton and the Miracle Mask · Native PC Kit

<a href="https://recomplauncher.com"><picture><source media="(prefers-color-scheme: dark)" srcset="https://recomplauncher.com/assets/press/launcher/badge-light.svg"><img alt="Get it on RecompLauncher" src="https://recomplauncher.com/assets/press/launcher/badge-dark.svg" height="48"></picture></a>

> **AI disclosure** — This kit was developed with the help of artificial intelligence (AI).

Build a native Windows or Linux version of *Professor Layton and the Miracle Mask* from your own Nintendo 3DS copy. The game's ARM code is recompiled to C by [3dsrecomp](https://github.com/fearkov/3dsrecomp) and compiled on your PC. [Zakuro](https://github.com/fearkov/zakuro) runs it with its own kernel, services, GPU and sound. This kit targets the **European release (`00040000000A8600`)** and turns on the 60 FPS cheat automatically. The kit contains no game code or data.

[Requirements](#requirements) · [Installing](#installing) · [Linux](#linux-x86-64) · [Install folder](#the-install-folder) · [Shortcuts](#shortcuts) · [Controls](#controls) · [Fast forward](#fast-forward) · [Textures](#textures) · [Cheats](#cheats) · [Saves and save states](#saves-and-save-states) · [Building](#building-from-source) · [Credits](#credits)

## Requirements

- Windows 10 or 11 x64, or Linux x86-64 with glibc 2.35 or newer and ALSA.
- A Vulkan-capable GPU with current drivers.
- Your own **decrypted European** copy (`.3ds`, `.cci`, `.cxi` or `.cia`, title ID `00040000000A8600`).
- About 1 GB of temporary build space, plus room for the copy. Preparing compiles the generated C locally with gcc or clang if your system has one. Otherwise it downloads Zig 0.17.0 (about 100 MB, checked against its SHA-256), uses it for that build only and deletes it afterwards.

## Installing

**With RecompLauncher.** Add the extracted release in the Developer tab using **Add a build**, then select your decrypted copy in **Easy Setup**. Select **Set Up**, wait for compilation to finish, and press **Play**. You can change the screen layout, window mode, resolution and volume in the launcher. The copy is kept with the install, so later builds can run without the original file.

**Windows x64 (setup).** Download and extract the Windows ZIP, then open `LaytonMiracleMask-Setup.exe`. Select your decrypted copy, optionally a C compiler (gcc, clang or zig; leave it empty to use one on your PC or a downloaded Zig), and the install folder, then click **Install**. The setup copies the game program into that folder, compiles your copy there and shows the log. When it finishes, click **Play** or open `LaytonMiracleMask.exe` in the install folder. Opening `LaytonMiracleMask.exe` in the extracted ZIP before installing also brings up the setup.

![The setup](docs/images/setup.png)

## Linux x86-64

Download the AppImage or extract the Linux tarball. From a terminal, give the AppImage execute permission, prepare your copy, and then run it without arguments to play.

```bash
chmod +x ./LaytonMiracleMask-vX.Y-linux-x64.AppImage
./LaytonMiracleMask-vX.Y-linux-x64.AppImage --prepare --game="/path/to/Miracle Mask.3ds"
./LaytonMiracleMask-vX.Y-linux-x64.AppImage
```

For the tarball use `./AppRun` in place of the AppImage filename. If FUSE is unavailable, place `--appimage-extract-and-run` before `--prepare` (or before any other game arguments). On Linux the standalone AppImage or `AppRun` uses `$XDG_DATA_HOME/layton-miracle-mask-recomp` (default `~/.local/share/layton-miracle-mask-recomp`). Set `RECOMPLAUNCHER_DATA` to use another data directory. The Windows standalone ZIP uses its extracted folder by default.

### Updating and recompiling

To update a Windows install, extract the new ZIP and run its setup again with the same install folder. Saves, settings, textures and cheats stay, and the hints Zakuro gathered while you played make the new build more complete. RecompLauncher uses the copy it kept during setup. For a manual build, run the program with `--prepare` to check or rebuild the kept copy. The build is skipped when the cached library is current. `--game=PATH` selects a different copy.

## The install folder

With RecompLauncher these paths are under `recompdata`. The launcher can back up saves, save states and the settings file, and **Open Mods Folder** opens `textures`. Existing standalone saves can be copied manually into the corresponding data folders.

```text
LaytonMiracleMask\
├─ game\                   game.3ds, the copy of your game kept for play and rebuilds
├─ recompiled\             00040000000A8600.dll (the recompiled code) and the hints Zakuro adds while you play
├─ saves\                  save data
├─ states\                 save states (slots 1 to 9)
├─ cheats\                 00040000000A8600.txt: the 60 FPS cheat, on
├─ textures\               custom texture packs (Citra / Azahar format)
├─ texture-dump\           textures dumped while you play
├─ logs\                   zakuro.log and zakuro.previous.log
├─ cache\                  temporary build files and managed caches
└─ data\                   Zakuro settings in zakuro/settings.toml
```

## Shortcuts

Press **Esc** or **F1** while playing to open Zakuro's menu over the game: settings, cheats, save states and the list of current shortcuts.

The menu's **Help** button says what the program is, copies the details a bug report needs, opens the logs folder and links to this page. The menus come in English, Português (Brasil), Español, Français, Deutsch, Italiano and 日本語: pick one in **Settings > Display > Language**. It changes at once and starts as the system's language.

| Key | Controller | Action |
| --- | --- | --- |
| **F1** / **Esc** | **Home** | Menu (closes Settings or Cheats first) |
| **F2** | — | Save state to the current slot |
| **F3** | — | Next save slot (9 wraps to 1; a popup shows the slot) |
| **F4** | — | Load state from the current slot |
| **F5** | — | Custom textures on / off |
| **Tab** | **R3** | Toggle fast forward |
| **F9** | — | Next screen layout |
| **F10** | — | Top or bottom screen alone |
| **F11** | — | Fullscreen |
| **M** (held) | — | Blow into the microphone |
| Right mouse drag | — | Tilt the console |

### Changing shortcuts

Open **Settings → Shortcuts**. Each shortcut has a keyboard cell and a controller cell.

- **Keyboard:** click the cell, then press the key.
- **Controller:** click the cell, hold one button or two buttons together (L2 + R2, L3 + R3…), then let go. The first two buttons pressed count.
- **×** next to a cell unbinds it. **Default shortcuts** restores all of them. **Esc** cancels a change.

A key or combination that another shortcut had moves to the new one; L2 + R2 and R2 + L2 are the same combination. While a combination is held its buttons don't reach the game, so a shortcut on L2 + R2 doesn't also press ZL / ZR. A two-button combination wins over a single-button shortcut on one of its buttons. **Esc** always opens the menu and can't be rebound.

## Controls

Open **Settings → Controls**. Click a binding, then press and release a key or button; Esc cancels. The **Held now** line at the top shows the 3DS buttons you are pressing. Controller buttons that Windows has no name for are saved by number.

## Fast forward

Press **Tab**, or the controller shortcut (R3 by default), to switch between normal speed and fast forward. Set the limit in **Settings → System → Fast forward limit**: at least 100%, 200% (twice normal speed) by default. The overlay shows the limit; the speed you actually reach depends on your PC.

**The sound speeds up with the game and keeps its pitch** (2x at 200%, up to 8x). If your PC can't reach the limit, the sound follows the real speed instead of cutting out, and when you turn fast forward off it eases back to normal speed. Each session starts at normal speed and remembers the limit.

## Textures

Custom textures use the **Citra / Azahar format** (`tex1_WxH_HASH_FMT.png`). They need **Settings → Graphics → Draw the 3D on the GPU**.

1. Copy the pack's textures into `textures\` in the install folder. A pack made for Citra or Azahar keeps them in `load/textures/<title id>/`; copy what is inside that folder.
2. Turn on **Settings → Textures → Use custom textures**, or press **F5** while playing.

If the pack has a `pack.json`, Zakuro reads its `use_new_hash`, `flip_png_files` and `textures` (hash → file) entries. `skip_mipmap` is ignored: Zakuro always makes the mip levels.

To start a pack of your own, turn on **Dump textures** in the same tab. Textures go to `texture-dump\` as the game uploads them, at the **Dump size** you choose. **Open the textures folder** and **Open the dump folder** open both folders.

## Cheats

Cheats use the **Citra format** and live in `cheats\00040000000A8600.txt`. The first preparation enables the 60 FPS cheat if that file does not already exist.

Open **Esc → Cheats** to turn entries on or off. Add your own entries to the same file: a `[Name]` line, an optional `*citra_enabled` line to start it on, then the code lines.

## Saves and save states

- **Saves** are in `saves\`. Back up the whole folder before reinstalling or trying a new build.
- **Save states** are in `states\00040000000A8600\1.state` to `9.state`. **F2** saves, **F4** loads and **F3** picks the slot; the menu's save-state card does the same. A save state holds the running code, so after a recompile prefer the game's own saves.
- **Logs** are in `logs\zakuro.log`, with the previous session in `logs\zakuro.previous.log`. Remove personal paths before posting excerpts.
- **Setup errors** appear in the setup's build log (**Copy** puts it on the clipboard), in RecompLauncher's setup log, or in the terminal for a manual build.

## Building from source

Build Zakuro 0.2.33 with both patches. The portable game includes 3dsrecomp at the revision pinned by Zakuro's lockfile.

```bash
git clone https://github.com/fearkov/zakuro.git
cd zakuro
git checkout 0.2.33
git apply --whitespace=nowarn ../kit/zakuro-local.patch
git apply --whitespace=nowarn ../kit/recomplauncher.patch
cargo build --locked --release -p zakuro-game
```

The Windows setup is a small Win32 program in `kit/setup`. Build it with MinGW-w64 (`KIT_VERSION=1.2 sh kit/setup/build_setup.sh`); it installs the `LaytonMiracleMask.exe` placed beside it.

On Linux install the build libraries `libasound2-dev`, `libudev-dev` and `pkg-config`. To cross-compile for Windows from Linux, install MinGW-w64, add the `x86_64-pc-windows-gnu` Rust target and run the build with `RUSTFLAGS='-C link-self-contained=no'` and `--target x86_64-pc-windows-gnu`.

<details>
<summary>What the patch changes in Zakuro</summary>

| Area | Change |
| --- | --- |
| `crates/game` (new) | The game's own `.exe`: finds the ROM in `game\` and the DLL in `recompiled\`, points APPDATA and LOCALAPPDATA at `data\`, opens straight into the game |
| Local files | With `ZAKURO_GAME_LAYOUT=1`, saves go in `saves\`, textures in `textures\` and the log in `logs\`; `zakuro.exe` keeps its files beside it |
| Recompile | Deletes the build files (about 1 GB) after a successful build |
| Interface | New theme; pause menu with save-state slots and the shortcut list; Settings window with Display, Graphics, Textures, System, Sound, Controls and Shortcuts tabs |
| Shortcuts | Rebindable keys and controller combinations of up to two buttons, with unbind |
| Fast forward | Toggle, a limit setting, sound sped up at the same pitch |
| Controllers | Switch Pro through SDL3; other controllers through gilrs / Windows.Gaming.Input, presses read from the controller's state |
| Textures | Dumping while playing; custom textures on or off without restarting |
| Tracing | The `ZAKURO_TRACE_FRAMES` / `ZAKURO_TRACE_WATCH` frame pacing tracer |

</details>

## Packaging a release

The **PC kits** [GitHub Actions workflow](.github/workflows/linux-appimage.yml) builds and checks the portable Windows and Linux downloads. A tag such as `v1.2` stages the ZIP, AppImage and tarball in a release draft. The Windows ZIP carries the setup, the game program and `recomplauncher.json`; each Linux package contains `recomplauncher.json` too. To package Linux locally, run `sh kit/linux/package.sh <built LaytonMiracleMask> vX.Y dist`.

## Credits

| Project | Contribution |
| --- | --- |
| [Reshiban · 60FPS-AR-CHEATS-3DS](https://github.com/Reshiban/60FPS-AR-CHEATS-3DS) | The 60 FPS cheat (from its database, based on the [GBAtemp 60 FPS thread](https://gbatemp.net/threads/60-fps-patches-cheat-codes-releases-and-discussion.550527/) by Hazerou) |
| [fearkov · Zakuro](https://github.com/fearkov/zakuro) | 3DS runtime: kernel and services (HLE), Vulkan GPU renderer, sound, cheats, texture packs, save states |
| [fearkov · 3dsrecomp](https://github.com/fearkov/3dsrecomp) | 3DS static recompiler (ARM to C) |
| [SDL](https://libsdl.org/) | Switch Pro controller input on Windows |
| [Zig](https://ziglang.org/) | The C compiler preparation downloads when the system has none |
| [AppImage](https://appimage.org/) | The Linux installer's format (appimagetool and its runtime) |
| Citra / [Azahar](https://github.com/azahar-emu/azahar) | The texture pack and cheat formats |

## License

The kit's code (the setup, the Linux installer and the workflows) and the changes to Zakuro in `kit/zakuro-local.patch` are licensed under the [GNU General Public License v3.0 or later](LICENSE). Zakuro and 3dsrecomp are MIT-licensed; their notices stay with their code. See `files\SDL3-LICENSE.txt` for SDL's license (zlib). The 60 FPS cheat keeps its original authorship.

*Professor Layton and the Miracle Mask* belongs to Level-5 and Nintendo. Use your own legally obtained copy of the game. Keep the game files, saves and the generated install folder private.
