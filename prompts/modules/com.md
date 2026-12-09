# Module: COM (Direct3D 8, DirectInput 8, DirectSound) and C++ virtual calls

Added when the function makes indirect calls or touches DirectX imports or globals.

- **Direct3D 8.** `#include <gp4/d3d8.h>` declares IDirect3D8, IDirect3DDevice8, textures,
  surfaces, volumes, vertex/index buffers and swap chains with their methods in SDK vtable order:
  write `GP4_D3D_DEVICE->SetRenderState(7, 1)` (device pointer at 0x00b2e808) or
  `tex->LockRect(0, &lr, nullptr, 0)`, never a hand-cast vtable slot. The emulator models every
  method (gp4re/com.py): it logs each call with its arguments and a hash of every input structure
  (the call sequences must be identical), returns seeded HRESULTs (about 1 call in 8 fails: cover
  the error paths), writes seeded outputs, creates consistent child objects and compares lock
  buffers.
- Give COM pointers the fill `com=<Interface>`: the device global is the layout
  `d3ddev_00b2e808` (`globals=layout=d3ddev_00b2e808`); a member is a buffer field
  `{"off": "0x10", "type": "ptr", "size": 16, "fill": "com=IDirect3DTexture8"}` or inline
  `{0x10:ptr[16]:com=IDirect3DTexture8}`; an argument `ptr[16]:com=IDirect3DVertexBuffer8`.
  Identify the interface from slot offsets and argument counts (device: +0x90 Clear, +0x94
  SetTransform, +0xc8 SetRenderState, +0xf4 SetTexture, +0xfc SetTextureStageState, +0x118
  DrawPrimitive, +0x14c SetStreamSource; vertex buffer: +0x2c Lock, +0x30 Unlock).
  QueryInterface, GetPrivateData, GetContainer, GetInfo and patches end a case external.
- If the original ignores an HRESULT and would crash when the call fails, add `; comfail=off`
  (or `comfail=off:IDirect3DDevice8::CreateVertexBuffer` for one method). Never when the
  original checks the result: its error path must be covered.
- The vertex-buffer model hands out 32- or 64-byte buffers: a larger Lock fails even with
  `comfail=off` (0x005da4d0 is deferred on this); keep sub-object state on the small path
  (`0x44:u32{=1,2}`).
- **DirectInput 8 and DirectSound** (gp4re/com_dx.py; `<gp4/dinput8.h>`, `<gp4/dsound.h>`; fills
  `com=IDirectInput8A`, `com=IDirectInputDevice8A`, `com=IDirectInputEffect`, `com=IDirectSound8`,
  `com=IDirectSoundBuffer` (or `...Buffer8`), `com=IDirectSound3DBuffer`,
  `com=IDirectSound3DListener`, `com=IDirectSoundNotify`): device +0x1c Acquire, +0x20 Unacquire,
  +0x24 GetDeviceState, +0x28 GetDeviceData, +0x2c SetDataFormat, +0x34 SetCooperativeLevel,
  +0x48 CreateEffect, +0x64 Poll; effect +0x18 SetParameters, +0x1c Start, +0x20 Stop; sound
  buffer +0x2c Lock (two parts), +0x30 Play, +0x3c SetVolume, +0x40 SetPan, +0x44 SetFrequency,
  +0x48 Stop, +0x4c Unlock. QueryInterface works for the DirectSound/DirectInput IIDs.
  DirectInput8Create and DirectSoundCreate8 are modelled. Enumerations (callbacks) end a case
  external. Other COM (DirectPlay, DirectMusic, IKsPropertySet) is NOT modelled: defer with
  `--needs "COM model for <interface>"`. COM fills can fault on non-COM slots: use a stub there.
- **C++ virtual calls on GP4 objects** (`mov eax,[ecx]; call [eax+N]` with a GP4 vtable in
  .rdata) are not COM: give the vptr the real GP4 vtable address (the constructor's
  `mov [ecx], 0x5f....`), e.g. `{0:u32{=0x005f0d14}}`, so the original's own method runs.
  Prefer real vtables to stubs.
- When a test vtable stub is unavoidable, its arity must match the slot's `ret n` (count the
  pushes before the call), or the stack comes back unbalanced and the original "faults at the
  vtable block's own address". Accepted stubs: `0x005a82a0` (`ret 8`, returns 1), `0x0046b3c0`
  (`ret 4`), `0x005cb680` (no arguments), `0x005a8350` (`ret 0xc`), `0x005a82b0` (`ret 4`,
  returns 1), `0x005a8270` (`ret 4`, returns 0). A call through `0x0046b3c0` leaves AF/PF
  depending on the stack address: a `thiscall -> void` version passes where regs fails. Stub
  slots that leave eax untouched make the return value the vptr.
