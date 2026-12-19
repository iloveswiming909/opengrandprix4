// Class_005f0f64: shared type, adopted 2026-12-19 by the desktop (laptop sessions 32-36 re-adoption) from the laptop's proposal include/gp4/types/proposed/Class_005f0f64.h.
// Compiled with MSVC 19.44 (x86); checked against today's accepted code by tools/check_types.py; field status per member as the proposal's evidence recorded it
// (include/gp4/types/ADOPTED.md adds the desktop's check per field). Changes go through the lead (AGENTS.md rule 5).
// Function states (accepted, todo, ...): state per progress/ledger.txt (tools/laptop_freshness.py). Extents,
// callers, allocation sites and vtable slots: frozen ledger, 2026-12-08. Written by hand (laptop session 33).
// Derived from GPAudio (size 0x270, GPAudio.h): its constructor runs 0x004d6460 first, then stores its
// own vtable at +0x0; its destructor body (the excluded stub 0x004d8830) runs 0x004d6620 last.
// The object the game actually instantiates: F1AudioDataReceiver's constructor is 0x004cac70 (ledger state todo),
// not a method of this class; it allocates it with 0x274 at its own +0x4 and forwards its own argument to +0x270. This is the "GP4
// sound manager ('GPAudio', 0x274 bytes)" of specs/layouts/gpaudio_004d77a0.json.
//   constructor          0x004d87e0 accepted (ret 4): runs 0x004d6460; +0x270 = the argument
//   destructor body      0x004d8830 (excluded: a compiler stub) stores 0x005f0f64, calls 0x004d6620
//   deleting destructor  0x004d8800 accepted (slot 0): the body + HeapFree on bit 0
//   virtual              0x004d77e0 deferred (slot 1, shared with the base)
//   virtual              0x004d8840 deferred (slot 2): per specs/layouts/gpaudio_004d77a0.json it sets
//                        +0x234 to the sound-system object built by 0x005b18c0, or clears it when the
//                        init fails (the base's slot 2 0x004d6cb0 does not)
//   virtual              0x004d8930 accepted (slot 3): the empty routine 0x005ae990, then the base's
//                        slot 3 0x004d77a0
// Name: none (no string; AGENTS.md rule 8); the base is `GPAudio`. Evidence:
// tools/laptop_class_scan.py V0x005f0f64 --vtable 0x005f0f64 (build/types/classes/) plus the
// constructor's disassembly.
//
// Size 0x274: `push 0x274` at 0x004caca7 in 0x004cac70 before `call 0x004d87e0`.
//
// VTABLE: GP4 0x005f0f64 (4 slots). 0 0x004d8800 (accepted, scalar deleting destructor); 1 0x004d77e0
// (deferred, shared); 2 0x004d8840 (deferred); 3 0x004d8930 (accepted).
// SIZE 0x274
#ifndef GP4_TYPES_CLASS_005F0F64_H
#define GP4_TYPES_CLASS_005F0F64_H

#include <stddef.h>
#include <stdint.h>

#include "GPAudio.h"

#pragma pack(push, 1)
struct Class_005f0f64 : GPAudio {
    uint32_t arg_270;       // 0x270 confirmed: 0x004d87e0 (w) | the constructor's argument, forwarded from F1AudioDataReceiver's constructor
};
#pragma pack(pop)

static_assert(offsetof(Class_005f0f64, arg_270) == 0x270, "Class_005f0f64::arg_270");
static_assert(sizeof(Class_005f0f64) == 0x274, "sizeof Class_005f0f64");

#endif  // GP4_TYPES_CLASS_005F0F64_H
