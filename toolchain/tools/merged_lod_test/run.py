"""Test the x64 cell loader with generated plugins. Requires a linked Release build.

python -I toolchain/tools/merged_lod_test/run.py --game <Oblivion install> --work <new directory>
"""
import argparse
import json
import math
import os
from pathlib import Path
import shutil
import struct
import subprocess
import sys

HERE = Path(__file__).resolve().parent
REPO = HERE.parents[2]
BUILD = REPO / "build/x64"
sys.path.insert(0, str(REPO / "toolchain"))
import build_x64

TOWER = (63488.5, 145408.5, 39025.96875, 0, 0, 0, 100.97)
NEGATIVE = (-2047.5, -14335.5, -219.03125, 0, 0, 0, 100.97)
LOCAL = 0xFCF
BAKED = 0x02000000 | LOCAL


def build_probe(work):
    # Replace one object in the normal game's link command with an observation
    # immediately after the plugin load. The reader itself is the production object.
    unit, = build_x64.collect({"Oblivion"}, "TESDataHandler.cpp")
    original = Path(unit.src).read_text(encoding="utf-8-sig")
    anchor = "    SortAllList();\n    pLastLoadedCell = 0;"
    objects = (BUILD / "link.rsp").read_text().splitlines()
    if original.count(anchor) != 1 or objects.count(f'"{unit.obj}"') != 1:
        raise RuntimeError("The plugin-load observation point or Release link inputs changed")
    objects[objects.index(f'"{unit.obj}"')] = f'"{work / "probe.obj"}"'
    unit.includes += [str(Path(unit.src).parent), str(HERE)]
    unit.src, unit.obj, unit.dep = map(str, [work / "probe.cpp", work / "probe.obj", work / "deps.json"])
    Path(unit.src).write_text('#include "TESShared/DistantLODLoader.h"\n' +
                              original.replace(anchor, anchor + '\n#include "check_cells.inl"'), encoding="utf8")
    env = json.loads((BUILD / "env.json").read_text())
    env.update({key: os.environ[key] for key in ("TMP", "TEMP")})
    compiler = Path(env["VCToolsInstallDir"]) / "bin/Hostx64/x64"
    subprocess.run(unit.args(str(compiler / "cl.exe")), cwd=work, env=env, check=True)
    (work / "probe.rsp").write_text("\n".join(objects))
    delays = ["SDL2.dll", "OpenAL32.dll", "winmm.dll", "version.dll", "wsock32.dll"]
    delays += [dll.name for dll in (REPO / "toolchain/ffmpeg/bin").glob("*.dll")]
    subprocess.run([str(compiler / "link.exe"), "/nologo", "/machine:x64", "/subsystem:windows", "/opt:ref",
                    "/opt:icf", "/out:Probe.exe", "@probe.rsp", *["/delayload:" + name for name in delays]],
                   cwd=work, env=env, check=True)


def field(tag, value):
    return struct.pack("<4sH", tag, len(value)) + value


def record(tag, local, flags, body):
    return struct.pack("<4sIIII", tag, len(body), flags, local, 0) + body


def master(slot=b"02", models=True):
    names = [b"Tamriel_15_35", b"Tamriel_-1_-4", b"AnotherWorld_15_35"] if models else []
    header = field(b"HEDR", struct.pack("<fII", 1, len(names), LOCAL + 3))
    header += field(b"SNAM", b"Generated LODGen resource file.\nMust be put at load order position " +
                    slot + b" (Mod Index column in MO2)\0")
    plugin = record(b"TES4", 0, 1, header)
    if names:
        stats = b"".join(record(b"STAT", LOCAL + i, 0, field(b"MODL", b"MergedLOD\\" + name + b".nif\0"))
                         for i, name in enumerate(names))
        plugin += struct.pack("<4sI4sII", b"GRUP", 20 + len(stats), b"STAT", 0, 0) + stats
    return plugin


def row(form=BAKED, instance=TOWER, count=1):
    # The file stores all positions, then all rotations, then all scale/colors.
    return (struct.pack("<II", form, count) + struct.pack("<3f", *instance[:3]) * count +
            struct.pack("<3f", *instance[3:6]) * count + struct.pack("<f", instance[6]) * count)


