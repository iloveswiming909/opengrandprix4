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
- **existing**: the ledger already has a different name. It is listed for comparison and is
  never meant to override.
- **agrees**: same as the ledger.
- **ambiguous**: no single owner. Listed for a human; not a proposal.

| File | Source | Rows | high / medium / existing / ambiguous |
|---|---|---|---|
| `proposed-gp4pp.tsv` | GP4PP `DWORD <name> = 0x...` declarations (a8ef59f), checked against the ledger's function starts and data references | 67 (30 functions, 37 globals) | 60 / 5 / 2 / 0 |
| `proposed-r5.tsv` | the 8 laptop R5 names (`docs/laptop/names-r5.txt`), all already in the ledger as provisional | 8 | 6 / 2 / 0 / 0 |
| `proposed-classes.tsv` | the R5 class headers in `include/gp4/types/proposed/` (constructors, destructors, vtable slots, static instances) | 26 | 9 / 17 / 0 / 0 |
| `proposed-strings.tsv` | GP4's own `Class::Method` debug strings (33 names) | 39 | 17 / 0 / 4 / 18 |

Cross-checks: GP4PP's `CockpitLoadMesh` and the string `CGP4Cockpit::LoadMesh` name the same
function, 0x0046f850. Two GP4PP names differ from the ledger: 0x0044d440 `DeviceFlushState`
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
shown as `FontManager::StaticInit` in `name`. `python tools/laptop_names_ident.py` adds the column;
run it after `laptop_names_gp4pp.py` and `laptop_names_strings.py`, which write the files
without it.

Regenerate (read-only: the frozen ledger copy, GP4.exe and ~/ref/GP4PP):

    python tools/laptop_names_gp4pp.py
    python tools/laptop_names_strings.py

`proposed-r5.tsv` and `proposed-classes.tsv` are written by hand from the sources named in each row.
