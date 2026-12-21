#!/usr/bin/env python3
"""Compare gp4-decomp's GP4_Car with the adopted CarDynamicData and write the laptop proposal.

Inputs are read-only: the adopted header in the repo and a local gp4-decomp clone outside it
(default ~/gp4-decomp-ext). The proposal is a copy of the adopted header with field renames only:
no widening, retyping, regrouping or layout change. Width and meaning disagreements are reported
in docs/types/gp4decomp-cardata-conflicts.md for the lead.
"""
from __future__ import annotations

import argparse
import csv
import pathlib
import re
import subprocess

ROOT = pathlib.Path(__file__).resolve().parents[1]
ADOPTED = ROOT / "include/gp4/types/CarDynamicData.h"
PROPOSED = ROOT / "include/gp4/types/proposed/CarDynamicData.h"
TSV_OUT = ROOT / "docs/types/gp4decomp-cardata.tsv"
CONFLICTS_OUT = ROOT / "docs/types/gp4decomp-cardata-conflicts.md"

# Renames proposed by the laptop. Names are project-style versions of gp4-decomp's names; the
# original spelling is retained in the evidence table and in each GP4D marker. Two entries are
# note-derived rather than header-name-derived: 0x1a4 (the notes call it the lane the car wants)
# and 0x29c (the notes call it the lane-hold timer; gp4-decomp's own field name is still offset-based).
RENAMES = {
    0x00E: ("unk_00e", "yawAngle", "wYawAngle"),
    0x07E: ("unk_07e", "pitBoxApproachMode", "bPitBoxApproachMode"),
    0x094: ("unk_094", "racingLineLateralOffset", "nRacingLineLatOffset"),
    0x09A: ("unk_09a", "speed16", "nSpeed"),
    0x0A0: ("unk_0a0", "shiftDriveScale", "nShiftDriveScale"),
    0x0A2: ("unk_0a2", "averageTyreGrip", "wAvgTyreGrip"),
    0x0B0: ("unk_0b0", "edgeLimitThisSide", "wEdgeLimitThisSide"),
    0x0B6: ("unk_0b6", "aiMistakePressure", "nAiMistakePressure"),
    0x0BA: ("unk_0ba", "averageWheelWetness", "wAvgWheelWetness"),
    0x0BC: ("unk_0bc", "cornerSpeedSqDiff", "dwCornerSpeedSqDiff_BC"),
    0x0C0: ("timeAbsLast", "lapStartTime", "dwLapStartTime"),
    0x0D0: ("unk_0d0", "speedSquaredHigh", "dwSpeedSqHi"),
    0x0DA: ("unk_0da", "accelerationPerTick", "nAccelPerTick"),
    0x0DE: ("unk_0de", "distancePerTick", "nDistPerTick"),
    0x100: ("unk_100", "cornerMaxSpeed", "nCornerMaxSpeed"),
    0x11C: ("unk_11c", "usableWidthNegative", "nUsableWidthNeg"),
    0x11E: ("unk_11e", "usableWidthPositive", "nUsableWidthPos"),
    0x13C: ("unk_13c", "aiCornerSpeedVariance", "nAiCornerSpeedVariance_13C"),
    0x140: ("unk_140", "cornerBlendFactor", "wCornerBlendFactor_140"),
    0x144: ("unk_144", "cornerReferenceSpeed", "nCornerRefSpeed_144"),
    0x146: ("unk_146", "effectiveSegmentLength", "wSegEffLength"),
    0x168: ("unk_168", "baseMassOverride", "wBaseMassOverride"),
    0x176: ("unk_176", "extraDeceleration", "wExtraDecel"),
    0x188: ("wheelsD_0x188", "tyreWear", "aAdwTyreWear"),
    0x1A0: ("unk_1a0", "currentLateralRatioQ14", "nLatRatioRefToEdgeQ14"),
    0x1A4: ("unk_1a4", "targetLateralRatioQ14", "nLatRatioRefToEdge2Q14"),
    0x1AE: ("unk_1ae", "shiftTimeLeft", "wShiftTimeLeft"),
    0x1E4: ("timerFailure", "failureStageTime", "dwFailStageTime"),
    0x1F0: ("timer1F0", "returnLockUntil", "dwReturnLockUntil"),
    0x1F5: ("flags1F5", "aiMistakeRollSkipCount", "bAiMistakeRollSkipCount"),
    0x1F7: ("flags1F7", "wallContactTimer", "bWallContactTimer"),
    0x1FC: ("timer1FC", "pitTimeShowUntil", "dwPitTimeShowUntil"),
    0x20C: ("unk_20c", "networkOwnerPeer", "bNetOwnerPeer"),
    0x234: ("unk_234", "cornerIndex", "bCornerIdx"),
    0x238: ("unk_238", "launchDriveScale", "wThrottleScale_238"),
    0x24C: ("unk_24c", "maxDriveForce", "nMaxDriveForce"),
    0x24E: ("unk_24e", "maxBrakeForce", "nMaxBrakeForce"),
    0x25E: ("unk_25e", "physicsBodySlot", "bPhysBodySlot"),
    0x274: ("timer274", "pitStopStartOrDuration", "dwPitStopStartOrDuration"),
    0x28C: ("unk_28c", "yawRate", "nYawRate"),
    0x29C: ("unk_29c", "laneHoldTimer", "dwGateTime_29C"),
    0x2BB: ("unk_2bb", "wheelsOnPitSegmentMask", "bWheelsOnPitSegMask"),
    0x2CC: ("wddSprings", "springRate", "aAdwSpringRate"),
    0x2DC: ("wddRideHeight", "rideHeightSetup", "aAdwSetup_2DC"),
    0x31C: ("unk_31c", "tyreDeflection", "aAdwTyreDeflection"),
    0x33C: ("unk_33c", "suspensionStaticOffset", "aAdwSuspStaticOfs"),
    0x37C: ("unk_37c", "groundBumpPrevious", "aAdwGroundBumpPrev"),
    0x39C: ("wddWheelSpeed", "wheelSpeed", "aWheelSpeed"),
    0x3AC: ("wddSlowRebound", "slowRebound", "aAdwSetup_3AC"),
    0x3BC: ("wddFastRebound", "fastRebound", "aAdwSetup_3BC"),
    0x3CC: ("wddSlowBump", "slowBump", "aAdwSetup_3CC"),
    0x3DC: ("wddFastBump", "fastBump", "aAdwSetup_3DC"),
    0x41B: ("unk_41b", "aiMistakeTriggerSegments", "bAiMistakeTriggerSegs"),
}