def write_cells(folder):
    cases = {"tower": [row()], "tower-child": [row()], "trees-only": [row()],
             "negative": [row(BAKED + 1, NEGATIVE)], "duplicate": [row(), row()],
             "multiple": [row(count=2)], "wrong-slot": [row(0x01000000 | LOCAL)],
             "wrong-model": [row(BAKED + 2)], "off-center": [row(instance=(TOWER[0] + 128, *TOWER[1:]))],
             "rotated": [row(instance=(*TOWER[:3], 0, 0, 1, TOWER[6]))],
             "scaled": [row(instance=(*TOWER[:6], 120.97))], "truncated": [row(), row()[:-1]]}
    for name, rows in cases.items():
        (folder / (name + ".lod")).write_bytes(struct.pack("<I", len(rows)) + b"".join(rows))
    return cases.keys()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--game", required=True, type=Path)
    parser.add_argument("--work", required=True, type=Path)
    args = parser.parse_args()
    work, game = args.work.resolve(), args.game.resolve()
    if work.is_relative_to(game) or work.is_relative_to(BUILD):
        parser.error("Choose a new work directory outside the game and Release output")
    work.mkdir(parents=True, exist_ok=False)
    build_probe(work)
    data = work / "Data"
    cells = data / "DistantLOD"
    cells.mkdir(parents=True)
    cases = write_cells(cells)
    archives = ["Oblivion - " + name + ".bsa" for name in
                ("Meshes", "Textures - Compressed", "Misc", "Sounds", "Voices1", "Voices2")]
    for name in ["Oblivion.esm", *archives]:
        shutil.copyfile(game / "Data" / name, data / name)
    shutil.copytree(game / "Data/Shaders", data / "Shaders")
    shutil.copytree(BUILD / "VkShaders", work / "VkShaders")
    shutil.copytree(BUILD / "viblivion", work / "viblivion")
    shutil.copyfile(game / "Oblivion_default.ini", work / "Oblivion_default.ini")
    ini = ("[General]\nbUseMyGamesDirectory=0\nSIntroSequence=\nSMainMenuMovieIntro=\nSMainMenuMovie=\n"
           "[Display]\nbFull Screen=0\niSize W=800\niSize H=600\n[Archive]\nsArchiveList=" + ", ".join(archives))
    # A different master has an identically numbered STAT with the exact same model.
    foreign, owner = "Collision.esm", "MergedLOD.esm"
    (data / foreign).write_bytes(master())
    # Read these pairs with a separate cursor, without loading dummy cells into the world.
    header = (field(b"HEDR", struct.pack("<fII", 1, 6, 0x801)) +
              field(b"MAST", b"Oblivion.esm\0") + field(b"DATA", bytes(8)))
    pairs = bytearray(record(b"TES4", 0, 0, header))
    for local in (0x150, 0x7ff, 0x800):
        raw = 0x01000000 | local
        pairs += record(b"CELL", raw, 0, field(b"DATA", bytes(1)))
        pairs += struct.pack("<4sIIII", b"GRUP", 20, raw, 6, 0)
    (data / "HeaderPairs.bin").write_bytes(pairs)
    faces = data / "Textures" / "Faces" / owner
    faces.mkdir(parents=True)
    for name in ("05000FCF_0.dds", "06000FCF_1.dds", "07000FCF_1.dds", "05000FD0_2.dds"):
        (faces / name).touch()
    fillers = [f"Filler{i:03}.esm" for i in range(254)]
    for name in fillers:
        (data / name).write_bytes(master(models=False))
    modes = [("original", [foreign, owner], 2, b"02"),
             ("extended", [fillers[0], foreign, *fillers[1:], owner], 0x101, b"02"),
             ("malformed-index", [foreign, owner], None, b"02F"),
             ("owner-absent", [fillers[0], foreign], None, None)]
    startup = subprocess.STARTUPINFO()
    startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow = subprocess.SW_HIDE
    for label, plugins, slot, header_slot in modes:
        if header_slot is None:
            (data / owner).unlink()
        else:
            (data / owner).write_bytes(master(header_slot))
        for idx, name in enumerate(["Oblivion.esm", *plugins]):
            stamp = 1600000000 + 60 * idx
            os.utime(data / name, (stamp, stamp))
        (work / "Plugins.txt").write_text("\n".join(["Oblivion.esm", *plugins]) + "\n")
        (work / "Oblivion.ini").write_text(ini)
        with (work / (label + ".log")).open("wb") as log:
            subprocess.run([str(work / "Probe.exe")], cwd=work, env=dict(os.environ, VIBLIVION_ALLOW_MULTI="1"),
                           startupinfo=startup, stdout=log, stderr=subprocess.STDOUT, timeout=120, check=True)
        output = work / (label + ".txt")
        (work / "cells.txt").rename(output)
        results = dict(line.split(" ", 1) for line in output.read_text().splitlines())
        if results.keys() != cases:
            raise AssertionError(f"{label} did not report the expected set of cells: {results.keys()}")
        for name, line in results.items():
            expected = [0]
            if slot is not None and name in ("tower", "duplicate", "tower-child", "negative"):
                negative = name == "negative"
                expected = [1, slot, LOCAL + int(negative), 1, *(NEGATIVE if negative else TOWER)]
            actual = list(map(float, line.split()))
            if len(actual) != len(expected) or any(not math.isclose(a, b, rel_tol=0, abs_tol=0.0001)
                                                   for a, b in zip(actual, expected)):
                raise AssertionError(f"{label}/{name}: expected {expected}, got {actual}")
        print(f"{label}: {len(results)} cell checks passed" +
              (", header and face checks passed" if header_slot else ""), flush=True)


if __name__ == "__main__":
    main()
