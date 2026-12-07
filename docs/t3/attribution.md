# T3 groundwork: which tool built which region, and MASM vs inline `__asm`

Laptop side, 2026-12-07 (session 2). Read-only; the counts come from the ledger's `functions` table
and the first six instructions of each non-excluded function (capstone over GP4.exe). Nothing in
R1-R6 was changed.

## Evidence per region and pipeline track

| Region / track | functions | `ebp` frame | `sub esp,N` in first 6 | `[esp+N]` read in first 6 | `pushad`/`pushfd` in first 6 |
|---|---|---|---|---|---|
| R1 asm | 1,077 | 0 | 2 | 0 | 145 |
| R1 c | 817 | 0 | 3 | 0 | 222 |
| R2 asm | 67 | 1 | 8 | 13 | 28 |
| R2 c | 1,911 | 19 | 536 | 813 | 25 |
| R3 asm | 889 | 0 | 0 | 0 | 222 |
| R3 c | 2,410 | 34 | 1 | 4 | 724 |
| R5 c | 1,345 | 1 | 133 | 648 | 0 |

(The pipeline's "c track" means a standard calling convention, not the source language.)

## Readings

1. **R1 and R3 are hand-written assembly, assembled as whole routines: MASM objects or
   `__declspec(naked)`, not inline `__asm` inside compiled C.**
   - VC6 forces an `ebp` frame (`push ebp; mov ebp, esp`) on any function containing an
     `__asm` block, unless the function is naked. R1 has 0 frames in 1,894 functions; R3 has
     34 in 3,299.
   - VC6's frame-pointer-omitted C reads its arguments as `[esp+N]` early, and allocates
     locals with `sub esp, N`. R2's and R5's C++ do both, in 30-50% of functions. R1 and R3
     almost never do (0-4 functions).
   - `pushad`/`pushfd` near the entry is in 1,313 R1/R3 functions. VC6 never emits these.

   The Rich header lists only 40 MASM objects (39 MASM 6.13 build 7299, 1 MASM 6.14 build 8444).
   So about 5,200 routines would sit in a few dozen large `.asm` files, matching Crammond's
   assembler-first style (GP2/GP3 heritage). The T3 path for R1/R3 is MASM 6.13 source with an
   assembled-bytes comparison, not C. Next check: look for naked C++ functions, i.e. R1/R3
   routines called through C++ name-decorated thunks or vtables (none seen so far: R1 has 13
   thiscall-style functions, R3 21).

2. **R2 and R5 are VC6 C++ with frame-pointer omission (`/O2`-like) and 16-byte function
   alignment with `0x90` filler** (docs/t3/objects.md). In the Rich header these can only be the
   Utc12 C++ objects: build 8966 (VC6 SP5, 56 objects) and 9044 (Utc12_2 C++ = SP5 + Processor
   Pack, 193 objects). Both are the SP5 code generator. The Processor Pack adds SSE/3DNow
   intrinsics and `/arch`-style output, which the game never uses (no MMX/SSE outside R4). So
   codegen can't tell 8966 objects from 9044 objects. The split may be by build date (files
   rebuilt after the Processor Pack was installed), not by part of the game.

3. **The VC6 C entries (Utc12_C 8047, 175 objects) are most likely the C runtime.** VC6's
   `libcmt.lib` was built by Microsoft with an earlier internal compiler. R6 holds the CRT
   (433 `ebp` frames, `0xCC` filler between small objects). No game region looks like VC6 C:
   R3's "C" is assembly (point 1), and R2/R5 are C++. The lone 8168 (VC6 RTM) and 8569 C++
   objects are probably library or SDK objects. Pinning them down needs the import-library
   and section-contribution order (open).

4. **R4 differs from the game in every metric** (GNU/Intel-style multi-byte nops, MMX/SSE in 149
   functions, 443 `ebp` frames). This fits the Utc13 9178 entries (pre-release VC7, 85 objects)
   for the DirectX 8.x SDK's static D3DX, and supports excluding R4 as library code.

## Open

- Count the R1/R3 MASM objects: the boundary map has nothing to work with in R1 (no filler,
  no literals). Candidates are changes in data-reference clusters (each MASM file's `.data` is
  contiguous), as R5's literal order showed for C++.
- ~~The 34 R3 functions with an `ebp` frame~~ (done, session 2): they are **MASM `PROC`s with
  parameters**, which MASM assembles with `push ebp; mov ebp, esp` ... `leave; ret n`:
  - 0x51c214 is exactly `push ebp; mov ebp, esp; leave; ret 4`, an empty one-argument PROC that
    no compiler emits.
  - 11 of the 34 follow the frame with `pushad` (0x5105ad, 0x5105ec, 0x510700, 0x510711,
    0x510abf, 0x510b48, 0x510b64, 0x5374d0, 0x541da3, 0x546690, 0x5466af). Others save scratch
    registers by hand (`push eax; push ebx; push edx`, 0x546293), which VC6 does not do for
    eax/edx.
  - Only one allocates locals (0x55ebbd, `sub esp, 0x10`).

  This strengthens reading 1: R3's frames are MASM's, not the C compiler's.
