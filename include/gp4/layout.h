#pragma once
// layout.h - annotations that turn a type header into an emulator input layout (plan C1, phase 2).
//
// gp4re/layout_gen.py reads include/gp4/types/*.h and writes specs/layouts/<name>.json, so one
// header gives both the readable struct and the emulator's input domain. Nothing here generates
// code; the annotations are comments and no-op macros.
//
//   // gp4 layout: <name>                 starts a layout (the JSON file name)
//   // gp4 evidence: <text>               why the domains are valid (layout "_evidence")
//   // gp4 top: fill="f32"                any other top-level key, key=<json>
//   struct CarState {                     // gp4 size: 0x200   (a pointer-buffer layout)
//       /* +0x0000 */ double heading;     // gp4: lo=-3.15 hi=3.15
//       /* +0x0010 */ int32_t gear;       // gp4: lo=0 hi=7
//       /* +0x0014 */ Wheel* wheels;      // gp4: size=64 fill="f32" nullable=true
//       /* +0x0018 */ uint32_t vtbl;      // gp4: vtable=0x5f0444   (a real GP4 vtable)
//       // gp4 field: off=32 type="u32" count=4 stride=16   (a field no member expresses)
//   };
//   GP4_LAYOUT_GLOBAL(uint32_t, 0x00833f7c); // gp4: lo=0 hi=4      (a globals layout entry)
//
// A member's offset comes from its /* +0x.. */ comment, else from the natural layout of the
// members before it. Arrays give count and stride. Field options are the layout options of
// specs/layouts/README.md (lo, hi, values, nullable, bias, count, stride, points_into, ...).
#include <stdint.h>

typedef void* gp4_self_t;                  // layout type "self": a pointer to the buffer itself

#define GP4_LAYOUT_GLOBAL(type, addr) static_assert(sizeof(type) > 0, "layout annotation")
