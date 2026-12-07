# T3 groundwork: object boundaries in `.text`

Laptop side, 2026-12-07. Read-only study of `GP4.exe` for a future byte-matching (T3)
decompilation. Tool: `tools/t3/objects.py` (reads GP4.exe and the ledger read-only; writes a JSON
report with `--json`). Nothing here changes R1-R6 or the ledger.

## Method

The VC6 linker places each object's code contiguously, in link order, and lays out each
object's data contributions in the same order. Three signals mark where one object's code ends
and the next object's begins:

1. **Filler between functions.** Each gap is measured backwards from the next start, because the
   analysis' `end_addr` is inflated where a function absorbed a far tail. The gap is the longest
   filler suffix (32 bytes at most) of the bytes before the next start, classified as `0xCC`,
   `0x90`, zero (two bytes or more), Microsoft multi-byte nops (`8d 49 00`, `8d a4 24 ...`,
   `8b ff`) or GNU/Intel ones (`8d 76 00`, `8d 74 26 00`, `8d bc 27 ...`).
2. **Start alignment.** Runs of 16-byte-aligned starts against unaligned ones.
3. **Literal order.** For each function, the lowest string literal it references. Literals are
   object-local, so within one object this address climbs with the code address. A drop marks
   a boundary, or a reference into another object's literals, which is weaker evidence.

## Findings (first pass)

Gap filler per region (gaps between consecutive starts):

| Region | none | 0x90 | 0xCC | zero | MS nops | GNU nops |
|---|---|---|---|---|---|---|
| R1 asm core | 1,895 | 1 | 0 | 0 | 0 | 0 |
| R2 renderer C++ | 1,845 | 786 | 17 | 19 | 0 | 0 |
| R3 legacy C | 3,592 | 1 | 9 | 22 | 8 | 0 |
| R4 libraries | 1,062 | 5 | 4 | 26 | 17 | 23 |
| R5 mixed C++ | 1,138 | 695 | 9 | 9 | 0 | 0 |
| R6 CRT | 1,383 | 0 | 189 | 19 | 2 | 0 |

Start alignment (16-aligned / 4-aligned / other): R1 130/364/1,399; R2 1,887/130/525;
R3 227/633/2,552; R5 1,340/94/308.

Other per-region facts (from the `functions` table):

| Region | functions | MMX | SSE | ebp frame | thiscall | asm-like |
|---|---|---|---|---|---|---|
| R1 | 1,897 | 0 | 0 | 0 | 13 | 1,080 |
| R2 | 2,667 | 0 | 1 | 20 | 1,055 | 394 |
| R3 | 3,632 | 0 | 0 | 116 | 21 | 1,047 |
| R4 | 1,137 | 96 | 53 | 443 | 342 | 176 |
| R5 | 1,851 | 0 | 0 | 2 | 1,087 | 214 |
| R6 | 1,593 | 0 | 0 | 433 | 21 | 318 |

What this suggests (hypotheses, each with its evidence):

- **R2 and R5 come from the same compiler and flags.** Both are 16-byte aligned with `0x90`
  filler only, almost never use an `ebp` frame (frame-pointer omission, `/O2`-like), and are
  thiscall-heavy. None of their filler is multi-byte nops, so `0x90` is the compiler's own
  alignment filler and does not by itself separate objects. The Rich header's C++ entries
  (VC6 8966 x56, Processor Pack 9044 x193) are the candidates; the code gives no
  Processor-Pack-only instruction to tell them apart (no MMX/SSE outside R4).
- **`0xCC` filler in R2/R5 sits after compiler-generated this-adjustor thunks** (`sub/add ecx, n;
  jmp`, 8 bytes, then 8 bytes of `0xCC` to the next 16-byte start: 0x4ca1f0, 0x4caae0, ...,
  0x5ab4b0, 0x5ab650, 0x5ab7a0, 0x5ac530, 0x5b2b60). Adjustor thunks are always COMDATs, so
  `0xCC` marks a COMDAT/contribution edge padded by the linker. In R6 (CRT, many small objects)
  `0xCC` is the dominant filler: 189 gaps, about one per CRT object.
