#include <gp4/gp4.h>

#define DAT_00a58b20 GP4_GLOBAL(uint32_t, 0x00a58b20)

// Releases one pool id through 0x00451220 (handle table in ecx, id on the stack).
static void ReleaseId(void* handles, int32_t id) {
    gp4::Regs c = {};
    c.ecx = reinterpret_cast<uint32_t>(handles);
    c.eax = static_cast<uint32_t>(id);
    const uint32_t args[1] = {static_cast<uint32_t>(id)};
    gp4::call_regs_stdcall(0x00451220, c, args);
}

// The six ids at +0xc. The original keeps the loop count in its own argument slot (6 down to 0),
// so the counter lives in `counter` (that slot).
static __declspec(noinline) void ReleaseSixIds(int32_t* ids, void* handles, int32_t* counter) {
    int32_t* const defaults = &GP4_ARRAY(int32_t, 0x00a58ad4)[0];
    int32_t* slot = ids + 3;
    *counter = 6;
    do {
        const int32_t id = *slot;
        if (id != -1 && (ids == defaults || id != slot[defaults - ids])) {
            ReleaseId(handles, id);
            *slot = -1;
        }
        ++slot;
        *counter = *counter - 1;
    } while (*counter != 0);
}

// Releases the pool ids held in a 10-dword id block (+0 / +4 / +8 and six more at +0xc), resetting each
// released slot to -1. The block at 0x00a58ad4 holds the default ids: a slot is kept when it equals the
// matching default id, unless the block is the default block itself. Does nothing without the pool at
// 0x00a58b20 (its +4 is the handle table passed to the release routine 0x00451220).
// FUNCTION: GP4 0x004a1d70
void __cdecl FUN_004a1d70(int32_t* ids) {
    int32_t* const defaults = &GP4_ARRAY(int32_t, 0x00a58ad4)[0];
    if (DAT_00a58b20 == 0) {
        return;
    }
    int32_t* const block = ids;
    void* const handles = *reinterpret_cast<void**>(DAT_00a58b20 + 4);
    if (block[2] != -1) {
        ReleaseId(handles, block[2]);
        block[2] = -1;
    }
    if (block[0] != -1 && (block == defaults || block[0] != defaults[0])) {
        ReleaseId(handles, block[0]);
        block[0] = -1;
    }
    ReleaseSixIds(block, handles, reinterpret_cast<int32_t*>(&ids));
    if (block[1] != -1 && (block == defaults || block[1] != defaults[1])) {
        ReleaseId(handles, block[1]);
        block[1] = -1;
    }
}
GP4_IMPL(0x004a1d70, FUN_004a1d70, "cdecl(ptr[0x40]:i32{=-1,0,1}) -> void; globals=fuzz:i32; gfields={0x00a58ad4*10/4:i32{=-1,0,1}, 0x00a58b20:ptr[0x10]:{4:ptr[0x40]:{0x24:ptr[0xa0]:{0*2/0x4c:u32{=0,1,2}, 4*2/0x4c:nptr[0x10]:bytes, 0x38*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x40*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x44*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}}}}}")
