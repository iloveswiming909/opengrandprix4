#include <gp4/gp4.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004bceb0
// Constructor of the TV manager object: builds the base object (0x004bd730), forwards the two
// arguments to the TV initialiser (0x004bd7e0), clears the counters and selects, fills the 16
// entries at 0x1b48 (stride 0x18) and the two 22-slot parallel tables at 0x1d88 / 0x1e90, marks
// the object enabled, copies the bridge variables and returns this.
int __fastcall CTVManager_Ctor(uint8_t* self, void* /*edx*/, int arg1, int arg2) {
    gp4::thiscall_<0x004bd730, uint32_t>(self);
    gp4::thiscall_<0x004bd7e0, int>(self, arg1, arg2);

    GP4_GLOBAL(uint32_t, 0x00a67864) = 0;
    GP4_FIELD(uint32_t, self, 0x1cc8) = 0;
    GP4_FIELD(uint32_t, self, 0x1cc4) = 0;
    GP4_FIELD(uint32_t, self, 0x1cc0) = 0x11;
    GP4_FIELD(uint32_t, self, 0x1ccc) = 0;
    GP4_FIELD(uint32_t, self, 0x1cd0) = 0xffff;
    GP4_FIELD(uint32_t, self, 0x1ee8) = 0;
    GP4_FIELD(uint32_t, self, 0x1ef0) = 0;

    for (int i = 0; i < 0x10; ++i) {
        GP4_FIELD(uint32_t, self, 0x1b48 + i * 0x18) = 0x10;
    }
    for (int i = 0; i < 0x16; ++i) {
        GP4_FIELD(uint32_t, self, 0x1e38 + i * 4) = 0x10;
        GP4_FIELD(uint32_t, self, 0x1e90 + i * 4) = 0x10;
        GP4_FIELD(uint32_t, self, 0x1cd8 + i * 8) = 0;
        GP4_FIELD(uint32_t, self, 0x1cdc + i * 8) = 0;
        GP4_FIELD(uint32_t, self, 0x1d88 + i * 8) = 0;
        GP4_FIELD(uint32_t, self, 0x1d8c + i * 8) = 0;
    }

    GP4_FIELD(uint8_t, self, 0x1eec) = 1;
    GP4_FIELD(uint8_t, self, 0x1ef4) = 0;

    gp4::Regs state = {};
    state.eflags = 0x202;
    state.st_in = 0;
    state.st_out = 0;
    gp4::call_regs(0x0051bf6d, state);

    GP4_FIELD(uint32_t, self, 0x1ef8) = GP4_GLOBAL(uint32_t, 0x00a69878);
    GP4_FIELD(uint32_t, self, 0x1efc) = GP4_GLOBAL(uint32_t, 0x00a6987c);
    GP4_FIELD(uint32_t, self, 0x1f00) = GP4_GLOBAL(uint32_t, 0x00a69880);
    return static_cast<int>(reinterpret_cast<uintptr_t>(self));
}
GP4_IMPL(0x004bceb0, CTVManager_Ctor, "thiscall(ptr[0x2100]:bytes, ptr[0x100]:{4:ptr[0x1000]:{0xb98:u32{=0xffffffff}, 4:ptr[0x20]:{8:ptr[16]:com=IDirect3DDevice8}}}, ptr[0x40]:{0x10:u32{=0}}) -> i32; emu=skip:win32 GetFullPathNameA")