SIZES = {
    "u8": 1, "s8": 1, "u16": 2, "s16": 2, "u32": 4, "s32": 4, "void*": 4,
    "struct GP4_Car*": 4, "uint8_t": 1, "int8_t": 1, "uint16_t": 2, "int16_t": 2,
    "uint32_t": 4, "int32_t": 4, "TrackSector*": 4,
}

# Width/meaning questions the laptop deliberately did not settle. `affected` is a compact offset
# list in the generated markdown; rows still name each start offset where a range is a per-wheel array.
WIDTH_ROWS = [
    ("0x010,0x014", "angle X/Y representation", "gp4-decomp splits each dword into two words (the high words are wAngle_12/wAngle_16); the adopted header keeps dword angleX/angleY. Unlike angleZ/speed, no high-word aliases exist yet."),
    ("0x00c,0x098", "fixed-point word pairs already unioned", "gp4-decomp splits angleZ and speed into fraction/high-word pairs. The adopted header already has high-word union aliases; 0x00e and 0x09a are renamed in this proposal, while the low fractions remain implementation detail."),
    ("0x09c", "pitLaneState uint16_t vs byte flags", "gp4-decomp keeps 0x09c and 0x09d as separate bytes; ours widened 0x09c under the straddle rule. The byte accesses dominate, but the lead owns whether a union view is wanted."),
    ("0x0ca..0x0cb", "byte pair vs word", "gp4-decomp has separate bytes bFlags_CA/bFlags_CB. The adopted union already represents the word and the high byte, so this is representation evidence rather than a new layout request."),
    ("0x148,0x14c", "dwords vs word pairs", "gp4-decomp splits each dword into two words (0x14a/0x14e are the high words); neither project has a proven meaning for them, so this is representation only."),
    ("0x199..0x19b", "three scalars vs u8[3]", "gp4-decomp groups the scheduled pit-stop laps as aPitStopLap[3]; ours names the three bytes individually. Same bytes, grouping only."),
    ("0x218..0x21b", "wheelsB dword vs four bytes", "gp4-decomp keeps four separate bytes; ours has a partial dword WheelsB field. Accepted evidence is byte access, but the lead owns the representation."),
    ("0x110,0x114,0x118,0x124,0x128,0x12c,0x130", "typed car pointers vs uint32_t", "gp4-decomp types these as GP4_Car*; ours keeps uint32_t placeholders. Widths agree, so this is a type-quality question rather than a layout conflict."),
    ("0x240", "u8 wheelWetness[4] vs uint32_t", "gp4-decomp types one wetness byte per wheel and its comments say so (car_sound_records.asm, car_effectbits_part_mass.asm); ours is a packed dword."),
    ("0x2bc..0x2cb", "u32 wheelLoadSmoothed[4] vs four int32 scalars", "gp4-decomp groups the smoothed wheel loads; ours has four separately widened scalars. Same byte span, grouping/sign question."),
    ("0x188,0x2cc,0x2dc,0x2ec,0x2fc,0x30c,0x31c,0x32c,0x33c,0x34c,0x35c,0x36c,0x37c,0x38c,0x39c,0x3ac,0x3bc,0x3cc,0x3dc,0x3ec,0x3fc", "per-wheel dword arrays", "gp4-decomp types these as u32/s32[4]. Most of ours are byte[16] compatibility arrays because GP4PP's WheelsD layout was not imported; 0x36c..0x378 are four scalars. Accepted-code dword accesses support the gp4-decomp element width, but the lead must choose the representation."),
]

