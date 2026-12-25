#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_005f0640 GP4_GLOBAL(float, 0x005f0640)
#define DAT_005f0aa8 GP4_GLOBAL(float, 0x005f0aa8)
#define DAT_0064a7c4 GP4_GLOBAL(int32_t, 0x0064a7c4)
#define DAT_0064a7c8 GP4_ARRAY(float, 0x0064a7c8)
#define DAT_009fa978 GP4_GLOBAL(int32_t, 0x009fa978)
#define DAT_00a56534 GP4_GLOBAL(uint32_t, 0x00a56534)
#define DAT_00a56594 GP4_GLOBAL(uint32_t, 0x00a56594)

#pragma pack(push, 1)
struct CDropletListHead {
    uint8_t Reserved00[0x68];
    void* Prev68;
    void* Next6c;
};

struct CDropletManager {
    uint32_t Vtable00;
    void* DeviceOwner04;
    int32_t DropletCount08;
    uint8_t* Nodes0c;
    uint8_t Enabled10;
    uint8_t Padding11[3];
    uint32_t Field14;
    uint32_t Field18;
    int32_t TextureIndex1c[6];
    CDropletListHead Heads34[4];
};
#pragma pack(pop)

static inline void* DeviceOf(void* owner) {
    return *reinterpret_cast<void**>(static_cast<uint8_t*>(owner) + 4);
}

// FUNCTION: GP4 0x0049f080
void __cdecl CDropletManager_Ctor(gp4::Regs* r, void* arg0, int32_t arg1) {
    CDropletManager* self = reinterpret_cast<CDropletManager*>(r->ecx);
    void* device = DeviceOf(arg0);

    self->Vtable00 = 0x005f0aac;
    self->DeviceOwner04 = arg0;
    self->DropletCount08 = arg1;
    self->Enabled10 = 1;
    for (int i = 0; i < 5; ++i) {
        self->TextureIndex1c[i] = -1;
    }

    if (DAT_00a56534 == 0) {
        gp4::thiscall_<0x0044f0a0, int32_t>(
            device, DAT_0064a7c4 * 0x28, 0x208, 0x2c4, 0, &DAT_00a56534,
            GP4_ARRAY(const char, 0x0064a8e8));
        for (int i = 0; i < 64; ++i) {
            int32_t random_value = gp4::cdecl_<0x005db0e7, int32_t>();
            gp4::x87::Ext value =
                gp4::x87::ext_i32(random_value) * gp4::x87::ext_f32(DAT_005f0aa8) +
                gp4::x87::ext_f32(DAT_005f0640);
            DAT_0064a7c8[i] = gp4::x87::narrow_f32(value);
        }
    }

    DAT_00a56594 += 1;

    uint32_t nodes_size = static_cast<uint32_t>(self->DropletCount08) * 0x70u;
    void* nodes = gp4::cdecl_<0x005dbeed, void*>(nodes_size);
    self->Nodes0c = static_cast<uint8_t*>(nodes);
    for (uint32_t i = 0; i < nodes_size; ++i) {
        self->Nodes0c[i] = 0;
    }

    self->Field14 = 0;
    self->Field18 = 0;

    gp4::Regs path_regs{};
    path_regs.ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(device));
    gp4::call_regs(0x0044f5c0, path_regs);
    path_regs.ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(device));
    const uint32_t set_path_args[1] = {0x0064340c};
    gp4::call_regs_stdcall<1>(0x0044f4f0, path_regs, set_path_args);

    if (DAT_009fa978 == 1) {
        for (int i = 0; i < 5; ++i) {
            char path[0x204];
            gp4::cdecl_<0x005db088, int32_t>(
                path, GP4_ARRAY(const char, 0x0064a8d8), i);
            self->TextureIndex1c[i] = gp4::thiscall_<0x00450710, int32_t>(
                device, path, 2, 0x7fffffff, 0x7fffffff, 0, 0, 0);
        }
    } else {
        for (int i = 1; i < 5; ++i) {
            char path[0x204];
            gp4::cdecl_<0x005db088, int32_t>(
                path, GP4_ARRAY(const char, 0x0064a8c8), i);
            self->TextureIndex1c[i] = gp4::thiscall_<0x00450710, int32_t>(
                device, path, 2, 0x7fffffff, 0x7fffffff, 0, 0, 0);
        }
    }

    gp4::Regs restore_regs{};
    restore_regs.ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(device));
    gp4::call_regs(0x0044f5e0, restore_regs);
    uint32_t final_edx = restore_regs.edx;

    for (int i = 0; i < 4; ++i) {
        self->Heads34[i].Prev68 = nullptr;
        self->Heads34[i].Next6c = nullptr;
    }

    if (self->DropletCount08 > 0) {
        int32_t i = 0;
        do {
            gp4::Regs node_regs{};
            node_regs.ecx = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
            const uint32_t node_args[2] = {static_cast<uint32_t>(i), 0u};
            gp4::call_regs_stdcall<2>(0x0049f300, node_regs, node_args);
            final_edx = node_regs.edx;
            ++i;
        } while (i < self->DropletCount08);
    }

    r->eax = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    r->edx = final_edx;
}
GP4_IMPL(0x0049f080, CDropletManager_Ctor,
    "regs(ecx:ptr[0x300]:bytes, edx:u32, "
    "arg0:ptr[0x10]:{4:ptr[0xbc0]:{4:ptr[0x10]:{8:ptr[16]:com=IDirect3DDevice8},"
    "0xb80:u32{=0},0xb90:u32{=0},0xb98:u32{=0xffffffff},"
    "0x14b:u8{=0x43},0x14c:u8{=0x3a},0x14d:u8{=0x5c},0x14e:u8{=0}}}, "
    "arg1:i32[0..4]) -> (eax, edx); pop=8; "
    "gfields={0x0064a7c4:i32[0..8],0x009fa978:u32{=0,1},0x00a56534:u32{=0,0x1234},"
    "0x00a56594:u32[0..10]}; emu=skip:win32 GetFullPathNameA")
