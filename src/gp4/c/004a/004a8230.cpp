#include <gp4/gp4.h>

// Render-state / device state block: the "renderer state-queue object" shared by this
// function and RenderStateQueue_Reset (0x0044cc80). Holds the IDirect3DDevice8 at +0x08,
// the render-state cache (Current34@0x34, Flags434@0x434, Slot574@0x574, Pending674@0x674,
// Count@0xe74), the texture-stage-state tables 0xe78..0x1f78 and the bound-state fields
// 0x1f7c..0x1fd4 (layout per the 0x0044cc80 deferral notes).
#pragma pack(push, 1)
struct RSBlock_004a8230 {
    uint8_t  Pad00[8];
    void*    Device08;       // +0x08 IDirect3DDevice8*
    uint8_t  Pad0c[0x528];
    int32_t  Field534;       // +0x534 zeroed when the SetIndices call succeeds
    uint8_t  Pad538[0x1a70];
    void*    Ptr1fa8;        // +0x1fa8 bound-pointer cache slot
    uint8_t  Flag1fac;       // +0x1fac sign-tested flag
    uint8_t  Pad1fad[0x2f3];
    int32_t  Field24a0;      // +0x24a0
};
#pragma pack(pop)

#define DAT_00a5eac8 GP4_GLOBAL(uint32_t, 0x00a5eac8)
#define DAT_00a5eacc GP4_GLOBAL(uint32_t, 0x00a5eacc)
#define DAT_00a5ead0 GP4_GLOBAL(uint32_t, 0x00a5ead0)
#define DAT_00a5ead4 GP4_GLOBAL(uint32_t, 0x00a5ead4)
#define DAT_00a5ead8 GP4_GLOBAL(uint32_t, 0x00a5ead8)
#define DAT_00a5eadc GP4_GLOBAL(uint32_t, 0x00a5eadc)
#define DAT_00a5eae0 GP4_GLOBAL(uint32_t, 0x00a5eae0)
#define DAT_00a5eae4 GP4_GLOBAL(uint32_t, 0x00a5eae4)
#define DAT_00a5eae8 GP4_GLOBAL(uint32_t, 0x00a5eae8)
#define DAT_00a5eaec GP4_GLOBAL(uint32_t, 0x00a5eaec)
#define DAT_00a5eaf0 GP4_GLOBAL(uint32_t, 0x00a5eaf0)
#define DAT_00a5eaf4 GP4_GLOBAL(uint32_t, 0x00a5eaf4)
#define DAT_00a5eaf8 GP4_GLOBAL(uint32_t, 0x00a5eaf8)
#define DAT_00a5eafc GP4_GLOBAL(uint32_t, 0x00a5eafc)
#define DAT_00a5eb00 GP4_GLOBAL(uint32_t, 0x00a5eb00)
#define DAT_00a5eb04 GP4_GLOBAL(uint32_t, 0x00a5eb04)
#define DAT_00a5eb08 GP4_GLOBAL(uint32_t, 0x00a5eb08)

// C-style COM call through the device vtable, matching the original's convention exactly:
// ecx = lpVtbl (or the leftover this), edx = scratch, stack args (object, ...), and the
// callee pops them (ret 8 for one arg, ret 0xc for two).
typedef int (__fastcall *DevSlot1_t)(void* ecx, void* edx, void* dev, int32_t a1);
typedef int (__fastcall *DevSlot2_t)(void* ecx, void* edx, void* dev, int32_t a1, int32_t a2);

// Queues a texture-stage-state update through the regs routine 0x0044d310.
static void TSS_004a8230(gp4::Regs& c, RSBlock_004a8230* self, uint32_t group, uint32_t index, uint32_t value) {
    uint32_t a[3] = { group, index, value };
    c.ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    gp4_call_regs_stdcall(0x0044d310, &c, a, 3);
}

