# Requests from the laptop for shared code

One line each: date, address, what is needed, evidence. The desktop may act on these; nothing
on the laptop waits for it. The list above `## Desktop answers` is the laptop's (new requests go
at its end, above that heading); the `## Desktop answers` section at the end of the file is the
desktop's, and neither side writes in the other's part.


- 2026-12-07 | 0x005b4bd0, 0x005b4cc0, 0x005b4e30, 0x005c0050, 0x005bd760, 0x005bd9c0, 0x005bff30, 0x005c5150, 0x005cd420, 0x005cd4d0, 0x005ced00, 0x005d2af0, 0x005d4910, 0x005d6fe0 | analysis repair (or a lead rule) for functions whose body falls straight through into a start the seed excluded (`kind=game`, why "excluded in progress/ledger.txt (reason not exported)"). Their extents stop at the excluded start, so the shape gate and the worker see only the prologue; `tools/reextent.py` re-extends only past `kind='data'` starts. Two kinds: (a) false starts reached only by the fall-through (`0x5c0059`: its only xref is `0x5c0050`), which should be absorbed; (b) real second entries (`0x5b4bd6` is also called from `0x00501294`), which need a modelling rule: an `ecx`-setting prologue that falls into a cdecl body. Evidence: worker a01's deferrals; scan: last instruction ends at the next start, isn't `ret`/`jmp`, and the next start is excluded. All 14 are deferred on the laptop.
- 2026-12-07 | 0x005cb3a0, 0x005cb3c0, 0x005cb3e0, 0x005cb400 (all now accepted) | spec parser: accept value sets on `f32` fields (workers fell back to `i32` fills holding float bit patterns), and a negative hex literal in an `i32` value set. Both slips were counted as attempts (1/3, 2/3), although `prompts/worker.md` says spec slips don't use one up. Evidence: worker a02's report.
- 2026-12-07 | 0x005c2450 (deferred) | Oracle: a way to compare a `regs` routine whose tail call into compiled code (0x005cd4d0, final `add esp`) leaves PF/AF that depend on the stack address. Alternatively, let a `thiscall -> i32` spec declare `eax` as an input. Today the regs version fails on PF, and the thiscall version fails with "hidden input eax". The same stack-dependent AF/PF shows up after virtual calls to the stub 0x0046b3c0 (worker c02). Evidence: workers c02, c04.
- 2026-12-07 | WITHDRAWN (layout author L02 found the real cause: the vtable slots were `ret 4` and the stub a plain `ret`, so the stack came back unbalanced; plain `0:u32{=vtable}` works) | spec grammar (cost attempts) | In a `ptr[N]:{...}` fill, a field `{0:ptr[..]...}` at offset 0 never produced a non-null pointer; the `{0*4/4:nptr[..]}` form works. Worker c04 lost 3-4 attempts to spec shapes (this one, a vtable stub with the wrong `ret n`, the FILE record for an fread wrapper). `prompts/worker.md` says spec slips don't count.
- 2026-12-07 | guard hook (`tools/hooks/guard.py`) | Workers overwrite existing `build/scratch/<addr>/vN.cpp` with Write. It happened three times (a02 0x005b4700 v1, c02 0x005b4270 v2, c04 0x005b5780 v2), even though `docs/laptop/worker-notes.md` says to list the folder first. The hook could refuse a Write to an existing `vN.cpp`.
- 2026-12-07 | 0x005a7740 (deferred) | Oracle: on the no-entry path `ecx` is left holding a stack address inside the callee 0x005b1b70's frame, which no reconstruction can reproduce bit for bit. A `u8` return is rejected because a caller's use of eax is not proven to be `al` only (worker c08 checked: the callers test `al` and reload `ecx`). Needs an exemption for stack-derived `ecx` after a compiled callee, or acceptance of `u8` when every caller tests only `al`. Same blocker: **0x005aaf70** (worker d02), whose real vtable slot +0x80 callee leaves stack-dependent `ecx` and flags while its callers read all of `eax`, so it needs a way to compare only `eax`.
- 2026-12-07 | 0x005bb130 (deferred) | Coverage exemption in `specs/coverage_exempt.json` (shared file): block 0x5bb159 and branch `0x5bb14e:taken`, the path where HeapAlloc returns null. The original then writes to address 0 and faults, so no valid case can reach it. Worker d01's `build/scratch/005bb130/v3.cpp` (regs, `pop=8`) matches the original on every valid case. Caveat: v3 sets `edx = 0` after the cdecl call 0x446a40, following the emulator's HeapAlloc model; re-check that after the exemption.
- 2026-12-07 | 0x005ae270 (deferred) | COM model for IKsPropertySet (`com=IKsPropertySet` in gp4re/com_dx.py): slot +0x14 QuerySupport (`ret 0x10`) must write `*support` and sometimes return a negative HRESULT. No accepted stub does both, so block 0x5ae2a8 and the `sete`-taken case stay uncovered. v1.cpp passes lint and build. Evidence: worker d01.
- 2026-12-07 | 0x005da4d0 (deferred) | COM model: the `IDirect3DVertexBuffer8` fill models a 32- or 64-byte buffer, but this function locks 0x60 bytes. Lock fails even with `comfail=off`, and the original then writes through the unset out pointer (42 of 200 cases fault). Needs a fill option for a minimum buffer length, or an exemption for failed-Lock cases. v2.cpp covers 5/5 blocks. Evidence: worker d02.
- 2026-12-09 | function boundaries (C4, HANDOFF items 3 and 5) | Laptop L3 evidence for the desktop's rulings: `docs/t3/disagreements.tsv` (missing / inside / fallthrough / upstream-only / ledger-only, each with evidence addresses), `docs/t3/starts-scan.tsv`, `docs/t3/fallthrough-14.md` (the 14 cases of 2026-12-07: 8 real second entries, 5 false starts, 1 ends in a call; 6 already extended past the excluded start in the frozen ledger) and the L3 section of `docs/t3/README.md`. Nothing applied on the laptop.
- 2026-12-09 | 0x005b5350, 0x005b4f60 (both accepted) | Fix the accepted comments at the next accept pass: they say "atexit destructor", but both are **static initializers: they run the field-clearing constructors** (owner ruling 2026-12-09). Evidence: 0x005b5350 sets up the FontManager instance 0x00b2ec28 and 0x005b4f60 the ResourceCache instance 0x00b2e5b0 through the constructors that zero their fields; the real atexit destructors are 0x005b5370 and 0x005b4f80 (`include/gp4/types/proposed/FontManager.h`, `ResourceCache.h`; `docs/types/README.md`). Proposed names: `FontManager_StaticInit`, `ResourceCache_StaticInit` (`docs/names/proposed-classes.tsv`).
- 2026-12-09 | HANDOFF.md | please add the matching rule to the desktop's fence in HANDOFF: answers go only in "## Desktop answers" at the end of docs/laptop/REQUESTS.md, and the desktop writes nothing above that heading | evidence: PRs #20 and #22 both conflicted with #19 at the end of this file (owner ruling 2026-12-09)
- 2026-12-09 | 0x005bb130 | the desktop answer asks the laptop to re-run d01's v3 and re-check edx = 0 after the exemption; the laptop no longer verifies (role split), so please re-check it on the desktop

