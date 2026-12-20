# Lane C batch 9 (2026-12-20) — `0x005d42c0` cursor correction verified; `0x005c7b30` CRT bytes classified

Worktree `ogp4-devinc`, branch `devin/lanec-cursorfix-09`, based on current `origin/main` `aee7cd5` (the merge of
#143). Lane C scope only: this note. No ledger command touched the live ledger; probing and the full try
used the scratch ledger home (`build/scratch/verifyhome`). No accepted source under `src/` was edited.
Scratch artifacts under `build/scratch/005d42c0/` are evidence, not PR content.

## For the lead

1. Apply the exact `0x005d42c0` replacement source in section 2 and re-verify it as a no-model batch.
   On current `origin/main` it passes the full gates in scratch: lint pass, build pass, shape pass tier A
   (`globals_jaccard=1.0`), emu pass, **200/200 valid cases, zero invalid**, full 3/3 block and 2/2 branch
   coverage, `ni_checked=6`, `fs_ok`, and no warnings or unvaried inputs. The CRT critical-section imports
   are modelled, so the old `emu=skip:win32 EnterCriticalSection+LeaveCriticalSection` is gone; this should
   move the function from accepted-runtime to accepted when committed.
2. This is a real correction to an accepted reconstruction, not just a stronger spec. The accepted body never
   advances the cursor: a nonzero first byte makes it write the same byte forever. The original increments
   `esi` each iteration (`dec esi` before the loop, `inc esi` inside it) and replaces only `al` with the byte
   at the advanced cursor. The corrected body preserves that low-byte merge.
3. `crt_stream_table_nul_00b476f8` / `crt_filex_nul` are still only stream-memory input domains. Their NUL
   bytes do **not** terminate this loop; the object string pointed to by `this+0x2bc` does. No layout edit is
   needed for this batch.
4. C7 (`0x005c7b30`, the eight unvaried bytes at `0x00b477b0+8`) is resolved as **CRT runtime state, neither
   image constant nor independent input**. `0xb477b0/b4` are the CRT `start_tics` written by `__inittime`
   (`0x005dec91`, an oracle `init_call`). During init the modelled `GetSystemTimeAsFileTime` is frozen at
   `FT_BASE=0x01c208ff45c4c000`, so the oracle always stores low/high `0x45c4c000`/`0x01c208ff`; per case the
   wall clock advances and `clock()` (`0x005dec4e`) subtracts those start tics. Please put these eight bytes
   on the item-34 runtime-state list rather than in `constants.json` or a layout. Details in section 4.

## 1. Why `0x005d42c0` needed correction

The original loop is:

```text
mov esi, [esi+0x2bc]
dec esi
loop:
  inc esi
  push handle/1/1/esi
  call 0x005c2910
  mov al, [esi]
  add esp, 0x10
  test al, al
  jne loop
ret 4
```

So each iteration writes through the advanced cursor and the return value is the callee's `eax` with only
its low byte replaced by the cursor byte. The accepted C++ called the writer with the same unincremented `p`
forever and returned the byte with `*p`, also unincremented. Lane A exposed this on 2026-12-19 with a cursor
string whose first byte is nonzero and second byte is NUL; this batch re-verifies the same correction on the
current gate/codebase.

The stream layout remains useful because `0x005ce320` serialises roughly 149 bytes into a CRT buffered
stream before this loop. It must keep the stream buffer, count, flags and lock storage coherent. The loop's
terminator is independent input: the object field at `+0x2bc` points to a short NUL-terminated byte string.

## 2. Replacement source for the lead

The verified scratch candidate is `build/scratch/005d42c0/v2.cpp`; it is a whitespace-only rerun of
`v1.cpp` after the #143 fast-forward and compiles to the same `code_sha`. The full replacement source is:

```cpp
#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005d42c0 { uint8_t Unknown00[0x2bc]; const uint8_t* Cursor2bc; };
#pragma pack(pop)

// Runs 0x005ce320(handle) on the object, then calls 0x005c2910(p, 1, 1, handle) on the pointer at +0x2bc until the
// byte it points to is zero. Returns the callee's eax with its low byte replaced by that byte.
// FUNCTION: GP4 0x005d42c0
int32_t __fastcall FUN_005d42c0(Unknown_005d42c0* self, void* /*edx*/, int32_t handle) {
    gp4::thiscall_<0x005ce320, void>(self, handle);
    const uint8_t* p = self->Cursor2bc;
    int32_t result;
    uint8_t ch;
    do {
        result = gp4::cdecl_<0x005c2910, int32_t>((int32_t)p, 1, 1, handle);
        ch = *p++;
        result = (int32_t)(((uint32_t)result & 0xffffff00u) | ch);
    } while (ch != 0);
    return result;
}
GP4_IMPL(0x005d42c0, FUN_005d42c0, "thiscall(ptr[0x300]:{0x2bc:ptr[0x20]:{0:u8[1..255],1:u8{=0}}}, i32[0..7]) -> i32; globals=layout=crt_stream_table_nul_00b476f8")
```

The C++ post-increment is observably the original sequence even though the original increments before the
call: the initial `dec` means the first call uses the unadvanced cursor, and each later call uses the next
byte. The pointer increment itself is local; the callee-visible argument sequence is identical.

## 3. Validation

Original-only probe (`build/scratch/005d42c0/probe-lanec09.json`):

```text
200/200 valid, 0 invalid
coverage 3/3 blocks and 2/2 branch directions
warnings: none
unvaried inputs: none
```

Full differential try on current `origin/main` (`build/scratch/005d42c0/try-lanec09-current.json`,
source archived as `v2.cpp`):

```text
overall pass
lint pass, build pass, shape pass tier A (globals_jaccard 1.0)
emu pass: 200/200 valid cases, 0 invalid, ni_checked 6, fs_ok true
coverage 3/3 blocks and 2/2 branch directions
warnings: none
unvaried inputs: none
import models: 8000 EnterCriticalSection, 8000 LeaveCriticalSection
code_sha add844d54c1ac8b8
```

The high critical-section counts are expected: every generated case writes the serialisation prologue plus
the cursor bytes one byte at a time, and each CRT write enters and leaves the stream lock. They are modelled
imports, not skips.

## 4. C7: the eight `0x00b477b0` bytes are coherent CRT clock state

`0x005c7b30` calls `0x005c0260` twice. That helper calls excluded CRT `clock()` (`0x005dec4e`) and scales the
result. `clock()` subtracts the two dwords at `0xb477b0/b4` from the current FILETIME-derived value and
divides the elapsed 100 ns units by 10,000.

`0xb477b0/b4` are not read-only data: `__inittime` (`0x005dec91`) writes them. They are also not meaningless
noise bytes that a layout should vary independently. They are the CRT start time, and coherence with
`GetSystemTimeAsFileTime` is the whole point of the wall-clock model:

- `config/project.toml` runs `0x005dec91` as one of the oracle `init_calls`;
- `gp4re/stubs.py` freezes `GetSystemTimeAsFileTime` at `FT_BASE=0x01c208ff45c4c000` during init;
- therefore `start_tics` is deterministically low `0x45c4c000`, high `0x01c208ff` after init;
- per case the wall clock starts at the modelled `wall_ms` and advances, so `clock()` measures elapsed case
  time exactly as the CRT intends.

Consequently the eight bytes appearing “unvaried” in a deep-callee warning are correct runtime initialisation,
not a weak input domain and not constant image bytes. They belong in the item-34 runtime-state suppression
list with the init evidence above. Adding them to `constants.json` would contradict the direct write in
`0x005dec91`; varying them in a layout would manufacture an incoherent CRT clock.

## Next

1. Continue item 29 with the driver-report strengthen lines that are true layouts rather than CRT/runtime
   state; the shared `0x009ee120`/`0x00b47c40` bytes look like item-34 runtime state, so do not layout them
   blindly.
2. After that, item 19a's `Class_005f04b8` layout and item 24/25 strengthen rows are the next concrete spec
   work.
3. Keep `0x00536096` out of the lane C strengthen queue until the lead/lane A resolves the hidden-input
   timeout evidence in batch 7.
