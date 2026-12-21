# Name proposals (laptop, C9)

The ledger states quoted in the `evidence` columns (accepted, todo, ...) are state per progress/ledger.txt @ c4c3b27
(updated in place in session 8; `tools/laptop_freshness.py`). Function starts, names, strings and globals the
tools read come from the frozen ledger, 2026-12-08.

These are proposals for the desktop's naming pass. Nothing here is in the ledger: the laptop's
ledger is frozen. Every row has evidence (AGENTS.md rule 8). Columns: `address  name  ident
kind  evidence  confidence`.

Confidence words:
- **high**: direct evidence for this address, such as the function's own debug string, a GP4PP
  call target, or a constructor that stores the class's vtable.
- **medium**: the evidence is indirect, such as a role read from the accepted description or a
  class name inferred.
- **low** (session 10, owner answer 2026-12-09 (6)): a provisional, behaviour-based name with no
  string or community source. AGENTS.md rule 8 accepts behaviour as evidence; the evidence column
  says what the code does. Type headers keep their vtable-address struct names (`Class_005fa374`)
  until a name reaches medium.
- **existing**: the ledger already has a different name. It is listed for comparison and is
  never meant to override.
- **agrees**: same as the ledger.
- **ambiguous**: no single owner. Listed for a human; not a proposal.
- **alias** (session 18, rule (c) below): a community name for a function the binary's own string
  names differently. It is kept as an alias of the string's name and is not a proposal of its own.

**Class name evidence (owner answer 2026-12-10 (8) A4).**
- (a) A `Class::Method` string used by a function in the class's own vtable slot is `high`, and the
  header takes that name (`GP4ScreenTextObject`, `CAAudioDriverDX8EAX`). A base class named only from
  its derived classes is `low` and its header keeps the address name (`Class_005f0850`).