MEANING_ROWS = [
    ("0x054", "timerBlackFlag vs warning end time", "gp4-decomp leaves the header field unnamed, but plank_jacks_wheel_state.asm says the warning ends when this time is reached and ties it to car+0x83 bit 4, not specifically to a black flag."),
    ("0x064", "carHeight vs pitSceneMask", "pitbox_profile_pitstop_service.asm calls this the random pit-scene mask (race only); GP4PP's carHeight looks wrong."),
    ("0x090", "segPosX vs lateralOffset", "gp4-decomp consistently treats this as lateral offset in the segment frame, not an X coordinate."),
    ("0x092", "segPosY vs posInSeg", "gp4-decomp consistently treats this as distance/position along the segment, not a Y coordinate."),
    ("0x096", "segDist vs posInSegOnLane", "the meaning is close, but gp4-decomp distinguishes position on the car's own lane from plain segment distance."),
    ("0x0fd", "teamIndex_0x0FD vs pitBoxIndex", "car_fuel_strategy_init.asm and pitbox_profile_pitstop_service.asm identify the pit-box number/index; team index is not the evidenced meaning."),
    ("0x202", "carID_0x202 vs slotIndex", "gp4-decomp calls it the car-array slot index (0..21). That may be what GP4PP meant by carID, but the precise name is slotIndex."),
    ("0x214", "wheelsB_0x214 vs unreferenced pad", "gp4-decomp has pad_214[4] and its notes call the per-wheel byte table unknown; this neither confirms GP4PP's WheelsB nor gives a better proven name."),
    ("0x32c", "susensionTravel vs springDeflection", "gp4-decomp's comments call x=car+0x32c the spring deflection; our field name is both misspelt and less precise."),
    ("0x3ec,0x3fc", "wddSlowRebound2/wddSlowBump2 vs damper knee force", "car_setup_wheels_gears.asm says the pair are damper force at the knee and are written, never read; that contradicts GP4PP's second slow rebound/bump interpretation."),
    ("0x415", "racePos vs race-order index x2", "the assembly notes show a live rank/order value stored as 2*r, not merely an initial value as gp4-decomp's header suffix Init suggests. Either way the x2 scale is missing from our name."),
    ("0x416", "segDist_0x416 vs racingLineHeading", "several geometry and racing-line modules call this the absolute racing-line heading at the car position, not a segment distance."),
]

ALREADY_AGREE = [
    "0x198/0x199 scheduled pit stops", "0x19c fuel amount", "0x1c6 gear ratios",
    "0x1e2 brake balance", "0x244 engine temperature", "0x24a brake command", "0x2ec wheel load",
    "0x2fc wheel ride height", "0x35c packers", "0x40c/0x410 anti-roll bars",
]


