"""Exercise the portable setup without starting the game or using any game data."""

import json
import os
from pathlib import Path
import struct
import subprocess
import sys
import tempfile


def fixture(path, title, decrypted):
    # NCCH, exheader, and one ExeFS file. The sole instruction is an ARM return.
    rom = bytearray(0x804)
    rom[0x100:0x104] = b"NCCH"
    struct.pack_into("<Q", rom, 0x118, title)
    rom[0x18B] = 1
    rom[0x18F] = 4 if decrypted else 0
    struct.pack_into("<I", rom, 0x1A0, 3)
    struct.pack_into("<III", rom, 0x210, 0x100000, 1, 4)
    rom[0x600:0x608] = b".code\0\0\0"
    struct.pack_into("<I", rom, 0x60C, 4)
    struct.pack_into("<I", rom, 0x800, 0xE12FFF1E)
    path.write_bytes(rom)


program = Path(sys.argv[1]).resolve()
manifest = Path(__file__).resolve().parents[1] / "recomplauncher.json"
assert json.loads((program.parent / manifest.name).read_bytes()) == json.loads(manifest.read_bytes())
with tempfile.TemporaryDirectory(prefix="miracle mask ") as temporary:
    root = Path(temporary)
    data = root / "launcher data"
    env = {**os.environ, "RECOMPLAUNCHER": "1", "RECOMPLAUNCHER_DATA": str(data)}
    env.pop("APPIMAGE", None)
    env["APPDIR"] = str(program.parent)

    # Check the usual entry point with no ROM. It must return to the launcher without a GUI.
    missing = subprocess.run([program], cwd=root, env=env, capture_output=True, text=True)
    assert missing.returncode == 2 and "No game in" in missing.stderr

    def prepare(*args):
        result = subprocess.run([program, "--prepare", *args], cwd=root, env=env, capture_output=True, text=True)
        print(result.stdout, end="")
        print(result.stderr, end="")
        return result

    wrong = root / "wrong title.cxi"
    encrypted = root / "encrypted.cxi"
    valid = root / "European copy.cxi"
    fixture(wrong, 0x00040000000A8500, True)
    fixture(encrypted, 0x00040000000A8600, False)
    fixture(valid, 0x00040000000A8600, True)
    for path in (wrong, encrypted):
        result = prepare(f"--game={path}")
        assert result.returncode and "wrong-input game" in result.stderr
        assert not (data / "prepared-version").exists()

    stale = data / "cache/prepare/interrupted"
    stale.parent.mkdir(parents=True)
    stale.write_text("left by a cancelled run")
    assert prepare(f"--game={valid}").returncode == 0
    library = data / ("recompiled/00040000000A8600.dll" if os.name == "nt" else "recompiled/00040000000A8600.so")
    assert library.is_file()
    assert not stale.exists()
    assert (data / "game/game.3ds").read_bytes() == valid.read_bytes()
    cheat = data / "cheats/00040000000A8600.txt"
    assert "004258A0 00000101" in cheat.read_text()
    cheat.write_text("user change")
    valid.unlink()
    result = prepare()
    assert result.returncode == 0 and "progress 1 Already built" in result.stdout
    (data / "prepared-version").write_text("obsolete")
    result = prepare()
    assert result.returncode == 0 and "progress 1 Ready to play" in result.stdout
    assert library.is_file() and cheat.read_text() == "user change"
