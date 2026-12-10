# Laptop closing note (session 23, 2026-12-10)

The laptop's task list (`docs/LAPTOP-TASKS.md`, L0-L5) is complete. Its role since the 2026-12-08 split was to
judge, not compute: shared types, bulk names, function-boundary evidence and readability audits. All of it was
delivered as proposals in new files, by pull request (#15 to session 23's `checkpoint/laptop-types-23`).
Nothing on the laptop was built, verified or applied after L0. The frozen ledger copy still hashes to
`fde2dcaf…00ff40` and the live ledger to `698c365f…a68e1`.

## What the laptop produced

| Area | Output | Counts (end of session 23) |
|---|---|---|
| **R5 handover (L0)** | `docs/laptop/r5-ledger.jsonl` | 255 R5 rows that differ from the split baseline (808 accepts made on the laptop before the split) |
| **Shared types (L1)** | 61 headers in `include/gp4/types/proposed/` | field statuses across all of them: **724 confirmed**, 28 probable, 13 partial, 19 declared, 197 provisional |
| | `CarDynamicData.h` (GP4PP layout, 0x41c) | 290 / 17 / 9 / 3 / 11 (confirmed / probable / partial / declared / provisional), 570 functions |
| | `TrackSector.h` (GP4PP layout, 0x160; the ring 0x008943a0..0x00922060) | 64 / 11 / 2 / 7 / 25, 111 functions |
| | `Rec300_006380d8.h` (0x300 x 4, `WheelState` proposed, low) | 95 confirmed, 5 declared |
| | class headers: CGP4Shader plus 14 derived shaders; the 29-slot (7) and 31-slot (12 + members) menu families; families 0x005f0850, 0x005f0cec, 0x005f0d3c, 0x005f0f38 (+3 derived), 0x005f0758, 0x005f0548 / 0x005f0524, 0x005f9e9c, 0x005fa05c, 0x005fa068; R5 SlotTable, VoiceSlotTable, FontManager, ResourceCache, CAAudioDriverDX8EAX | vtable coverage: 63 of the desktop's 195 split vtables covered (`docs/types/vtable-coverage.md`) |
| | `GP4PPFlags.h` (GP4PP flag types) | 34 fields, 160 enumerators, 108 masks confirmed; `pitLaneState` is a bit enum (`CarPitLaneStateBits`) |
| **Names (L2)** | `docs/names/proposed-*.tsv`, each generated from its inputs | 208 rows: gp4pp 67, classes 92, strings 39, r5 8, community 2. **Correction (session 24, owner):** session 23 recorded that no public address lists exist beyond GP4PP. That was wrong: GP4 Memory Access is public on GitHub (Carlgpgames/GP4-Memory-Access-Public), and its patch database is linked from the release thread on grandprixgames.org. Mining them is task L6 |
| **Function boundaries (L3, closed)** | `docs/t3/starts-scan.tsv`, `disagreements.tsv`, `fallthrough-14.md`, `proposed-actions.tsv` (1,853 actions), `agreement.md` | the desktop's phase 1 review covers every open row (`docs/boundaries/proposed-actions-review.tsv`) |
| **Readability audit (L4)** | `docs/types/audit.md` | 6,263 files, 1,771 per-file structs; ties: 296 by class, 135 traced; 25 multi-file clusters without a shared type (all ruled: notes only) |
| **Adoption lists (L4)** | `docs/types/adoption-<family>.tsv/.json`, 13 families | CarDynamicData 499 files, TrackSector 73, class31 71, R5 54, class29 47, Rec300 40, CGP4Shader 35, audio_transfer 21, audio_engine 19, screen_objects 6, time_values 4, record_owners 3, sound_objects 3. Straddles open: 0 |

Owner rulings applied along the way are in `docs/types/rulings.json` and in `docs/types/README.md` ("Owner answers
of 2026-12-10 (3)" through "(13)"). The evidence rule (confirmed means used on a traced or class-tied base) is the
same in every header.

## Still waiting on the desktop

- **0x0043021c** (REQUESTS.md, open). It has no code entry, so the tracer cannot follow the shared tails
  0x004302e7 / 0x00430329. Four car bases stay probable until it is ruled: the 0x0042ff39 tail bases, and with
  them CarDynamicData +0x0c8 and +0x250. Re-run: `laptop_trace_bases.py`, then the CarDynamicData generator and
  adoption list (README "Regenerate").
- **Class 0x005f9c08** (audit cluster #2, deferred). Its constructor 0x005aa160 (size 0xb0) is still todo, and none
  of its methods is tied yet. Once the desktop accepts 0x005aa160, `laptop_class_scan.py` can produce the header.
- **The deferred derived classes** have README notes but no header. Each needs an accepted method that uses its own
  fields:
  - the ten derived classes of 0x005f0f38 (vtable, size, constructor and stores in README "The ten derived classes
    of 0x005f0f38");
  - 0x005f0464 and 0x005f060c (family 0x005f0548);
  - `CGP4WheelShader` (session 9);
  - the 30 smaller class families and the 1,144 single-file structs. The owner's scope cut of 2026-12-10 left these
    to the desktop's accept-time types (AGENTS.md rule 3, the `gp4-layout` agent).
- **Owner questions from session 23**, in its note:
  - 0x0043aed0's `car` is a ring record;
  - 18 older name-based trace rows sit on non-entry registers;
  - 0x00891504 is not yet an origin;
  - the build is the prepatched one.

## What the desktop needs to re-adopt

The last line of the laptop's list in `docs/laptop/REQUESTS.md` (session 23) is the complete set since phase 3's
adoption of the first 42 headers:
- **19 new headers:** Class_005f0524, Class_005f0548, Class_005f0758, Class_005f0850 (+ `_members`),
  Class_005f0cec, Class_005f0d3c, Class_005f0e00, Class_005f0ed4, Class_005f0eec, Class_005f0f38, Class_005f9e9c,
  Class_005fa05c, Class_005fa068, F1AudioDataTransfer, GP4PPFlags, GP4ScreenPosObject, GP4ScreenTextObject and
  Rec300_006380d8.
- **18 changed headers**, including CarDynamicData, TrackSector and the R5 and menu class headers.
- With them: the 13 adoption lists, `rulings.json` (the TrackSector +0xd0 widening, the +0x9c note) and the name
  files. Phase 3 has already imported 165 name rows. Still new are `proposed-community.tsv` and the class rows added
  since phase 3.

`python tools/laptop_readopt.py` lists the difference against the adopted copies at any time.

## Laptop tools worth keeping for re-runs

All are read-only (GP4.exe, `src/`, `progress/`, the frozen ledger copy):

| Tool | Re-run when |
|---|---|
| `laptop_field_usage.py --groups` | first, after any batch of accepts (rebuilds `build/types/field-usage.tsv`) |
| `laptop_trace_bases.py` | after accepts, or once 0x0043021c is ruled (the standing trace sweep) |
| `laptop_gen_gp4pp_type.py` (README "Regenerate" commands) | after the trace: CarDynamicData.h, TrackSector.h |
| `laptop_rec300.py` (+ `--header`) | after accepts touching 0x006380d8 |
| `laptop_class_scan.py`, `laptop_class_status.py`, `laptop_ctor_stores.py` | when a class's constructor or methods are accepted (0x005f9c08, the derived classes) |
| `laptop_adoption.py <family>` | after any header regeneration: the desktop's adoption input |
| `laptop_gen_flags.py` | after the CarDynamicData / TrackSector adoption lists change |
| `laptop_audit.py`, `laptop_check_layout.py` | after any header change (audit, offset/assert check) |
| `laptop_vtable_coverage.py`, `laptop_vtables_split.py` | when new class headers land |
| `laptop_readopt.py` | before each adoption checkpoint |
| `laptop_freshness.py --write` | when `progress/` changes (states and extents now) |
| `laptop_names_*.py` | to rebuild the name files from their inputs |

The rest are one-time tools: `laptop_export_r5.py` (L0), `laptop_starts_scan.py` and `laptop_starts_agreement.py`
(L3, closed), `laptop_trace_clusters.py` (its question is now part of the sweep), `laptop_gen_class29.py`,
`laptop_gen_class31.py`, `laptop_gen_shader_derived.py` and `laptop_class_rescan.py`. Keep them for provenance.
