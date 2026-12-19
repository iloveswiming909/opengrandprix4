# Module: C++ objects (thiscall methods, constructors, destructors)

Added for thiscall functions and for functions in the C++ regions (R2, R5).

- Constructors and other `return this` methods return `this` in eax: declare `-> u32` (or
  `-> i32`) and `return self` (`-> ptr` is not a valid return type).
- Scalar/vector deleting destructors hold the inlined destructor body: GP4's own cleanup,
  reconstruct them. Typical shape: stamp the vptr (or call the destructor body), then
  `if (flags & 1) HeapFree(GetProcessHeap(), 0, self)`, return self. Spec
  `thiscall(ptr[N]:bytes, i32) -> i32`. Over todo bodies, stub-vtable specs pass, e.g. object
  pointer `nptr[0x10]:{0:ptr[0x40]:{0:u32{=0x0046b3c0}}}`.
- Destructors with SEH prologues pass as plain `void` thiscall.
- A constructor/destructor that ends `jmp <base body>` calls the base body
  (`gp4::thiscall_<0x004d4990, int>(self)`); never inline it.
- Static-initialiser wrappers (`ctor; atexit(dtor)` for a global object, like 0x493920) are GP4
  code: reconstruct them.
- Excluded adjustor thunks (`add ecx,n; jmp X`) are still called by address, through
  `gp4::call_regs` (or `gp4::thiscall_` on the thunk's address).
- Tail jumps to accepted starts are `gp4::thiscall_<addr, R>(...)` (or `call_regs` when the target
  is a regs routine). A tail jump whose only caller ignores eax/flags: a plain `thiscall -> i32`
  with a `__fastcall` function pointer for a vtable slot passes where a regs version fails on
  flags. Jumps through vtable slot +8 (`mov eax,[ecx]; jmp [eax+8]`): give each record's vptr a
  table whose slot +8 is a matching stub.
- A loop calling the deleting destructor through the vptr (`[vtbl+8]`, argument 1): give each
  element the real vtable (`{0:u32{=0x005f0d14}}`) so the original's method runs.
- Class layouts the laptop proposed are in `include/gp4/types/proposed/` (SlotTable,
  VoiceSlotTable, FontManager, ResourceCache, CAAudioDriverDX8EAX, CarDynamicData, TrackSector):
  read them for field meanings; use only what the disassembly confirms.
- Shape gate, globals: the original loads an IAT slot once into a register (HeapFree,
  GetProcessHeap): cache it in a local (`const HeapFree_t heapFree = GP4_IAT(...)`). A table used
  only through `lea`: return its `GP4_ARRAY` base from a `static __declspec(noinline)` helper.
  `GP4_IAT` takes a typedef'd function type (an inline one splits on its commas).
