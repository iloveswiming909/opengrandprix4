#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct RenderPassInfo_0048f400 {
    uint8_t Unknown00[0x28];
    int32_t Mode;       // +0x28
    int32_t Variant;    // +0x2c
    int32_t Unknown30;  // +0x30
};
struct UnusedArgs_0048f400 { uint32_t v[49]; };
#pragma pack(pop)

#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)
#define DAT_005f07e0 GP4_GLOBAL(double, 0x005f07e0)
#define DAT_006450a4 GP4_GLOBAL(float, 0x006450a4)
#define DAT_006450a8 GP4_GLOBAL(uint8_t, 0x006450a8)
#define DAT_006450a9 GP4_GLOBAL(uint8_t, 0x006450a9)
#define DAT_006450b0 GP4_GLOBAL(uint8_t, 0x006450b0)
#define DAT_00a4d6b0 GP4_GLOBAL(int32_t, 0x00a4d6b0)
#define DAT_00a4db80 GP4_GLOBAL(int32_t, 0x00a4db80)
#define DAT_00a4dbe8 GP4_GLOBAL(int32_t, 0x00a4dbe8)
#define DAT_00a64e74 GP4_GLOBAL(float, 0x00a64e74)

#define FIELD(T, off) (*(T*)(self + (off)))

