#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_00a05c28 GP4_GLOBAL(uint32_t, 0x00a05c28)
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)

#pragma pack(push, 1)
struct Unknown_00450370_Device {
    uint8_t Unknown00[8];
    uint32_t Device08;
};
struct Unknown_00450370_Loader {
    uint8_t Unknown00[4];
    Unknown_00450370_Device* Renderer04;
    uint8_t Unknown08[0x14];
    uint8_t Flag1c;
    uint8_t Flag1d;
    uint8_t Flag1e;
    uint8_t Flag1f;
    uint8_t Unknown20[0x8f8 - 0x20];
    uint32_t Filter8f8;
};
struct Unknown_00450370_Slot {
    uint8_t Unknown00[4];
    const char* Name04;
    uint8_t Unknown08[0x34 - 8];
    int8_t Mode34;
    uint8_t Unknown35[3];
    void* Texture38;
};
#pragma pack(pop)

typedef void* (__stdcall* GetProcessHeap_t)();
typedef void* (__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);
typedef int (__stdcall* HeapFree_t)(void*, uint32_t, void*);

static int32_t ScaleDimension(int32_t value, float scale) {
    gp4::Regs c = {};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, gp4::x87::ext_i64(static_cast<int64_t>(static_cast<uint32_t>(value))) *
                                  gp4::x87::ext_f32(scale));
    gp4::call_regs(0x005daabc, c);
    return static_cast<int32_t>(c.eax);
}

static void ReadLevelDesc(gp4::Regs* r, Unknown_00450370_Loader* self, Unknown_00450370_Slot* slot) {
    gp4::Regs c = {};
    c.ecx = reinterpret_cast<uint32_t>(self);
    gp4_call_regs_stdcall1(0x004505f0, &c, reinterpret_cast<uint32_t>(slot));
    r->ecx = c.ecx;
}

