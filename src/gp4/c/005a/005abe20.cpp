#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005abe20 {
    uint8_t Unknown00[0x14];
    void* Table14;
    uint8_t Unknown18[2];
    uint8_t Flag1a;
    uint8_t Unknown1b;
    void* Source1c;
    uint8_t Unknown20[4];
    void* Manager24;
};
#pragma pack(pop)

typedef void(__fastcall* SourceFetch)(void*, void*, uint32_t, uint8_t*, uint32_t*);

// FUNCTION: GP4 0x005abe20
int32_t __fastcall FUN_005abe20(Unknown_005abe20* self)
{
    uint32_t tmp = 0;
    gp4::thiscall_<0x005ac770, int32_t>(self->Table14, 6u, &tmp);
    float threshold;
    gp4::thiscall_<0x005ab630, int32_t>((void*)tmp, &threshold);
    uint32_t count = *(uint16_t*)((uint8_t*)self->Source1c + 4);
    if ((int32_t)count > 0) {
        uint32_t idx = 0;
        uint32_t key = 8;
        do {
            uint8_t unusedBuf[2];
            uint32_t entry;
            void* src = self->Source1c;
            (*(SourceFetch*)(*(uint32_t*)src + 8))(src, 0, idx, unusedBuf, &entry);

            uint8_t flagB = 0;
            uint32_t p = 0;
            gp4::thiscall_<0x005ac770, int32_t>(self->Table14, key + 1, &p);
            float fa = 0.0f;
            if (p != 0) gp4::thiscall_<0x005ab630, int32_t>((void*)p, &fa);
            p = 0;
            gp4::thiscall_<0x005ac770, int32_t>(self->Table14, key, &p);
            float fe = 0.0f;
            if (p != 0) gp4::thiscall_<0x005ab630, int32_t>((void*)p, &fe);
            p = 0;
            gp4::thiscall_<0x005ac770, int32_t>(self->Table14, key + 3, &p);
            float fb = 0.0f;
            if (p != 0) gp4::thiscall_<0x005ab630, int32_t>((void*)p, &fb);
            p = 0;
            gp4::thiscall_<0x005ac770, int32_t>(self->Table14, key + 2, &p);
            float fd = 0.0f;
            if (p != 0) gp4::thiscall_<0x005ab630, int32_t>((void*)p, &fd);
            p = 0;
            gp4::thiscall_<0x005ac770, int32_t>(self->Table14, key + 6, &p);
            uint8_t flagA = 0;
            if (p != 0) gp4::thiscall_<0x005ab610, int32_t>((void*)p, &flagA);

            uint32_t le = (fa - fb <= threshold) ? 1u : 0u;
            uint32_t gt = (fd + fe > threshold) ? 1u : 0u;
            uint8_t al = (le & gt) ? 1 : flagB;
            if (flagA != 1 && al == 1) {
                gp4::thiscall_<0x005a7770, int32_t>(self->Manager24, entry);
            } else {
                gp4::thiscall_<0x005a77a0, int32_t>(self->Manager24, entry);
            }
            idx++;
            key += 7;
        } while ((int32_t)(idx & 0xffff) < (int32_t)count);
    }
    self->Flag1a = 1;
    return 0;
}
GP4_IMPL(0x005abe20, FUN_005abe20, "thiscall(ptr[0x40]:{*bytes, 0x14:ptr[0x20]:{0:u32{=0x005f9c4c}, 6:u16{=40}, 8:ptr[0x100]:{0*40/4:u32{=0xa70020,0xa70040,0xa70060,0}, 0x18:u32{=0xa70000}}, 0xc:ptr[0x60]:bytes}, 0x1c:ptr[0x20]:{0:u32{=0x005f9a10}, 4:u16[0..3], 6:u16{=8}, 8:ptr[0x40]:bytes, 0xc:ptr[0x20]:bytes}, 0x24:u32}) -> i32; gfields={0x00a70010:u32{=1}, 0x00a70014:f32{=0,0.5,1}, 0x00a70030:u32{=0,1,1}, 0x00a70034:f32{=0,0.25,0.5,1,2}, 0x00a70050:u32{=0,1,1}, 0x00a70054:f32{=-1,0,0.5,3}, 0x00a70070:u32{=0,0,0,2}, 0x00a70074:u8{=0,1}}; model=0x5a7770+0x5a77a0")