// FUNCTION: GP4 0x0048f400
void __fastcall FUN_0048f400(uint8_t* self, void* /*edx*/, RenderPassInfo_0048f400* info,
                             UnusedArgs_0048f400 unused, uint32_t a50, uint32_t a51, uint32_t a52,
                             float* view, int32_t a54) {
    using namespace gp4::x87;
    Ext delta = fabs(ext_f32(view[0]) - ext_f32(DAT_006450a4));
    if ((fcom(delta, ext(DAT_005f07e0)) & 0x4100) == 0 && FIELD(uint32_t, 0x4d4) != 0) {
        uint32_t bits = *(uint32_t*)view;
        *(uint32_t*)&DAT_006450a4 = bits;
        gp4::thiscall_<0x004931c0, int>(self, bits);
    }

    if (info->Mode == 3) {
        uint32_t value;
        if (info->Variant != 0) {
            value = FIELD(uint32_t, 0x8b30);
            *(uint32_t*)(gp4::cdecl_<0x0045ee70, uint32_t>(6) + 0x60) = value;
        } else if (info->Mode == 3 && info->Variant == 0) {
            value = FIELD(uint32_t, 0x8b2c);
            *(uint32_t*)(gp4::cdecl_<0x0045ee70, uint32_t>(6) + 0x60) = value;
        }
    }

    FIELD(int32_t, 0x4ac) = info->Mode;
    FIELD(float*, 0x99bc) = view;
    FIELD(uint32_t, 0x2218) = a50;
    FIELD(uint32_t, 0x221c) = a51;
    FIELD(uint32_t, 0x2220) = a52;

    {
        Ext f = (ext_f32(DAT_005f0428) - ext_f32(view[3])) * (ext_f32(DAT_005f0428) - ext_f32(view[2])) *
                ext_f32(view[0]);
        if ((fcom(ext_f32(DAT_005f0428), f) & 0x500) == 0x100)
            f = ext_f32(DAT_005f0428);
        FIELD(float, 0x8b28) = narrow_f32(ext_f32(DAT_005f0428) - f);
    }

    for (int i = 0; i < 22; i++) {
        *(int32_t*)(FIELD(uint8_t*, 0x14) + i * 0x78 + 0x3ca8) = -1;
        if (FIELD(uint8_t**, 0x15f8)[i] != 0) {
            gp4::thiscall_<0x0048a5b0, void>(FIELD(uint8_t**, 0x15f8)[i], -1);
            gp4::thiscall_<0x0048a5a0, void>(FIELD(uint8_t**, 0x15f8)[i], -1);
            *(uint32_t*)(FIELD(uint8_t**, 0x15f8)[i] + 0x4b5c) = 0;
        }
    }

    for (int j = 0; j < FIELD(int32_t, 0x498); j++) {
        uint8_t* p = self + 0x73c + j * 0xa8;
        *(uint32_t*)(p - 8) = 0;
        *p = 0;
        *(int32_t*)(p - 4) = -1;
    }

    DAT_00a4db80 = 0;
    {
        Ext t = (ext_f32(DAT_00a64e74) + ext_f32(DAT_005f0428)) * ext_f32(DAT_005f0424) *
                ext_i32(FIELD(int32_t, 0x498));
        gp4::Regs c{};
        c.st_in = 1;
        set_in_st(c, 0, t);
        gp4::call_regs(0x005daabc, c);
        DAT_00a4d6b0 = (int32_t)c.eax;
    }

    if (FIELD(int32_t, 0x4ac) != 0) {
        uint8_t* table = FIELD(uint8_t*, 0x14);
        for (int k = 0; k < *(int32_t*)(table + 0x3c48); k++) {
            if (table[k * 0x78 + 0x3cbb] != 0 && table[k * 0x78 + 0x3cb9] == 0) {
                *(int32_t*)(table + k * 0x78 + 0x3ca8) = -1;
                gp4::thiscall_<0x00492e20, void>(self, k, info->Unknown30);
            }
            table = FIELD(uint8_t*, 0x14);
        }
    }

    FIELD(int32_t, 0x15c4) = 0;
    gp4::thiscall_<0x0045e4b0, uint8_t>(FIELD(void*, 0x18));
    FIELD(int32_t, 0x4a0) = -1;
    DAT_00a4dbe8 = 0;
    if (DAT_006450a8 != 0) {
        gp4::thiscall_<0x0048f720, void>(self);
        if (FIELD(int32_t, 0x4a0) != -1) {
            gp4::thiscall_<0x0045e740, void>(FIELD(void*, 0x18));
            FIELD(int32_t, 0x4a0) = -1;
        }
    }

    if (DAT_006450a9 != 0) {
        uint8_t* table = FIELD(uint8_t*, 0x14);
        for (int m = 0; m < *(int32_t*)(table + 0x3c48); m++) {
            if (table[m * 0x78 + 0x3cba] == 0)
                break;
            if (m < FIELD(int32_t, 0x4a8))
                *(int32_t*)(table + m * 0x78 + 0x3ca8) = m;
            else
                *(int32_t*)(table + m * 0x78 + 0x3ca8) = -1;
            gp4::thiscall_<0x0048f860, void>(self, m, a54);
            table = FIELD(uint8_t*, 0x14);
        }
        if (FIELD(int32_t, 0x4a0) != -1) {
            gp4::thiscall_<0x0045e740, void>(FIELD(void*, 0x18));
            FIELD(int32_t, 0x4a0) = -1;
        }
    }

    gp4::thiscall_<0x0044d290, int>(FIELD(void*, 0xc), 7, 0);
    gp4::thiscall_<0x0045e4d0, void>(FIELD(void*, 0x18));

    if (DAT_006450b0 != 0 && FIELD(int32_t, 0x4ac) != 0) {
        IDirect3DVertexBuffer8* vb = FIELD(IDirect3DVertexBuffer8*, 0x8b34);
        if (vb->Lock(0, 0, (uint8_t**)(self + 0x9948), 0x2000) >= 0) {
            FIELD(int32_t, 0x994c) = 0;
            FIELD(int32_t, 0x9950) = 0;
            FIELD(int32_t, 0x9954) = 0;
            gp4::thiscall_<0x00491830, void>(self);
            gp4::thiscall_<0x00491ac0, void>(self);
            FIELD(IDirect3DVertexBuffer8*, 0x8b34)->Unlock();
        }
    }
}
GP4_IMPL(0x0048f400, FUN_0048f400, "thiscall(ptr[0x99c0]:{0xc:ptr[0xe80]:{0x34*8/4:i32{=0,1,2}, 0x434*8/1:u8, 0x574*8/1:u8{0xff,0xff,0,1,2}, 0xe74:u8}, 0x14:ptr[0x4800]:{0x3c48:u32[0..3], 0x3c4c*6/0x78:u32{=0,1,2},0x3cb9*6/0x78:u8{=0,1}, 0x3cba*6/0x78:u8{=0,1,1}, 0x3cbb*6/0x78:u8{=0,1}}, 0x18:ptr[0x100]:{4:ptr[0x2500]:{8:ptr[16]:com=IDirect3DDevice8, 0x24b9:u8{=0}}, 0x18:u32, 0x1c:u32[0..3], 0x40:i32{=-1,0,1}, 0xc:ptr[0x800]:bytes},0x498:i32[0..6], 0x4a8:i32[0..3], 0x4d4:nptr[16]:com=IDirect3DVertexBuffer8, 0x4d8:u32{=36}, 0x15f8:ptr[0x60]:{0*3/4:ptr[0x4b60]:{*bytes, 0x364*3/4:f32{=5.0,10.0,20.0}}, 0xc*19/4:nptr[0x4b60]:bytes}, 0x15f4:ptr[0x10]:{0:ptr[0x100]:bytes}, 0x8b2c:u32, 0x8b30:u32, 0x8b34:ptr[16]:com=IDirect3DVertexBuffer8}, ptr[0x40]:{0x28:u32{=0,1,3,3}, 0x2c:u32{=0,1}, 0x30:i32[0..3]}, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, ptr[0x20]:f32{=0.0,0.25,0.5,1.0,2.0,-1.0,4.0}, ptr[0x2100]:{4:ptr[0x40]:u32{=0}, 0x2008:f32{=0.0}, 0x200c:f32{=1.0}, 0x2010:f32{=0.0}, 0x2014:f32{=1.0}}) -> void; globals=layout=d3ddev_00b2e808+mesh_00453330; gfields={0x009fb410:ptr[0x68]:bytes, 0x006450a4:f32{=0.0,0.5,1.0}, 0x006450a8:u8{=0,1}, 0x006450a9:u8{=0,1}, 0x006450b0:u8{=0,1}, 0x00a64e74:f32{=0.0,1.0,2.5}}")