// Loads a texture record's image: first as a TEX container, otherwise as a file read into memory
// (its TGA header picks the alpha mode) and handed to the D3DX in-memory creator. Returns 0, 1
// (file missing or empty) or the creator's result.
// FUNCTION: GP4 0x00450370
void __cdecl LoadAndCreateTextureFromFile(gp4::Regs* r, Unknown_00450370_Slot* slot, int32_t levels,
                                          int32_t height, float scale, int32_t a5, int32_t a6,
                                          int32_t format, int32_t a8) {
    Unknown_00450370_Loader* self = reinterpret_cast<Unknown_00450370_Loader*>(r->ecx);
    slot->Mode34 = -1;
    const char* name = slot->Name04;

    uint32_t flagSlot = (reinterpret_cast<uint32_t>(slot) & 0xffffff00u) | self->Flag1e;
    const uint32_t args[13] = {
        self->Renderer04->Device08,
        reinterpret_cast<uint32_t>(name),
        static_cast<uint32_t>(levels),
        static_cast<uint32_t>(height),
        *reinterpret_cast<uint32_t*>(&scale),
        static_cast<uint32_t>(a5),
        static_cast<uint32_t>(a6),
        static_cast<uint32_t>(format),
        static_cast<uint32_t>(a8),
        self->Flag1d,
        self->Flag1c,
        reinterpret_cast<uint32_t>(&flagSlot),
        self->Flag1f,
    };
    gp4::Regs c = {};
    c.eax = args[0];
    c.ecx = reinterpret_cast<uint32_t>(slot);
    c.edx = static_cast<uint32_t>(levels);
    c.ebx = r->ebx;
    c.esi = reinterpret_cast<uint32_t>(self);
    c.edi = reinterpret_cast<uint32_t>(name);
    c.ebp = reinterpret_cast<uint32_t>(slot);
    gp4::call_regs_stdcall(0x004614c0, c, args);
    if (static_cast<uint8_t>(c.eax) != 0) {
        ReadLevelDesc(r, self, slot);
        r->eax = 0;
        return;
    }

    slot->Mode34 = -1;
    uint32_t file = gp4::stdcall_<0x0046b1a0, uint32_t>(name, 0x0063ea60);
    uint32_t size = 0;
    if (file != 0) {
        if (DAT_00a05c28 != 0) {
            size = gp4::stdcall_<0x0046b740, uint32_t>(name);
        } else {
            uint32_t handle = gp4::stdcall_<0x0046b3b0, uint32_t>(file);
            size = gp4::stdcall_<0x0046b3c0, uint32_t>(handle);
        }
        if (size == 0) gp4::stdcall_<0x0046b280, int>(file);
    }
    if (file == 0 || size == 0) {
        ReadLevelDesc(r, self, slot);
        r->eax = 1;
        return;
    }

    void* heap = GP4_IAT(GetProcessHeap_t, 0x005f02a4)();
    uint8_t* data = static_cast<uint8_t*>(GP4_IAT(HeapAlloc_t, 0x005f02a8)(heap, 0, size));
    gp4::stdcall_<0x0046b390, int>(data, size, 1, file);
    gp4::stdcall_<0x0046b280, int>(file);

    int32_t width = *reinterpret_cast<int16_t*>(data + 0xc);
    int32_t rows = *reinterpret_cast<int16_t*>(data + 0xe);
    int8_t mode = 0;
    if (data[2] == 2 && *reinterpret_cast<int8_t*>(data + 0x10) / 8 == 4) {
        int32_t opaqueOrNot = 0;
        int32_t zeros = 0;
        int32_t count = rows * width;
        const uint8_t* alpha = data + 0x15;
        if (count != 0) {
            do {
                if (*alpha != 0xff) {
                    if (*alpha == 0)
                        zeros++;
                    else
                        opaqueOrNot++;
                }
                alpha += 4;
            } while (--count != 0);
            if (opaqueOrNot != 0)
                mode = 8;
            else if (zeros != 0)
                mode = 1;
        }
    }
    slot->Mode34 = mode;

    int32_t fmt = format;
    if (fmt == 0) {
        if (self->Flag1c != 0)
            fmt = ((slot->Mode34 > 1 ? 1 : 0) - 1 & 0xfc000000) + 0x35545844;
        else if (self->Flag1d != 0)
            fmt = 0x16 - (slot->Mode34 != 0 ? 1 : 0);
        else
            fmt = (slot->Mode34 != 1 ? 1 : 0) + 0x19;
    }
    if (scale != DAT_005f0428) {
        levels = ScaleDimension(width, scale);
        height = ScaleDimension(rows, scale);
    }
    uint32_t result = gp4::cdecl_<0x00464b50, uint32_t>(
        self->Renderer04->Device08, data, size, levels, height, a5, a6, fmt, a8, self->Filter8f8,
        self->Filter8f8, 0, 0, 0, &slot->Texture38);
    void* freeHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4)();
    GP4_IAT(HeapFree_t, 0x005f02a0)(freeHeap, 0, data);
    ReadLevelDesc(r, self, slot);
    r->eax = result;
}
GP4_IMPL(0x00450370, LoadAndCreateTextureFromFile,
         "regs(ecx:ptr[0x900]:{4:ptr[0x10]:{8:ptr[16]:com=IDirect3DDevice8}, 0x1c:u8{=0,1}, 0x1d:u8{=0,1}, 0x1e:u8{=0,1,8}, 0x1f:u8{=0,1}, 0x8f8:u32}, arg0:ptr[0x40]:{4:ptr[0x40]:{0:u8{=65}}, 0x28:u32{=0,0x100}, 0x38:nptr[16]:com=IDirect3DTexture8}, arg1:i32[1..64], arg2:i32[1..64], arg3:u32{=0x3f800000,0x3f000000,0x40000000}, arg4:u32, arg5:u32, arg6:u32{=0,0x15}, arg7:u32{=1,0}) -> (eax, ecx); pop=32; globals=layout=d3ddev_00b2e808; comfail=off:IDirect3DDevice8::GetDisplayMode; gfields={0x00a05c28:u32{=1,1,0}, 0x00a05c2c:u32{=0,1,2}, 0x00a05c30:u32{=0}, 0x00a05c38:u32{=0}, 0x00a03a18:ptr[0x40]:{0:ptr[0x400]:{0:u32{=0,0,0,0x54455800}, 6:u8{=2,2,2,0,10}, 0x10:u16{=1,2,4,8,0}, 0x12:u16{=1,2,4,8}, 0x14:u8{=32,32,32,24,39}, 0x19*64/4:u8{=0xff,0xff,0,0x80}}, 4:u32{=0x380}, 0xc:u32{=0x108}, 0x10:u32{=0xffffffff}, 0x18:u32{=0x1000}}, 0x00a03608:u32{=2}, 0x00a03a1c:u32{=1,2,1,0}, 0x00a05c3c:u32{=0,1,3}, 0x00a03a20:ptr[0x400]:{0x80*2/0x88:u32, 0x84*2/0x88:u32{=0x200,0x180,0x120,0}}}")
