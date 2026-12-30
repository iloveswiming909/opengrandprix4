# Module: spec grammar for pointers, globals and layouts

Added when the function reads globals or takes pointers (this, pointer registers or arguments).

- **Inline buffers (no lead layout needed).** `ptr[N]:{off:type, off*count/stride:type, ...}`;
  unlisted bytes are zero (start with `*bytes,` for a random background). Fields nest:
  `thiscall(ptr[0x20]:{8:ptr[0x140]:bytes, 0xc:u32[0..15]}, u32) -> void`, a COM member
  `{0:nptr[16]:com=IDirectInputDevice8A}`, a GP4 object with its real vtable
  `{0x17d4:nptr[0x40]:{0:u32{=VTBL}, 4:i32[0..3]}}`, a 20-slot pointer table
  `{0xc*20/4:nptr[0x100]:bytes}`, a terminating list of 1..3 nodes
  `{4:nptr[0x48]:{0x44:nptr[0x48]:{0x44:nptr[0x48]:{0x44:u32{=0}}}}}`, a pointer biased into its
  block (`ptr[0x80]+4:{0:u32[0..3]}`). No `;` inside (it separates options). A field at offset 0
  that must be non-null: the `{0*4/4:nptr[..]}` form works.
- **Inline globals.** `gfields={addr:type, addr*count/stride:type, ...}`, same grammar, applied
  after `globals=` (wins on overlap): `cdecl() -> void; globals=fuzz:i32; gfields={0x00a52048:
  nptr[0x234]:{0x230:nptr[0x234]:{0x230:u32{=0}}}, 0x00b1c8c8:u32{=0,1}}`. Addresses must lie in
  GP4's writable data. Only narrow a value where the original faults or callers cannot pass it.
- `globals=fuzz:i32` varies only globals the code addresses DIRECTLY; for a single 32-bit scalar
  getter/setter that does not dereference or index it, that is enough. Byte/word fields,
  mixed-width state and bounded tables need fields or layouts.
- Value sets: `u32{0x36314c20,...}` draws mostly from the set (FourCC dispatchers),
  `u32{=a,b}` ONLY from it (indexes, fixed pointers); pointer fills take them too
  (`ptr[0x40]:u8{0x20,0x22,0x09}`); `f32{=0.25,4.0}`; signed sets take two's-complement hex
  (`i32{=0xfffffff0}` is -16). One bounded element type for a whole buffer:
  `ptr[0x310]:i16[-32767..32767]`.
- `rec[base,stride,lo..hi]`: a register holding a record-aligned address into a fixed array
  (`esi:rec[0x66fef0,0x41c,0..21]`). `rel[reg,stride,lo..hi]` ties a register to an earlier one
  (`edi:rec[0x8943a0,0x160,0..11], ebp:rel[edi,0x160,1..12]`). In a cdecl/stdcall spec a later
  stack argument can likewise be `rel[argN,stride,lo..hi]` (`arg1:rel[arg0,0xc,0..8]` is
  `arg0 + k*0xc`, for a `[begin,end)` range of 12-byte records).
- Lead layouts: `; globals=layout=<name>`, combined `layout=<a>+<b>` (later wins on overlap),
  `fuzz:i32+layout=<a>`; pointer arguments compose too (`esi:ptr[0x420]:layout=rec_a+rec_b`).
  Lead layouts are needed for aliasing (`alias`, `points_into`, cyclic `self` links: pointer
  chains of any depth), a global that must sometimes EQUAL a register, and tables shared by many
  functions. Ask precisely in `needs`: addresses, offsets, widths, ranges, why.
- Wrappers over todo callees: pin the callee's short path in the fill
  (`{0x11c:ptr[..]:{0x1c:u32{=0}}}`), so only the wrapper's blocks need coverage. Pinned fields
  leave branches untested: say so in a source comment and as "strengthen" in `needs`.
- `ptr`, not `nptr`, where the original dereferences the pointer unconditionally: a null case is
  an invalid original case, and a callee may then leave its output uninitialised (0x004d5740's
  `0x144` -> `0x004d5b70` guid).
- When a callee's return value is compared for equality (`cmp eax, [x]`), pin the nested pointer
  elements it reads so the return lands in a small set and both directions get coverage (lane B).
- Memory comparison includes globals, pointer buffers and live caller stack; private callee
  locals are excluded; stack balance is checked.