- (b) A prose error string that names the class from outside its code (for example "ERROR - F1 Audio
  Data Receiver Class not created", printed by the creator 0x00509f00) is `medium`: `F1AudioDataReceiver`.
- (c) **The binary's own string beats a community name.** Where `proposed-strings.tsv` (high or medium)
  and GP4PP name the same function differently, the string's name is the proposal and the GP4PP name
  is kept as an alias: `laptop_names_gp4pp.py` marks that row `alias`, and `laptop_names_strings.py`
  notes the alias in the string row's evidence. Applied in session 18; it changed one name:
  0x0046f850 is `CGP4Cockpit::LoadMesh` (ident `CGP4Cockpit_LoadMesh`, high), with GP4PP's
  `CockpitLoadMesh` (Patches/SteeringWheels.cpp:151) as its alias. No other address has both
  (the class and R5 inputs share no address with GP4PP).

| File | Source | Rows | high / medium / existing / ambiguous |
|---|---|---|---|
| `proposed-gp4pp.tsv` | GP4PP `DWORD <name> = 0x...` declarations (a8ef59f), checked against the ledger's function starts and data references | 67 (30 functions, 37 globals) | 59 / 5 / 2 / 0, plus 1 alias (0x0046f850, rule (c)) |
| `proposed-r5.tsv` | the 8 laptop R5 names (`docs/laptop/names-r5.txt`), all already in the ledger as provisional | 8 | 6 / 2 / 0 / 0 |
| `proposed-classes.tsv` | the R5 class headers in `include/gp4/types/proposed/` (constructors, destructors, vtable slots, static instances), from `classes.in.tsv` | 78 | 33 / 34 / 0 / 0, plus 11 low: 8 class names (sessions 10, 12), `MenuElement_Create` and `Menu_Load` (session 12), and the struct name `WheelState` (session 16) |
| `proposed-community.tsv` (sessions 23, 24) | the community sources (L2, L6): `tools/laptop_names_community.py` from `community.in.tsv` (hand rows: gp4nocd's two, 16 from session 24's L6 sites, 4 from session 25's mod patch files) and, mechanically, the GP4 Memory Access offset database's global labels via `community-sites.tsv` | 77 | 0 / 61 / 0 / 0, plus 16 low |
| `proposed-strings.tsv` | GP4's own `Class::Method` debug strings (33 names) | 39 | 17 / 0 / 4 / 18 |
| `proposed-wave.tsv` (sessions 34/38/39/41-45, L12) | hand rows in `wave.in.tsv`: names for accepted functions still `FUN_`-named at the latest export | 1130 | 151 high, 378 medium, 601 low |

**`community-sites.tsv` (L6, session 24)** is not a name file: it is the evidence table behind the L6 rows, written by
`tools/laptop_community_sites.py`. One row per community patch, hook or offset site (770: the GP4 Memory Access offset
database, 566; GP4PP, 185; HiResPitcrew, 15; GP4-Folder-Extender, 4), with the source's own label and description, the
containing function per `progress/functions.tsv` (78 functions), its state and exported name, the instruction at the site,
or, for data, how many functions refer to it in the frozen ledger. The database's `address` column is a file offset
(0x243BA8 holds "FERRARI", its default for car slot 1). Rules applied to the database's data labels: a numbered-series
or table-element address waits for a layout (415); "Unknown ..." labels (30) and patch-purpose labels such as "Disable
hi_ prefix" (10) are not names. Sources are cloned outside the repo; only derived rows are committed.

Cross-checks: GP4PP's `CockpitLoadMesh` and the string `CGP4Cockpit::LoadMesh` name the same
function, 0x0046f850 (settled by rule (c): the string's name wins). Two GP4PP names differ from the ledger: 0x0044d440 `DeviceFlushState`
(ledger: `D3DStateCache_Flush`) and 0x005372de `LoadTweakerFunc` (ledger: `Log_Open`). 19 GP4PP
addresses are mid-function patch sites and are left out.

Type-status rulings of 2026-12-09 (nested-type chains, static-instance size) are in
`docs/types/rulings.json` and `docs/types/README.md`.

Naming style (owner ruling 2026-12-09): `name` is the readable form, `Class::Method` for class
methods; `ident` is the ledger and C-symbol form, `Class_Method`. Plain functions and globals carry
the same value in both columns, and GP4PP's names are kept as written. Constructors and
destructors have no ledger precedent; `ident` uses `Class_Constructor` and `Class_Destructor`
(kept by the owner, 2026-12-09), and `Class_DeletingDestructor` for the vtable slot that runs the
destructor body and then frees the object (`name` keeps MSVC's ``Class::`scalar deleting destructor'``;
for example CAAudioDriverDX8EAX slot 6, 0x005ac880). Pattern: `call <dtor body>; test byte [esp+8],1;
je; push esi; call 0x00446a60; ... ret 4`. Five such slots in the scanned vtables: SlotTable 0x005a7b20,
VoiceSlotTable 0x005ac720, CAAudioDriverDX8EAX 0x005ac880, and its two unnamed bases 0x005a8390
(vtable 0x005f9a40) and 0x005b2cb0 (0x005f9eb8), which get names when their classes do.
A name in ledger form whose prefix is a class named in these files (`FontManager_StaticInit`) is
shown as `FontManager::StaticInit` in `name`.

**The inputs rule (owner answer 2026-12-09 (6), session 10).** Output files (`proposed-*.tsv`)
are only generated. Every naming judgment (a name, its kind, evidence and confidence) lives only in a
hand-kept input: `docs/names/classes.in.tsv` and `docs/laptop/names-r5.txt`. The other two outputs
have no judgments of their own: they are derived mechanically from GP4PP and the ledger's strings.
All four outputs must be rebuildable from the inputs alone. Checked in session 10: running the four
generators below on `main` produced no diff. Adding the seven class names to `classes.in.tsv` changed
only those seven rows of `proposed-classes.tsv`.

Kinds: `function`, `global`, and `class` (session 10): a class name keyed by its vtable address.

**Name files are only ever generated, never edited by hand** (owner answer 2026-12-09 (4), A3).
Every tool writes through `tools/laptop_names_common.py`, which fills `ident` and applies the
class form above. Hand judgments live only in the tools' inputs, which have no `ident` column:

| File | Generated by | Input |
|---|---|---|
| `proposed-gp4pp.tsv` | `python tools/laptop_names_gp4pp.py` | GP4PP (`~/ref/GP4PP`), the frozen ledger, GP4.exe |
| `proposed-strings.tsv` | `python tools/laptop_names_strings.py` | the frozen ledger's strings |
| `proposed-r5.tsv` | `python tools/laptop_names_r5.py` | `docs/laptop/names-r5.txt` |
| `proposed-classes.tsv` | `python tools/laptop_class_scan.py --names` | `docs/names/classes.in.tsv` (one row per class name decision, with its evidence; `build/types/classes/<Class>.json` is the scan evidence it cites) |
| `proposed-wave.tsv` | `python tools/laptop_names_wave.py` | `docs/names/wave.in.tsv` (one row per name decision for a `FUN_` accept, with its evidence) |

`docs/names/laneb-review.tsv` (session 34, L12) is a review record, not a proposal file, so it is
kept by hand: one row per name the lane B driver proposed (`docs/naming/laneb-*.tsv` or the
"Proposed names" block of `build/laneb/report.md` when the desktop commits it), with the laptop's
verdict — **confirmable** (the evidence is direct enough to confirm), **provisional** (the evidence
holds but is indirect or behaviour-only) or **rejected** (the evidence does not support the name;
the note names the replacement) — and what the evidence was.

States in the evidence come from `tools/laptop_freshness.py`; the label is the one at the top of
this file, not repeated per row. `tools/laptop_names_ident.py` is retired (its rule is in
`laptop_names_common.py`).

First regeneration (session 9): `proposed-gp4pp.tsv`, `proposed-strings.tsv` and
`proposed-r5.tsv` came out byte-identical to the hand-edited files. `proposed-classes.tsv`
differs in 20 lines: 19 are CSV quoting only (evidence containing `"` is now quoted, as in the
other files), and 0x0045e7e0 `CGP4Shader_CreateAll` becomes `CGP4Shader::CreateAll` in `name` (the class form
above; `ident` stays `CGP4Shader_CreateAll`). It had been added by hand after the old ident tool last ran.

Regenerate (read-only: the frozen ledger copy, GP4.exe and ~/ref/GP4PP):

    python tools/laptop_names_gp4pp.py
    python tools/laptop_names_strings.py
    python tools/laptop_names_r5.py
    python tools/laptop_class_scan.py --names

**`WheelState` (session 16, owner answer 2026-12-10 (6)).** `classes.in.tsv` has one row of kind `struct`:
0x006380d8 `WheelState` (low), the element type of the 4 x 0x300 array at 0x006380d8. The evidence is
behaviour (0x0041062a pairs elements 0-3 with GP4PP's per-wheel `tyreLoad_0x2EC` wheels; 0x004190d7 pairs
element i with byte i of car +0x240). The header `Rec300_006380d8.h` keeps its address name until a string
or a source naming the array itself gives medium.

## Community tool lists (L2, session 23)

The plan's community tools are GP4 Memory Access, CSM/TSM, GPxPatch and GP4 Tweaker
(`docs/OPTIMISATION-PLAN.md`, "Shortcuts"). None of them publishes an address list, and the plan's route is to ask
the authors on the Grand Prix Games forum. That needs a person, not the laptop.
- GP4PP's lists are already in `proposed-gp4pp.tsv`.
- GP4MemLib (GP4PP's submodule) is a memory-access helper library and holds no addresses.
- A web search found no other public list for GP4.exe.

The one public tool with code for this build is **gp4nocd** (github.com/Lassii-/gp4nocd, by Lassi Eloranta). Its
patcher accepts only the GP4.exe with SHA1 `592903176a7d52e0ad0deef2541a88554ed4181d`, which is this build, and NOPs
two jumps in `Game_Init` (0x0054bb3d). `tools/laptop_names_community.py` re-derives both sites from a local clone
(outside the repo) and checks each one against GP4.exe:
- **0x0054bc0f `je`** tests the result of 0x005370bd on both paths into the test. 0x005370bd looks for a CD-ROM
  drive that holds `\sound\pc\tk3.st1`. Proposed name: `FindSoundCdDrive`, medium (behaviour plus the
  patch site). Its drive-type table 0x0081ea08 is `g_DriveTypeByLetter`, low.
- **0x0054bc18 `jne`** tests the result of 0x00509f00, the F1 audio data creator (`F1AudioDataReceiver`, above).
  With the jump NOPed, 0x00518a9a and the two calls to 0x005ae9a0 are skipped. The patch gives no name for these, so
  none is proposed.

gp4nocd's README calls this build "the commonly available prepatched version". That fits what the code shows:
0x005370bd has NOP runs where a CD check would be (0x005370d0..0x005370d5, 0x005370f7, 0x0053710a), and
0x00527f80 is a bare `ret`. The reconstructions reproduce this build as it is, so this changes nothing in the
method. It is recorded here for the owner (session 23 note, question 4).