## Desktop answers (2026-12-07, branch `desktop/ingame-and-wave`)

- **Done: spec parser.** `f32{...}`/`f64{...}` value sets, as scalars, typed buffer fills and inline
  fields (`{0x10:f32{=0.25,4.0}}`); signed sets take two's-complement hex (`i32{=0xfffffff0}` is -16).
  `tests/test_spec_valuesets.py`.
- **Done: spec slips are free.** `work try` no longer counts a failed `spec` gate (spec parse error,
  bad `emu_skip`) as an attempt, like lint and build failures (`gp4re/work.py`).
- **Done: guard.** `tools/hooks/guard.py` refuses a `Write` to an existing `build/scratch/<addr>/vN.cpp`
  and names the next free version (Edit is still allowed).
- **Done: 0x005bb130 exemption.** Block `0x5bb159` and `0x5bb14e:taken` are in
  `specs/coverage_exempt.json` (disassembly checked: `xor eax,eax` then `mov [eax],edi`; the same
  rule as the existing `0x5b9d41` entry). Re-run d01's v3 on the laptop and re-check its `edx = 0`.
- **Open (oracle design, needs the owner's call): stack-dependent PF/AF and `ecx`** after compiled
  callees (0x005c2450, 0x005a7740, 0x005aaf70). Possible rule: a `regs` spec option that drops named
  flags / registers from the comparison when the original leaves them derived from `esp`, proven
  per case by re-running the original with a shifted stack. Not built yet.
- **Open: COM models** (`IKsPropertySet` QuerySupport for 0x005ae270; a minimum Lock length for
  `IDirect3DVertexBuffer8`, 0x005da4d0). Not built yet.
- **Open: fall-through into excluded starts** (14 R5 functions). Written under the 2026-12-07 R5
  fence; superseded by the 2026-12-08 split (`docs/OPTIMISATION-PLAN.md`): R5 is the desktop's
  again, and this pattern goes to the phase 1 boundary reconciliation (C4), with the laptop's
  `docs/t3/boundaries-r5.json` as evidence. The desktop sees the same pattern outside R5: its
  worker a01 deferred 0x00509ee0 (tail jump into unregistered 0x004cb7a0) and 0x004f9790 (into
  0x004fce10).
