#include <gp4/gp4.h>

#pragma pack(push, 1)
struct OptionEntry_00503a20 {
    uint32_t Id;
    uint8_t* Value;
    uint32_t Kind;
};

struct GearBytes_00503a20 {
    uint32_t First4;
    uint16_t Next2;
    uint8_t Seventh;
    uint8_t Pad;
};
#pragma pack(pop)

static __declspec(noinline) void StoreArgLowByte(uint32_t* slot, uint32_t value) {
    *reinterpret_cast<uint8_t*>(slot) = static_cast<uint8_t>(value);
}

// FUNCTION: GP4 0x00503a20
int32_t __stdcall FUN_00503a20(int32_t direction) {
    GearBytes_00503a20 gears;
    gears.First4 = GP4_GLOBAL(uint32_t, 0x0081d1f2);
    gears.Next2 = GP4_GLOBAL(uint16_t, 0x0081d1f6);
    gears.Seventh = GP4_GLOBAL(uint8_t, 0x0081d228);
    gears.Pad = 0;

    GP4_GLOBAL(uint32_t, 0x00a69878) = 0x0052a1f6;
    if ((direction & 0xff) == 0) {
        GP4_GLOBAL(uint32_t, 0x00a69878) = 0x0052a1fc;
    }
    const uint32_t gearBlock = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&gears));
    GP4_GLOBAL(uint32_t, 0x00a69884) = gearBlock;
    GP4_GLOBAL(uint32_t, 0x00a69890) = gearBlock;

    gp4::Regs r = {};
    gp4::call_regs(0x0053d2f5, r);

    const uint8_t setupType = GP4_GLOBAL(uint8_t, 0x0081d1d4);
    GP4_GLOBAL(uint16_t, 0x0081d1f6) = gears.Next2;
    GP4_GLOBAL(uint32_t, 0x0081d1f2) = gears.First4;
    GP4_GLOBAL(uint8_t, 0x0081d228) = gears.Seventh;

    const uint32_t gear7present = gears.Seventh != 0 ? 1u : 0u;
    const uint8_t viewingOther = GP4_GLOBAL(uint8_t, 0x0081d1e8);
    uint32_t edx = gears.First4;
    if (viewingOther != 0) {
        edx = (edx & 0xffffff00u) | GP4_GLOBAL(uint8_t, 0x0081d1e0);
        GP4_GLOBAL(uint8_t, 0x0081d1d4) = GP4_GLOBAL(uint8_t, 0x0081d1e0);
    }

    uint32_t* const argSlot = reinterpret_cast<uint32_t*>(gp4_frame_base() + 8);
    StoreArgLowByte(argSlot, gear7present);

    gp4::Regs ui = {};
    ui.ecx = (gearBlock & 0xffffff00u) | gear7present;
    ui.edx = edx;

    OptionEntry_00503a20* entry = GP4_ARRAY(OptionEntry_00503a20, 0x0066b540);
    while (entry->Id != 0) {
        const uint32_t args[1] = {static_cast<uint32_t>(reinterpret_cast<uintptr_t>(entry))};
        gp4::call_regs_stdcall(0x00503f70, ui, args);
        ++entry;
    }

    if (viewingOther != 0) {
        GP4_GLOBAL(uint8_t, 0x0081d1d4) = setupType;
    }

    ui.eax = viewingOther;
    const uint32_t enabled = *argSlot;
    const uint32_t boolArgs[2] = {0x276, enabled};
    gp4::call_regs_cdecl(0x005b4af0, ui, boolArgs);
    const uint32_t args15a6[2] = {0x15a6, enabled};
    gp4::call_regs_cdecl(0x005b4da0, ui, args15a6);
    const uint32_t args15a7[2] = {0x15a7, enabled};
    gp4::call_regs_cdecl(0x005b4da0, ui, args15a7);
    const uint32_t args15a8[2] = {0x15a8, enabled};
    gp4::call_regs_cdecl(0x005b4da0, ui, args15a8);
    return static_cast<int32_t>(ui.eax);
}
GP4_IMPL(0x00503a20, FUN_00503a20, "stdcall(i32{=0,1,2,0x100,0x101,-1}) -> i32; gfields={0x0081d1e8:u8{=0,1}, 0x0081d228:u8{=0,1,0x40,0x80}, 0x0066b540:u32{=0,1}}")