def parse_ext(path: pathlib.Path):
    out = {}
    for line in (path / "src/include/gp4_car.h").read_text().splitlines():
        m = re.match(r"\s*((?:struct\s+GP4_Car|void|u8|s8|u16|s16|u32|s32)\s*\*?)\s+(\w+)(?:\[(\d+)\])?\s*;\s*/\*\s*0x([0-9A-Fa-f]+)", line)
        if not m:
            continue
        typ, name, count, off = m.groups()
        typ = re.sub(r"\s+", " ", typ.strip())
        size = SIZES[typ] * int(count or 1)
        out[int(off, 16)] = {"name": name, "type": typ, "size": size, "count": int(count or 1)}
    return out


def parse_ours(path: pathlib.Path):
    out = {}
    for line in path.read_text().splitlines():
        m = re.match(r"\s*((?:TrackSector|uint8_t|int8_t|uint16_t|int16_t|uint32_t|int32_t)\s*\*?)\s+(\w+)(?:\[(0x[0-9a-f]+|\d+)\])?\s*;\s*//\s*0x([0-9a-f]+)\s+(\w+)", line)
        if m:
            typ, name, count, off, status = m.groups()
            typ = re.sub(r"\s+", " ", typ.strip())
            n = int(count or "1", 0)
            out[int(off, 16)] = {"name": name, "type": typ, "size": SIZES[typ] * n, "count": n, "status": status, "line": line}
            continue
        m = re.match(r"\s*uint8_t\s+pad_([0-9a-f]+)\[(0x[0-9a-f]+)\];", line)
        if m:
            off, count = int(m.group(1), 16), int(m.group(2), 16)
            out[off] = {"name": f"pad_{off:x}", "type": "uint8_t", "size": count, "count": count, "status": "pad", "line": line}
    # Union compatibility views do not carry offset comments in the header. They matter for step 5
    # because gp4-decomp names two of them (0x00e and 0x09a).
    for line in path.read_text().splitlines():
        m = re.match(r"\s*int16_t\s+(unk_00e|unk_09a);", line)
        if m:
            off = 0x00E if m.group(1) == "unk_00e" else 0x09A
            out[off] = {"name": m.group(1), "type": "int16_t", "size": 2, "count": 1, "status": "alias", "line": line}
    return out


def meaningful_gp4d(name: str) -> bool:
    return not (name.startswith("pad_") or re.search(r"(?:Unk|Flags|Class)(?:_|$)", name))


def collect_notes(src: pathlib.Path):
    pat = re.compile(r"car\s*\+\s*([0-9a-f]+)h\b", re.I)
    notes = {}
    for fn in sorted((src / "src/asm").glob("*.asm")):
        for lineno, line in enumerate(fn.read_text(errors="ignore").splitlines(), 1):
            stripped = line.strip()
            if not stripped.startswith(";"):
                continue
            offs = {int(x, 16) for x in pat.findall(stripped)}
            for off in offs:
                text = re.sub(r"\s+", " ", stripped.lstrip("; "))
                notes.setdefault(off, []).append((fn.name, lineno, text))
    return notes


def note_summary(notes, off, maximum=2):
    rows = notes.get(off, [])
    if not rows:
        return "", ""
    chosen = []
    seen = set()
    for fn, lineno, text in rows:
        key = (fn, text)
        if key in seen:
            continue
        seen.add(key)
        chosen.append((fn, lineno, text))
        if len(chosen) >= maximum:
            break
    files = ",".join(sorted({x[0] for x in rows}))
    text = " / ".join(f"{fn}:{lineno}: {text[:180]}" for fn, lineno, text in chosen)
    return files, text


