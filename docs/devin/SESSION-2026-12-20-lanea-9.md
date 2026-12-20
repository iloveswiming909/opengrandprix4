# Devin Session 2026-12-20 (Lane A, D7 lifter evaluation - pilot findings)

Worktree `ogp4-devin`, branch `devin/d7-lift-pilot-01` from `origin/main`. D7 of `docs/DEVIN-TASKS.md`
(SPEED-PLAN section 5): run pcrecomp's `lift32` on 20 accepted R1/R3 functions, wrap in the try
harness, run the emu gate, compare against I1-I6, decide adopt-decoder-and-CFG or carry on. Two-day
budget. This note is the first milestone: toolchain feasibility plus the architectural compatibility
analysis, from running the lifter on real GP4 bytes. The 20-function harness pass is the next
milestone; nothing here is committed beyond this note (pcrecomp was cloned read-only into the
untracked `build/lift-eval/`, never vendored).

## Feasibility: the lifter runs on GP4.exe end to end

`pe_analyze.analyze_pe` + `Disassembler.disassemble_function(addr)` + `Lifter.lift_function(func)`
(pilot driver `build/lift-eval/pilot_lift.py`, 60 lines) lifted the first two pilot picks:

- `0x0040139d` (36 B, integer): decoded 3 blocks/14 insns, end 0x4013c1 - exactly the ledger's
  function boundary. The output's integer and flag semantics are careful on inspection: one-operand
  `imul` widening with CF/OF from the sign-extension test, `neg` CF from the pre-op value, add carry
  as `_a+_b <_a`, `cmp` borrow feeding `jge` - all correct ordering. CFG matches the original's
  branch structure.
- `0x00401000` (243 B, 11 branches): decoded 20 blocks/78 insns, end 0x4010f3 - again exactly the
  next function's start.

So the decoder + CFG recovery - the parts D7 considers adopting - already agree with the project's
ground truth on first contact.

## The architectural finding: the runtime model cannot meet the oracle

`lift32`'s output is whole-machine recompilation C, not per-function drop-in code:

1. **x87 as C `double`.** The x87 stack is `_st[8]` of host doubles with a simulated `_fp_top`
   (plus an `int64` shadow for exact integer loads). The lifter's own comments admit a double keeps
   only 53 bits where x87 keeps 64. Every arithmetic chain that the original runs in 80-bit
   intermediate precision rounds differently, and the transcendendental instructions GP4's core
   depends on (`fpatan`, `fyl2x`, `fsin`/`fcos`, `fprem` in round-down mode 0x077F) have no
   bit-exact host-double approximation at all - x87 microcode is not libm. I3 (compiled C never
   touches the FPU; x87 only through naked helpers on the real registers) and the oracle's
   bit-exact x87 comparison are unmeetable in this model. This is not a defect to fix; it is the
   design difference the adoption decision turns on: anything adopted must feed gp4lift's emitter,
   never pcrecomp's x87 runtime.
2. **Global-register, own-stack machine.** Output assumes `eax`/`esp`/... are runtime globals,
   memory is `MEM32(addr) = *(uint32_t*)(addr + g_mem_base)` (identity map suits the oracle: the
   original image is mapped at original addresses, so `g_mem_base = 0` is consistent with I5), and
   calls/returns go through `RECOMP_CALL`/dispatch macros. Per-function harness wrapping is still
   possible in principle - load the spec's registers into the globals, run the body, read back -
   the same shape as pcrecomp's own `difftest.py`, which validates lifts against Unicorn exactly
   the way our gate does.
3. **MSVC compatibility is confirmed.** `recomp_types.h` (1,628 lines) uses GCC statement
   expressions in the fast path but carries portable fallbacks (`#undef POP32_VAL` ->
   `_pop32(&sp)`). Compile test (`build/lift-eval/compile_test.py`, the project's own MSVC x86
   toolchain and close-to-gate flags `/O2 /arch:IA32 /fp:precise`): the complete unmodified lift
   of 0x0040139d, including `RECOMP_ENTER`/`RECOMP_CALL`/`RECOMP_FLAGS_*`, compiles with rc 0 and
   no errors - only two unreferenced-label warnings from the lifter's label-per-block style.
4. **The flag transfer across calls is the right model for the asm regions.** `RECOMP_CALL` pushes
   a dummy return address, hands the caller's flags and registers to the callee through globals
   (`RECOMP_FLAGS_OUT`/`REGS_OUT`) and takes them back after - call-boundary flag and register
   liveness, the same property `gp4re/liveness.py` proves for R1/R3 callers. The integration cost
   is concentrated here: harness callees must run as original machine code at their original
   addresses (the oracle maps the image), so the shim generator must rewrite each
   `RECOMP_CALL(sub_XXXX)` into the register/flag protocol of a real-mode absolute call - doable,
   but it is a semantic adapter, not a sed.

## Pilot plan for the 20-function pass (next milestone)

Candidate selection: accepted R1 (0x401000-0x446160) and R3 (0x510000-0x560000) functions with
`x87=0` in the ledger (integer-only, so the x87-model gap does not contaminate the decoder/CFG
measurement), sizes spread across 16-512 bytes, branches and loops included. First picks verified
x87=0: 0x0040139d, 0x00401000. Per function: lift, compile the body plus the runtime macros under
MSVC x86 `/arch:IA32`, adapt into the try harness behind a small register loader/extractor shim,
run `verify` with the accepted spec (integer functions only need integer-exact semantics). The pass
count over 20, plus the invariant checklist I1-I6 per function, is the adoption evidence. x87-using
functions are deliberately out of the empirical sample: they cannot pass in this runtime, and they
are the majority of what gp4lift's emitter design exists for.

## Preliminary read (not the decision)

The decision point is after the 20-function pass, but the shape is already visible: adoption can
only mean the decoder, CFG recovery and per-instruction integer/flag translation tables - the parts
that were correct on first contact here - as a library under gp4lift's emitter. The runtime,
dispatch ABI and x87 model are architecturally excluded by I3/I4 even where they compile.

## For the lead

- Nothing to merge beyond visibility: this is an interim evaluation note. The pilot driver and
  pcrecomp clone stay untracked in `build/lift-eval/` (pcrecomp is MIT - vendoring is permissible if
  the decision is adopt, but no third-party code is in this PR).
- If the checkpoint schedule wants the D7 decision sooner than the empirical pass, the x87 finding
  alone already rules out every adoption shape except decoder/CFG-under-our-emitter.

## Next

- Milestone 2 remaining: the harness shim generator (RECOMP_CALL -> oracle absolute calls, register
  load/extract entry) and the 20-function emu-gate pass. MSVC compile compatibility is already
  confirmed, so the risk left is semantic adaptation, not toolchain.