- **R1 is unaligned and unpadded throughout** (1,895 of 1,896 gaps empty, no `ebp` frames), as
  hand-written assembly would be. With only 40 MASM objects in the Rich header, R1 would be a
  few large MASM objects, or C files with `__asm` bodies compiled without function alignment.
  The filler can't decide between those; see "Open questions".
- **R3 is unaligned C with an asm mix** and some `ebp` frames: an older or differently flagged
  compiler than R2/R5 (VC6 C 8047 is the candidate).
- **R4's GNU/Intel-style nops** (23 gaps) back the region's library identification: D3DX's
  CPU-specific pipeline was not built with the game's compiler.
- **Data order follows code order** in R5: string literals at 0x9ece3c-0x9edc0c climb with code
  address from 0x5a9dd0 to 0x5da600, in 28 monotonic runs over 99 literal-using functions. Each
  run is one or more objects; each drop (11 in R5, 57 in R2, 25 in R3) is a boundary candidate.

Boundary candidates in this pass: 228 `0xCC`, 95 zero-filler, 96 literal-order, 2 nop-family
switches (full list in the `--json` report).

## Open questions

- Which filler does VC6's linker use between ordinary `.text` contributions? If it is `0x90`
  (like the compiler), most R2/R5 object edges are invisible in the filler and only the
  literal order and string pools find them. A small test link with VC6 would settle it (needs
  the owner's toolchain).
- R1 MASM vs `__asm`: next steps are whether R1 routines share a C-compiler prologue/epilogue
  idiom (an `__asm` block in a C function still gets the compiler's frame code when it uses
  locals), and whether the R1/R3 asm-track code calls through the C calling conventions at its
  edges.
- Map the 228 + 95 + 96 candidates to an object count per region and compare it with the Rich
  header's object counts (C 175, C++ 263 across builds, MASM 40).

## Session 2: vtable cross-check (`tools/t3/boundaries.py`)

68 vtables (runs of 2+ `.rdata` dwords pointing at function starts). Each vtable's **own**
methods (those in no other vtable) give the code span of its class. In R5 these 11 spans
ascend in the same order as their vtables in `.rdata`, so vtable order follows link order too:

| vtable | own-method span | bytes |
|---|---|---|
| 0x5f9a04 | 0x5a7370-0x5a9d50 | 10,720 |
| 0x5f9c00 | 0x5aa470-0x5ac720 | 8,880 |
| 0x5f9c80 (DirectSound engine) | 0x5ac880-0x5ae9b0 | 8,496 |
| 0x5f9e28 (mixer) | 0x5aec10-0x5b44a0 | 22,672 |
| 0x5fa138 | 0x5bd450-0x5c0100 | 11,440 |
| 0x5fa228 | 0x5c4f90-0x5c7830 | 10,400 |
| 0x5fa2f8 | 0x5c91e0-0x5cbe60 | 11,392 |
| 0x5fa6b0 | 0x5ce180-0x5ced80 | 3,072 |
| 0x5fa754 | 0x5d2220-0x5d2630 | 1,040 |
| 0x5fa7d4 | 0x5d2960-0x5d5570 | 11,280 |
| 0x5fa958 | 0x5d5960-0x5d9260 | 14,592 |

Each span is roughly one class's object, so R5's object edges lie in the gaps between spans.
Checked against this, R5's earlier candidates hold up poorly:

- `0xCC` gaps after adjustor thunks (0x5ab4c0, 0x5ab660, 0x5ab7b0, 0x5ac540, 0x5b2b70) fall
  **inside** class spans. They mark the COMDAT thunks' own padding, not object edges.
- 7 of 11 literal-order drops fall inside a span, 6 of them inside the mixer class
  (0x5afd40-0x5b05f0). One object can use several literal pools, so literal order only works
  between large clusters.
- 7 of 9 zero-filler candidates fall inside spans (most are jump-table or data tails).

In R2, by contrast, 53 of 57 literal candidates are consistent with the vtable spans. Inheritance
blurs spans (shared default handlers like 0x5ae990 appear in 6 vtables), so a span can also hold
inline methods of other classes; treat each span as a lower bound on its object.
