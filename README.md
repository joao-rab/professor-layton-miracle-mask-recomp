# Professor Layton and the Miracle Mask · Native PC Kit

> **AI disclosure** — This kit was developed with the help of artificial intelligence (AI).

Build a native Windows or Linux version of *Professor Layton and the Miracle Mask* from your own Nintendo 3DS copy. The game's ARM code is recompiled to C by [3dsrecomp](https://github.com/fearkov/3dsrecomp) and compiled on your PC. [Zakuro](https://github.com/fearkov/zakuro) runs it with its own kernel, services, GPU and sound. This kit targets the **European release (`00040000000A8600`)** and turns on the 60 FPS cheat automatically. The kit contains no game code or data.

[Requirements](#requirements) · [Installing](#installing) · [Linux](#linux-x86-64) · [Install folder](#the-install-folder) · [Shortcuts](#shortcuts) · [Controls](#controls) · [Fast forward](#fast-forward) · [Textures](#textures) · [Cheats](#cheats) · [Saves and save states](#saves-and-save-states) · [Command line](#command-line) · [Building](#building-from-source) · [Credits](#credits)

![Windows setup for Professor Layton and the Miracle Mask with the game, compiler and install folder fields and a build log](docs/images/setup.png)

## Requirements

| Item | What you need |
| --- | --- |
| System | Windows 10 or 11 x64, or [Linux x86-64](#linux-x86-64) |
| GPU | A Vulkan-capable GPU with current drivers. Custom textures need the 3D drawn on the GPU. |
| Game | Your own **decrypted** copy (`.cci`, `.3ds` or `.cxi`). The setup checks the copy and refuses encrypted ones. |
| C compiler | Optional on Windows. With the field empty the setup uses Zig: one Zakuro already downloaded, or it offers to download Zig (about 100 MB). Pick `clang.exe`, `gcc.exe` or `zig.exe` to use your own. On Linux, gcc or clang. |
| Disk space | About 1 GB free for the build, plus space for the game |

**On Windows you do not need to install a compiler.** With the compiler field empty, the setup downloads Zig 0.17.0 into the install folder's `_build`, first from Zig's community mirrors and then from ziglang.org. It checks the download against its SHA-256, uses it only for this install and deletes it at the end.

Other regions run too, but the 60 FPS cheat only matches the European copy. For any other copy the setup says so in the log and skips the cheat.

## Installing

1. Download the release ZIP from this project's **Releases** page and extract all of it. Keep `LaytonMiracleMask-Setup.exe` beside the `files` folder.
2. Open **`LaytonMiracleMask-Setup.exe`**. Use the menu in the top-right corner to pick English, Brazilian Portuguese, Spanish, French, German, Italian or Japanese. This changes the setup's language only.
3. Fill in the three fields. Use **Browse** to change a path.
4. Click **Install**. The progress bar and the **Build log** show each step. Recompiling takes about ten minutes. When it finishes, click **Play**, or run `LaytonMiracleMask.exe` from the install folder.

| Setup field | What to select |
| --- | --- |
| **Game** | Your decrypted `.cci` / `.3ds` |
| **C compiler** | Leave it empty to use Zig, or pick `clang.exe`, `gcc.exe` or `zig.exe` |
| **Install folder** | A separate, writable folder for the finished game |

The setup checks the game and the compiler, copies the program and the game, recompiles the game, installs the recompiled code and the 60 FPS cheat, and cleans up.

**Keep build files (about 1 GB)** keeps `_build` after the install. Leave it off unless you are debugging the recompiler.

**Nothing is written outside the install folder.** The setup runs 3dsrecomp with AppData and Zig's cache pointed inside `_build`, and the game keeps its settings and caches in `data\`. Nothing goes to AppData or the registry.

### Updating and recompiling

Run the setup again over the same folder to update or recompile. Saves, settings, textures, cheats and save states stay. While you play, Zakuro writes hints about code the first build missed (`recompiled\*.hints`). The next build uses them, so it covers more of the game.

## Linux x86-64

Download `LaytonMiracleMask-vX.Y-linux-x64.AppImage` from the **Releases** page. Open a terminal in the download folder and replace `vX.Y` with the version in the file name:

```bash
chmod +x ./LaytonMiracleMask-vX.Y-linux-x64.AppImage
./LaytonMiracleMask-vX.Y-linux-x64.AppImage
```

The AppImage is the installer. It asks for your decrypted copy and the install folder (default `~/Games/LaytonMiracleMask`), recompiles the game with your system's C compiler and installs the same folder as on Windows, with `LaytonMiracleMask` instead of the `.exe` and `recompiled/00040000000A8600.so` instead of the `.dll`. It also writes `LaytonMiracleMask.desktop`; copy it to `~/.local/share/applications` to list the game in your menus. If FUSE is unavailable, add `--appimage-extract-and-run` after the file name. The `.tar.gz` package holds the same files: extract it and run `bash install.sh`.

| Option | Does |
| --- | --- |
| `--rom FILE` | Your decrypted copy (`.cci`, `.3ds` or `.cxi`) |
| `--dest DIR` | The install folder |
| `--cc COMPILER` | The C compiler (default: `$CC`, then `cc`, `gcc`, `clang`, `zig` on PATH) |
| `--keep` | Keep the build files (`_build`) |
| `--check` | Only check the copy, the compiler and the tools |
| `--yes` | Ask nothing (with `--rom`) |

Linux needs a C compiler (Debian / Ubuntu: `sudo apt install gcc`; Fedora: `sudo dnf install gcc`; Arch: `sudo pacman -S gcc`), the ALSA library for sound (`libasound2` / `alsa-lib`) and a Vulkan driver. The installer's log goes to `${XDG_STATE_HOME:-~/.local/state}/layton-miracle-mask-recomp/logs/`. The Linux build still needs testing on real systems: reports are welcome.

## The install folder

```text
LaytonMiracleMask\
├─ LaytonMiracleMask.exe   opens the game directly (no library window)
├─ SDL3.dll                Switch Pro input on Windows (keep SDL3-LICENSE.txt beside it)
├─ game\                   your copy of the game
├─ recompiled\             00040000000A8600.dll (the recompiled code) and the hints Zakuro adds while you play
├─ saves\                  save data
├─ states\                 save states (slots 1 to 9)
├─ cheats\                 00040000000A8600.txt: the 60 FPS cheat, on
├─ textures\               custom texture packs (Citra / Azahar format)
├─ texture-dump\           textures dumped while you play
├─ logs\                   zakuro.log and zakuro.previous.log
└─ data\                   settings and shader caches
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

**Switch Pro controllers** (057e:2009) are read through SDL3, both in the game and in the menu. Plus is Start and minus is Select. L/R and ZL/ZR map to the matching 3DS buttons. The left stick moves the Circle Pad and the right stick moves the C Stick. L3/R3 can be assigned to any action. Other controllers use Windows.Gaming.Input through gilrs. The log shows `SDL3 Switch Pro connected` when the dedicated reader opens the controller.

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

Cheats use the **Citra format** and live in `cheats\00040000000A8600.txt`. The setup writes the 60 FPS cheat there, turned on, if the file doesn't exist yet:

```text
[60 FPS]
*citra_enabled
004258A0 00000101
```

Open **Esc → Cheats** to turn entries on or off. Add your own entries to the same file: a `[Name]` line, an optional `*citra_enabled` line to start it on, then the code lines.

## Saves and save states

- **Saves** are in `saves\`. Back up the whole folder before reinstalling or trying a new build.
- **Save states** are in `states\00040000000A8600\1.state` to `9.state`. **F2** saves, **F4** loads and **F3** picks the slot; the menu's save-state card does the same. A save state holds the running code, so after a recompile prefer the game's own saves.
- **Logs** are in `logs\zakuro.log`, with the previous session in `logs\zakuro.previous.log`. Remove personal paths before posting excerpts.
- **Setup errors** appear in the build log. Click **Copy** before closing the setup window.

## Command line

Arguments given to `LaytonMiracleMask.exe` go on to Zakuro:

| Argument | Does |
| --- | --- |
| `--fullscreen` | Starts in fullscreen |
| `--interpreter` | Runs the game's code in Zakuro's interpreter instead of the recompiled DLL (slow; for debugging) |
| `--fast-forward N` | Fast forward at N times the normal speed for this session, over the setting |

Environment variables for troubleshooting:

| Variable | Does |
| --- | --- |
| `ZAKURO_TRACE_FRAMES=1` | Every 5 seconds, logs the pictures a second and the game's waits by caller |
| `ZAKURO_TRACE_WATCH=<hex>,<hex>` | With the above, also logs every new value of those memory words |
| `RUST_LOG=info` | The log's level of detail |

## Building from source

The release ships the setup ready to run. Building it yourself has three parts: Zakuro with this kit's patch, the game program and the setup.

```text
kit\zakuro-local.patch   every change to Zakuro 0.2.33
kit\setup\               the setup's source: setup.c, design.h, languages.h, setup.rc, setup.manifest, build_setup.sh
files\3dsrecomp.exe      the recompiler, at the commit Zakuro pins (730fbac3)
files\SDL3.dll           SDL 3.4.16 for Windows x64 (with SDL3-LICENSE.txt)
```

**1. Zakuro with the patch**

```bash
git clone https://github.com/fearkov/zakuro.git
cd zakuro
git checkout 0.2.33
git apply --whitespace=nowarn ../kit/zakuro-local.patch
```

**2. The game program.** On Windows, with the Rust x86_64-pc-windows-gnu or MSVC toolchain:

```bash
cargo build --release -p zakuro-game
```

On Linux the same command builds the Linux program (it needs `libasound2-dev`, `libudev-dev` and `pkg-config`), and `cargo build --release --bin 3dsrecomp` in a 3dsrecomp checkout at `730fbac3` builds the recompiler.

From Linux, cross-compile with `mingw-w64`, building Rust's standard library from source:

```bash
RUSTC_BOOTSTRAP=1 RUSTFLAGS="-C link-self-contained=no" \
cargo build --release -Zbuild-std=std,panic_unwind --target x86_64-pc-windows-gnu -p zakuro-game
```

The result is `target/x86_64-pc-windows-gnu/release/LaytonMiracleMask.exe`. Without `ZAKURO_GAME_TITLE` and `ZAKURO_GAME_NAME` it is built for the Miracle Mask; other games set both (for example `ZAKURO_GAME_TITLE=00040000000F3000`).

**3. The setup.** It needs mingw-w64 (`x86_64-w64-mingw32-gcc` and `windres`) or LLVM-MinGW, and carries the game program inside it:

```bash
GAME_EXE=<path to LaytonMiracleMask.exe> sh kit/setup/build_setup.sh
LLVM_MINGW=<llvm-mingw folder> GAME_EXE=... sh kit/setup/build_setup.sh
```

This writes `LaytonMiracleMask-Setup.exe` to the kit's root; keep the `files` folder beside it. The game program is never kept in the kit folder: it travels inside the setup and is written only into the install folder.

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

Set the version in `kit/setup/setup.c` (`KIT_VERSION`, shown in the setup's header) and `kit/setup/setup.rc` (Windows executable metadata). The **PC kits** [GitHub Actions workflow](.github/workflows/linux-appimage.yml) builds and checks a Linux preview when a push changes `kit/`. A version tag such as `v1.0` builds the Windows ZIP, Linux AppImage and Linux tarball from the same tagged commit, then attaches all three to a release draft for review. The Windows ZIP contains `LaytonMiracleMask-Setup.exe`, the `files` folder, `README.md` and `LICENSE`. To package locally on Linux, build the game program and 3dsrecomp, then run `sh kit/linux/package.sh <LaytonMiracleMask> <3dsrecomp> vX.Y dist`.

## Credits

| Project | Contribution |
| --- | --- |
| [Reshiban · 60FPS-AR-CHEATS-3DS](https://github.com/Reshiban/60FPS-AR-CHEATS-3DS) | The 60 FPS cheat (from its database, based on the [GBAtemp 60 FPS thread](https://gbatemp.net/threads/60-fps-patches-cheat-codes-releases-and-discussion.550527/) by Hazerou) |
| [fearkov · Zakuro](https://github.com/fearkov/zakuro) | 3DS runtime: kernel and services (HLE), Vulkan GPU renderer, sound, cheats, texture packs, save states |
| [fearkov · 3dsrecomp](https://github.com/fearkov/3dsrecomp) | 3DS static recompiler (ARM to C) |
| [SDL](https://libsdl.org/) | Switch Pro controller input on Windows |
| [Zig](https://ziglang.org/) | The C compiler the setup can download |
| [AppImage](https://appimage.org/) | The Linux installer's format (appimagetool and its runtime) |
| Citra / [Azahar](https://github.com/azahar-emu/azahar) | The texture pack and cheat formats |

## License

The kit's code (the setup, the Linux installer and the workflows) and the changes to Zakuro in `kit/zakuro-local.patch` are licensed under the [GNU General Public License v3.0 or later](LICENSE). Zakuro and 3dsrecomp are MIT-licensed; their notices stay with their code. See `files\SDL3-LICENSE.txt` for SDL's license (zlib). The 60 FPS cheat keeps its original authorship.

*Professor Layton and the Miracle Mask* belongs to Level-5 and Nintendo. Use your own legally obtained copy of the game. Keep the game files, saves and the generated install folder private.