def copy_and_rename():
    text = ADOPTED.read_text()
    lines = text.splitlines()
    # Replace the adopted-file provenance with proposal provenance, preserving the evidence comments.
    prefix = [
        "// CarDynamicData: proposed shared type update (laptop draft, not yet adopted; see docs/types/README.md).",
        "// Base: include/gp4/types/CarDynamicData.h as adopted 2026-12-20; the base was MSVC-checked, and this",
        "// proposal makes field renames only, no layout, width, grouping or type change.",
    ]
    text = "\n".join(prefix + lines[3:]) + "\n"
    text = text.replace(
        "// modifications by Diego 'Öggo' Noriega. Field names marked GP4PP are theirs.",
        "// modifications by Diego 'Öggo' Noriega. Field names marked GP4PP are theirs.\n"
        "// Field names marked GP4D are from gp4-decomp's src/include/gp4_car.h by deoka31 (MIT).",
        1,
    )
    text = text.replace(
        "// Generated by tools/laptop_gen_gp4pp_type.py; checked by tools/laptop_check_layout.py.",
        "// Base generated by tools/laptop_gen_gp4pp_type.py; GP4D comparison applied by tools/laptop_gp4decomp_car.py.",
        1,
    )
    text = text.replace("GP4_TYPES_CARDYNAMICDATA_H", "GP4_TYPES_PROPOSED_CARDYNAMICDATA_H")
    missing = []
    for off, (old, new, gp4d) in sorted(RENAMES.items()):
        decl = re.compile(rf"^(\s*(?:uint8_t|int8_t|uint16_t|int16_t|uint32_t|int32_t)\s+){re.escape(old)}((?:\[[^\]]+\])?\s*;.*)$", re.M)
        text, n = decl.subn(rf"\g<1>{new}\g<2>", text, count=1)
        if not n:
            missing.append((off, old))
            continue
        # Add the provenance marker to the declaration comment only.
        line_re = re.compile(rf"^([^\n]*\b{re.escape(new)}\b[^\n;]*;[^\n]*)$", re.M)
        def mark(m):
            line = m.group(1)
            return line + f" | GP4D {gp4d}"
        text = line_re.sub(mark, text, count=1)
        text = re.sub(rf"offsetof\(CarDynamicData, {re.escape(old)}\)", f"offsetof(CarDynamicData, {new})", text)
        text = re.sub(rf"CarDynamicData::{re.escape(old)}", f"CarDynamicData::{new}", text)
    if missing:
        raise SystemExit("missing declarations: " + ", ".join(f"0x{off:x}:{old}" for off, old in missing))
    PROPOSED.write_text(text)


def compact_files(files: str) -> str:
    if not files:
        return "gp4_car.h only"
    parts = files.split(",")
    if len(parts) <= 3:
        return files
    return ",".join(parts[:3]) + f" (+{len(parts) - 3} more)"

def gp4decomp_revision(root: pathlib.Path) -> str:
    try:
        return subprocess.run(["git", "-C", str(root), "rev-parse", "--short=12", "HEAD"],
                              capture_output=True, text=True, check=True).stdout.strip()
    except Exception:
        return "unknown revision"


