# Requests from the laptop for shared code

One line each: date, address, what is needed, evidence. The desktop may act on these; nothing
on the laptop waits for it.


- 2026-12-07 | 0x005b4bd0, 0x005b4cc0, 0x005b4e30, 0x005c0050, 0x005bd760, 0x005bd9c0, 0x005bff30, 0x005c5150, 0x005cd420, 0x005cd4d0, 0x005ced00, 0x005d2af0, 0x005d4910, 0x005d6fe0 | analysis repair (or a lead rule) for functions whose body falls straight through into a start the seed excluded (`kind=game`, why "excluded in progress/ledger.txt (reason not exported)"). Their extents stop at the excluded start, so the shape gate and the worker see only the prologue; `tools/reextent.py` re-extends only past `kind='data'` starts. Two kinds: (a) false starts reached only by the fall-through (`0x5c0059`: its only xref is `0x5c0050`), which should be absorbed; (b) real second entries (`0x5b4bd6` is also called from `0x00501294`), which need a modelling rule: an `ecx`-setting prologue that falls into a cdecl body. Evidence: worker a01's deferrals; scan: last instruction ends at the next start, isn't `ret`/`jmp`, and the next start is excluded. All 14 are deferred on the laptop.
- 2026-12-07 | 0x005cb3a0, 0x005cb3c0, 0x005cb3e0, 0x005cb400 (all now accepted) | spec parser: accept value sets on `f32` fields (workers fell back to `i32` fills holding float bit patterns), and a negative hex literal in an `i32` value set. Both slips were counted as attempts (1/3, 2/3), although `prompts/worker.md` says spec slips don't use one up. Evidence: worker a02's report.