- A run is capped at 4M instructions (`; maxinsn=<n>` for a long legitimate loop) and the emu
  gate at 300 s (`; wall=<s>`, up to 3600). An unbounded loop on random inputs needs a layout,
  not a bigger cap. Timeouts are real since 20 Dec (#135): before it Unicorn read the timeout as
  microseconds and every run had about 0.3 s, so a timeout verdict from before then is not evidence.
- Shape gate tips: MSVC folds `global_a - global_b` into a constant, hiding both globals: compute
  it in a `static __declspec(noinline)` helper. Fields far from a global array's base compile to
  absolute addresses that count as extra globals: walk a record pointer (`base + k*stride`).
- Inline arrays take at most 4096 elements: tile a bigger table as adjacent fields. A `work probe`
  or `try` can run past the shell's 120 s: run it in the background and wait for it.
- Every generated original case must be valid; block (90%) and branch (70%) coverage are
  enforced with bounded extra input search; undeclared inputs are checked by varying them.
- **Null-allocation branches** (`call 0x00446a40` or HeapAlloc, then `test eax,eax; je`): the heap
  model never fails unless the spec says `; allocfail=1` (in about half the cases the first
  HeapAlloc of the case returns 0; `allocfail=<n>`: one of the first n). Use the smallest n that
  reaches the branch; a larger n also fails callees' allocations, which the original may not
  survive (invalid cases). `; allocfail=@<k>` fails exactly the k-th HeapAlloc of the case (count
  callees' allocations too, e.g. a base constructor's), all others succeed: use it when n would fail a
  callee first. `; allocfail=<size>#<n>` fails one of the first n HeapAllocs of exactly <size> bytes: use it
  when the path decides how many other allocations come first. If the original faults on a null path anyway (coverage short only there), defer with
  `--needs "coverage waiver: block X, original faults at Y"`: waivers are lead-only (specs/coverage_waivers.tsv).
- **File contents.** A file the function opens holds random bytes unless the spec says
  `; files={<glob>[!]:<content>}` (glob on the base name; `!`: it exists and opening and reading never fail).
  Content: `buf[N]:{off:type,...}`, `text[lo..hi]{tok|tok|...}`, `empty`, or `<name>` of specs/files/<name>.json
  (counts, repeats, choices, keyword tables of the exe, tga images; the top of gp4re/filedata.py lists the parts).
  Only the lead writes specs/files/: put a JSON image in build/scratch/<addr>/ and name it in `--needs`. "Needs file
  contents" alone is no longer a blocker. Examples: 0x004be680, 0x004c78d0, 0x005c27a0.
- **A capacity truncated by a callee** (0x005ac700): a count or capacity argument that a callee
  truncates to a narrower counter needs a bound in the spec (`u32[0..40]`, the callee's own accepted
  bound) even though the full width is valid input: the truncation is what makes large values loop
  forever.
- Later inline fields win on overlap: list explicit per-offset fields AFTER a flat array they
  overlap. Field offsets are not checked against your struct: the pad counts must put each field at
  its exact offset. A fault at a small unmapped address (0xeb) usually means a wrong offset (dv082).
- Records built by the vector-constructor iterator 0x005dbb2e may get a vptr at +0 from the
  constructor (0x0044e6f0 stores 0x005f04e8): without that slot every later field shifts by 4 (dv089).
- Pointer fields can take image string addresses (`u32{=0x0064503c,...}`) so that both found and
  not-found branches run (dv087).
- Remap tables indexed by element keys (map[key] = i, then map[i] as an index): every index in
  [0, mapsize) must appear as a key and stored values stay below mapsize; fixed per-slot keys
  (`{0:i32{=0},8:i32{=1},...}`) do that (dv107).
- Token-stream parsers: script the cursor buffer dword by dword (`u32{=token}` pins, f32 value slots);
  an optional flag token gets `{tok,...,0xffffffff}` so both edges run; reach is scarce, so pin the
  early checks exact (dv132). Keyword tables live in .rdata, not in the packet: ask lane C (dv108).
- `; seed=<n>` fixes the case draws: use it when a small case budget must hold complementary values
  (0x0050b27e: `seed=9` makes cases 0 and 1 draw (0,0) and (1,0xff)). Fixed-work sweeps too slow for
  200 cases get a lead entry in `specs/heavy.json`: ask in `needs`.
- Vector state (first/last/end plus capacity): lead layouts have a `vec` field type
  (`specs/layouts/README.md`). Ask for it; do not pin heap addresses.
- `work try` refuses a byte-identical archived vN.cpp even after an oracle fix: change a comment to
  run the same code again (dv122).
