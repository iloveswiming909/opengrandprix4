#include <gp4/gp4.h>

// 'Load or Add a Lap': file dialog, open, size check against the workspace, read, mark selected + loaded (90h),
// store as a new lap; messages for loaded / no room / file not found (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x0054232c
void __cdecl DatalogMenu_LoadLapFromFile(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    gp4::stdcall_<0x00503530, void>(0);
    if (GP4_GLOBAL(uint32_t, 0x00830bac) == 0x28u) goto noRoom;
    c.esi = 0x008314dfu;
    GP4_GLOBAL(uint32_t, 0x00831513) = 0x353;
    GP4_GLOBAL(uint8_t, 0x00831530) = 0;
    GP4_GLOBAL(uint8_t, 0x00831531) = 0xff;
    gp4::call_regs(0x0052e1bc, c);
    if (c.eflags & 1u) goto done;
    {
        const int32_t handle = gp4::stdcall_<0x005a48b8, int32_t>(GP4_GLOBAL(uint32_t, 0x00826d11),
                                                                 0x80000000u, 0, 0, 3, 0x80, 0);
        c.eax = static_cast<uint32_t>(handle);
        if (handle == -1) goto notFound;
        GP4_GLOBAL(int32_t, 0x0081ea28) = handle;
        GP4_GLOBAL(uint8_t, 0x0081ea2c) = 0xff;
        gp4::call_regs(0x0053644d, c);
        if (c.eflags & 1u) goto notFound;
        uint8_t* desc = GP4_GLOBAL(uint8_t*, 0x00826d11);
        c.edi = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(desc));
        if (desc[0x54] == 0xff) c.eax -= 4;
        if (desc[0x53] == 0xff) c.eax -= 0x20;
        *reinterpret_cast<uint32_t*>(desc + 0x40) = c.eax;
        gp4::call_regs(0x0053646a, c);
        c.eax += GP4_GLOBAL(uint32_t, 0x006975cc);
        if (c.eax >= GP4_GLOBAL(uint32_t, 0x006975d0)) goto noRoom;
        c.eax = GP4_GLOBAL(uint32_t, 0x006975cc);
        *reinterpret_cast<uint32_t*>(desc + 0x38) = c.eax;
        gp4::call_regs(0x00535ccf, c);
        if (c.eflags & 1u) goto done;
        gp4::call_regs(0x005438a0, c);
        c.esi = GP4_GLOBAL(uint32_t, 0x006975cc);
        *reinterpret_cast<uint8_t*>(c.esi + 9) |= 0x90;
        gp4::call_regs(0x00537f33, c);
        if (c.eflags & 1u) goto done;
        c.esi = 0x008314a3u;
        gp4::call_regs(0x0053c8c8, c);
        goto done;
    }
noRoom:
    c.esi = 0x008314b7u;
    gp4::call_regs(0x0053c8c8, c);
    goto done;
notFound:
    c.esi = 0x008314cbu;
    gp4::call_regs(0x0053c8c8, c);
done:
    *r = c;
}
GP4_IMPL(0x0054232c, DatalogMenu_LoadLapFromFile, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (ecx, edx); globals=fuzz:i32+layout=pool_005389b9+cell_00845192+rec_0052e42f+lower_00833e18+name_0082471a+surfcopy_00549d55; gfields={0x006975cc:ptr[0x400]:bytes, 0x006975d0:u32{=0xffffffff,0xffffffff,0}, 0x00831532:u8{=0,0xff}, 0x00831533:u8{=0,0xff}, 0x008314a7:u32{=0xffffffff,0,1}, 0x008314af:u32[0..0xff], 0x008314b3:u32[0..0xff], 0x008314bb:u32{=0xffffffff,0,1}, 0x008314c3:u32[0..0xff], 0x008314c7:u32[0..0xff], 0x008314cf:u32{=0xffffffff,0,1}, 0x008314d7:u32[0..0xff], 0x008314db:u32[0..0xff],0x00830bac:u32{=0x28,0,1}, 0x0081e4f8:u8{=1}, 0x00a562e9:u8{=0}, 0x008293c4:i32{=-1,0}, 0x008293cc:u32[0..0x3ff], 0x00835846*0x400/4:ptr[64]:layout=msgtxt_00536920, 0x00b2cefc:u32{=0,1}, 0x00b2cf04:u32{=0,0x1234}}; model=0x52e1bc+0x535ccf+0x537f33+0x53c8c8")
