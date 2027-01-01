# Callees that cannot run in the emulator (`model=`)

Some callees never finish in the emulator: the menu runner, message boxes, the file dialog, the window
stack's message pump, the wait for the link partner. The gate can skip them: name them in the spec,

    GP4_IMPL(0x0052c43d, Name, "regs(...) -> (eax); model=0x53c8af+0x54faff; gfields={...}")

`work show` prints the exact list for this function. Only callees with a contract in
`specs/callee_models.json` are allowed (read-only for workers; ask for others in `needs`).

What the gate then checks at every such call, in both runs: the callee, its declared input registers
(for example `esi` = the menu definition), and **all memory written so far**. So write every global
before the call that the original writes before it, and nothing else. After the call:

- The callee returns seeded results: for a menu, the chosen item in `eax` and in `0x0081e4f8`.
- Every other register and flag is garbage. If the original uses one afterwards, say so in `needs`.
- **Read globals on the same side of the call as the original.** If it reads `[g]` again after the call,
  read it again; if it kept the value in a register, keep it in a local. The gate reports a difference as
  "after modelled call N the original reads 0x... and the reconstruction does not".

Practical notes:

- Do not use `emu=skip` for these functions any more, and do not call the menu runner's own callees.
- Call the callee as before: `gp4::Regs r = {}; r.esi = 0x...; gp4::call_regs(0x0053c8af, r);` then `r.eax`.
- A loop "until the player leaves the menu" ends by itself: after some calls the model returns 0 or 1. If your
  loop ends on another item, or a `switch` has more items than the model returns, defer with the item values in
  `needs` (for example "0x53c8af must return 0..11 for this menu and end with 9"); the lead adds them.
- `work show` may print a **tested start state**: a spec with which the original already runs. Start from it.
- State the *other* callees need, as shared layouts (compose with `+` after `globals=layout=`):
  `texttable_00835846` (message texts by id; without it every text append faults at 0x0054d7c4),
  `surfcopy_00549d55` (menu background copies, 0x00549d51), and for anything that touches the menu controls
  (0x00b3d52c, 0x00b471c4, faults at 0x004fd1e4 or 0x005b6d2c)
  `fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808+menustate_00b3d52c` with `comfail=off`.
- "the contract of a modelled callee misses an output": the original uses a register or flag after the call that the
  contract does not give. Do not work around it: defer with the register, the address that reads it and the callee.

Verified on 1 January 2027 (about 130 accepts):

- **Repeated calls.** Write two calls of the same callee that the original makes once in a loop or branch as one
  `static __declspec(noinline)` helper, and two calls that it makes separately as they are. The shape gate counts calls, and the compiler
  merges equal `call_regs` at the ends of an `if/else`: give each its own `noinline` helper.
- **Jump tables after a clamp** (`cmp eax, N; jb; mov eax, N-1; shl eax, 2; add eax, table; jmp [eax]`): the original leaves the
  address of the entry in `eax` and the flags of the addition:
  `r->eax = table + i * 4; r->eflags = gp4::flags::merge(r->eflags, gp4::flags::add32(i * 4, table));`
- **A jump to another ledger function** is a call of that function as the last action.
- **Empty compares before a return** still set flags that an unknown caller could read: write them to `r->eflags`.
- **A target that re-enters itself** through a callee must have that callee modelled.
- **Writers of files** need `model=0x536096`: the real packer runs out of budget. Paths for a failed reservation need `model=0x549d26`.
- **`pushal` bridges**: copy `*r` to a local, call with the copy, take back only `eflags`.
- **Spec forms**: `ptr[0x40]:bytes` (not `:u32`), field lists use `4:u32`; an empty `gfields={}` is an error; `wall=` is at most 3600;
  `globals=fuzz:i32` overwrites string constants, so pin them or use layouts; register inputs stay inside `regs(...)`.
- **`if (i == 0)` in a loop** can fold to false in the emulated build: write `i < 1`.