def write_outputs(ext, ours, notes, ext_root):
    rows = []
    for off in sorted(ext):
        e = ext[off]
        o = ours.get(off)
        files, note = note_summary(notes, off)
        relation = "no-ours-start"
        our_name = our_type = ""
        decision = "no-import"
        proposed = ""
        if o:
            our_name, our_type = o["name"], f'{o["type"]}[{o["count"]}]' if o["count"] != 1 else o["type"]
            relation = "exact-start same-span" if o["size"] == e["size"] else f'exact-start span ours {o["size"]}/theirs {e["size"]}'
            if off in RENAMES:
                decision = "proposed"
                proposed = RENAMES[off][1]
            elif not meaningful_gp4d(e["name"]):
                decision = "gp4decomp-unproven"
            elif re.match(r"unk_|pad_", o["name"]):
                decision = "candidate-not-proposed"
            else:
                decision = "kept-ours"
        else:
            containing = None
            for start, cand in ours.items():
                if start < off < start + cand["size"]:
                    containing = cand
                    break
            if containing:
                relation = f'inside ours {containing["name"]}'
                if off in RENAMES:
                    decision = "proposed"
                    proposed = RENAMES[off][1]
                elif meaningful_gp4d(e["name"]):
                    decision = "representation-conflict"
        rows.append({
            "offset": f"0x{off:03x}", "gp4decomp_name": e["name"],
            "gp4decomp_type": f'{e["type"]}[{e["count"]}]' if e["count"] != 1 else e["type"],
            "our_name": our_name, "our_type": our_type, "relation": relation,
            "decision": decision, "proposed_name": proposed,
            "asm_files": files, "asm_note": note,
        })
    for row in rows:  # explicit empty cells: no trailing tabs, so `git diff --check` stays clean
        for key, value in row.items():
            if value == "":
                row[key] = "-"
    with TSV_OUT.open("w", newline="") as fh:
        writer = csv.DictWriter(fh, delimiter="\t", fieldnames=list(rows[0]), lineterminator="\n")
        writer.writeheader()
        writer.writerows(rows)

    proposed_rows = [r for r in rows if r["decision"] == "proposed"]
    md = [
        "# gp4-decomp CarDynamicData conflicts",
        "",
        "Step 5 of `docs/tasks/GP4DECOMP-IMPORT.md`. The comparison input was deoka31/gp4-decomp",
        f"`src/include/gp4_car.h` (MIT; compared revision {gp4decomp_revision(ext_root)}) plus the annotated assembly modules; our input was the adopted",
        "`include/gp4/types/CarDynamicData.h`. The proposal copies the adopted header and renames fields",
        "only; none of the width, grouping or meaning questions below is settled by the laptop.",
        "",
        f"Proposed renames: {len(proposed_rows)}. Full offset-by-offset table: `docs/types/gp4decomp-cardata.tsv`.",
        "",
        "## Width, grouping and representation questions for the lead",
        "",
        "| offset(s) | issue | evidence and call needed |",
        "|---|---|---|",
    ]
    md += [f"| {a} | {b} | {c} |" for a, b, c in WIDTH_ROWS]
    md += [
        "",
        "## Signedness questions",
        "",
        "gp4-decomp types these renamed scalar fields as signed while ours is unsigned: 0x094, 0x0a0,",
        "0x0b6, 0x0da, 0x0de, 0x100, 0x11c, 0x11e, 0x13c, 0x144, 0x1a0, 0x1a4, 0x24c, 0x24e and 0x28c",
        "(and signed dword wheel speeds at 0x39c). It also types already-named 0x090, 0x0d8, 0x0f6 and the",
        "gear bytes as signed. No signedness is changed in the proposal.",
        "",
        "## gp4-decomp names not proposed",
        "",
        "- 0x0ea `wState_EA` and 0x1f6 `bCount_1F6` are still offset-keyed rather than explanatory.",
        "- 0x240 `aWheelWetness` and 0x2bc `aAdwWheelLoadSmoothed` are semantically strong but are left",
        "  unnamed until the lead chooses the representation (see the width/grouping table).",
        "- 0x012 `wAngle_12` and 0x016 `wAngle_16` are names only in a formal sense; they have no proven",
        "  meaning beyond being angle high words.",
        "",
        "## Meaning disagreements for the lead",
        "",
        "| offset(s) | ours vs gp4-decomp | evidence |",
        "|---|---|---|",
    ]
    md += [f"| {a} | {b} | {c} |" for a, b, c in MEANING_ROWS]
    md += [
        "",
        "## Useful agreements that needed no rename",
        "",
        "- " + "\n- ".join(ALREADY_AGREE),
        "",
        "## Existing non-placeholder names replaced",
        "",
        "Most renames are of `unk_` placeholders. The exceptions are GP4PP placeholder-style or vague",
        "timer/flag names whose gp4-decomp evidence is more precise: 0x0c0 timeAbsLast -> lapStartTime,",
        "0x1e4 timerFailure -> failureStageTime, 0x1f0 timer1F0 -> returnLockUntil, 0x1f5 flags1F5 ->",
        "aiMistakeRollSkipCount, 0x1f7 flags1F7 -> wallContactTimer, 0x1fc timer1FC -> pitTimeShowUntil",
        "and 0x274 timer274 -> pitStopStartOrDuration. The `wheelsD`/`wdd` array names are GP4PP",
        "compatibility names; the table below keeps the original gp4-decomp spelling beside each rename.",
        "",
        "## Proposed renames",
        "",
        "| offset | adopted name | proposed name | gp4-decomp name | evidence files |",
        "|---|---|---|---|---|",
    ]
    for r in proposed_rows:
        md.append(f"| {r['offset']} | {r['our_name']} | {r['proposed_name']} | {r['gp4decomp_name']} | {compact_files(r['asm_files'])} |")
    CONFLICTS_OUT.write_text("\n".join(md) + "\n")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--src", type=pathlib.Path, default=pathlib.Path.home() / "gp4-decomp-ext")
    args = ap.parse_args()
    ext = parse_ext(args.src)
    ours = parse_ours(ADOPTED)
    notes = collect_notes(args.src)
    copy_and_rename()
    write_outputs(ext, ours, notes, args.src)
    print(f"ext fields={len(ext)} ours starts={len(ours)} renames={len(RENAMES)} wrote {PROPOSED}, {TSV_OUT}, {CONFLICTS_OUT}")


if __name__ == "__main__":
    main()