// FUNCTION: GP4 0x004a8230
void __cdecl FUN_004a8230(RSBlock_004a8230* self) {
    gp4::Regs c{};
    gp4::thiscall_<0x0044cc80, int>(self);              // RenderStateQueue_Reset(self)
    self->Field24a0 = 0;
    gp4::thiscall_<0x0044d290, int>(self, 0x1d, 0);     // DeviceQueueRenderState(self, 0x1d, 0)

    // device->lpVtbl->slot(0x130)(device, 0x144) - C-style, result ignored
    void* device = self->Device08;
    void* lpVtbl = *reinterpret_cast<void**>(device);
    void** vt = static_cast<void**>(lpVtbl);
    DevSlot1_t fn130 = reinterpret_cast<DevSlot1_t>(vt[0x130 / 4]);
    fn130(lpVtbl, nullptr, device, 0x144);

    gp4::thiscall_<0x0044d290, int>(self, 0x2f, 0xf);
    gp4::thiscall_<0x0044d290, int>(self, 0x8d, 0);
    gp4::thiscall_<0x0044d290, int>(self, 0x91, 0);
    gp4::thiscall_<0x0044d290, int>(self, 0x93, 0);
    gp4::thiscall_<0x0044d290, int>(self, 0x92, 0);
    gp4::thiscall_<0x0044d290, int>(self, 0x94, 0);
    gp4::thiscall_<0x0044d290, int>(self, 0xf, 1);
    gp4::thiscall_<0x0044d290, int>(self, 0x19, 7);
    gp4::thiscall_<0x0044d290, int>(self, 0x18, 1);
    gp4::thiscall_<0x0044d290, int>(self, 0x1b, 1);
    gp4::thiscall_<0x0044d290, int>(self, 0x13, 5);
    gp4::thiscall_<0x0044d290, int>(self, 0x14, 6);
    gp4::thiscall_<0x0044d290, int>(self, 0x89, 0);

    TSS_004a8230(c, self, 0, 0xb, 0);
    TSS_004a8230(c, self, 0, 1, 2);
    TSS_004a8230(c, self, 0, 2, 2);
    TSS_004a8230(c, self, 0, 3, 0);
    TSS_004a8230(c, self, 0, 4, 2);
    TSS_004a8230(c, self, 0, 5, 2);
    TSS_004a8230(c, self, 0, 6, 1);
    TSS_004a8230(c, self, 0, 0xd, 1);
    TSS_004a8230(c, self, 0, 0xe, 1);

    gp4::thiscall_<0x0044d290, int>(self, 0x80, 0);

    TSS_004a8230(c, self, 1, 1, 1);
    TSS_004a8230(c, self, 1, 4, 1);

    // device->lpVtbl->SetIndices(device, 0, 0) - C-style; the result is sign-tested
    void* device2 = self->Device08;
    void* lpVtbl2 = *reinterpret_cast<void**>(device2);
    void** vt2 = static_cast<void**>(lpVtbl2);
    DevSlot2_t fn0b8 = reinterpret_cast<DevSlot2_t>(vt2[0xb8 / 4]);
    int hr = fn0b8(self, lpVtbl2, device2, 0, 0);
    if (hr >= 0) {
        self->Field534 = 0;
    }

    DAT_00a5ead4 = 0x3f800000u;
    DAT_00a5ead0 = 0x3f800000u;
    DAT_00a5eacc = 0x3f800000u;
    DAT_00a5eac8 = 0x3f800000u;
    DAT_00a5eae4 = 0x3f800000u;
    DAT_00a5eae0 = 0x3f800000u;
    DAT_00a5eadc = 0x3f800000u;
    DAT_00a5ead8 = 0x3f800000u;
    DAT_00a5eaf4 = 0;
    DAT_00a5eaf0 = 0;
    DAT_00a5eaec = 0;
    DAT_00a5eae8 = 0;
    DAT_00a5eb04 = 0x3f800000u;
    DAT_00a5eb00 = 0x3f800000u;
    DAT_00a5eafc = 0x3f800000u;
    DAT_00a5eaf8 = 0x3f800000u;
    DAT_00a5eb08 = 0;

    if ((self->Flag1fac & 0x80) != 0 || self->Ptr1fa8 != reinterpret_cast<void*>(0x00a5eac8)) {
        self->Ptr1fa8 = reinterpret_cast<void*>(0x00a5eac8);
        self->Flag1fac = 1;
    }

    gp4::thiscall_<0x0044cb50, int>(self);              // FUN_0044cb50(self)
    TSS_004a8230(c, self, 0, 0x18, 0);
}
GP4_IMPL(0x004a8230, FUN_004a8230, "cdecl(ptr[0x24a8]:{0x08:ptr[16]:com=IDirect3DDevice8, 0x34*8/4:i32{=0,1,2}, 0x434*8/1:u8, 0x574*8/1:u8{0xff,0xff,0,1,2}, 0x8c:i32{=0,1,2,3}, 0x44a:u8{=0,0x80}, 0x554:u32{=0,1,2,3}, 0x56c:u8{=0,1}, 0x56d:u8{=0,1}, 0x58a:u8{=0xff,0xff,3}, 0xe74:u8[0..200], 0xe78*256/4:u32{=0,1,2}, 0x1378*256/4:u32{=0xffffffff,0,1,2}, 0x1fa8:u32{=0x00a5eac8,0,0x00a5ead0}, 0x1fac:u8{=0,1,0x80,0xff}}) -> void")
