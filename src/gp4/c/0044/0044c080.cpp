#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0044c080_Matrix { float m[16]; };
struct Unknown_0044c080_Vec { float x, y, z; };
struct Unknown_0044c080_Item {
    uint8_t* Object00;
    uint32_t Index04;
    uint32_t Arg08;
    float Value0c;
    float Key10;
    Unknown_0044c080_Matrix Matrix14;
    uint8_t Flag54;
    uint8_t Unknown55[3];
};
#pragma pack(pop)

typedef void(__cdecl* Unknown_0044c080_Callback)(float, uint32_t);

#define DAT_009fb3a0 GP4_GLOBAL(Unknown_0044c080_Matrix, 0x009fb3a0)

// Sorts the queued draw items by key, draws each (callback or object element), then resets the queue.
// The spec pins element +0x14 nonzero: with it zero the position vector is whatever the stack held
// (carried over from the previous item), which no input can declare, so that branch is untested.
// FUNCTION: GP4 0x0044c080
void __cdecl FUN_0044c080(gp4::Regs* r) {
    uint8_t* self = reinterpret_cast<uint8_t*>(r->ecx);
    uint32_t& count = *reinterpret_cast<uint32_t*>(self + 0x24a8);
    if (count == 0) {
        return;
    }
    *reinterpret_cast<uint32_t*>(self + 0x24a0) = 0;
    GP4_GLOBAL(uint8_t*, 0x009fafa8) = self;
    GP4_GLOBAL(Unknown_0044c080_Item*, 0x009fafac) = *reinterpret_cast<Unknown_0044c080_Item**>(self + 0x24b0);
    gp4::cdecl_<0x005daeba, void>(*reinterpret_cast<uint32_t**>(self + 0x24b4), count, 4, 0x0044c030);

    Unknown_0044c080_Vec pos;
    gp4::thiscall_<0x0044d290, int>(self, 0xe, 0);
    gp4::thiscall_<0x0044d290, int>(self, 7, 1);
    gp4::thiscall_<0x0044d290, int>(self, 0x17, 4);

    // ecx/edx as the loop leaves them: the liveness gate compares them on exit.
    uint32_t exitEcx = r->ecx;
    uint32_t exitEdx = r->edx;
    for (uint32_t i = 0; i < count; ++i) {
#define ITEM ((*reinterpret_cast<Unknown_0044c080_Item**>(self + 0x24b0)) + (*reinterpret_cast<uint32_t**>(self + 0x24b4))[i])
        Unknown_0044c080_Item* item = ITEM;
        uint8_t* object = item->Object00;
        if (object == 0) {
            gp4::Regs call = {};
            call.eax = reinterpret_cast<uint32_t>(item);
            call.ecx = item->Arg08;
            call.edx = (*reinterpret_cast<uint32_t**>(self + 0x24b4))[i] * 11;
            const uint32_t args[2] = { *reinterpret_cast<uint32_t*>(&item->Key10), item->Arg08 };
            gp4::call_regs_cdecl(item->Index04, call, args);
            exitEcx = call.ecx;
            exitEdx = call.edx;
            *reinterpret_cast<uint32_t*>(self + 0x24a0) = 0;
            continue;
        }
        uint32_t index = item->Index04;
        uint8_t* element = 0;
        if (index < *reinterpret_cast<uint32_t*>(object + 0x1b0)) {
            element = *reinterpret_cast<uint8_t**>(object + 0x1b4) + index * 0x34;
        }
#define RECORD (**reinterpret_cast<uint8_t***>(element + 8) + *reinterpret_cast<uint32_t*>(element + 0xc) * 0x14)
        float* value = reinterpret_cast<float*>(RECORD + 0x10);
        float saved = *value;
        *value = item->Value0c;
        gp4::thiscall_<0x0044c480, void>(element, 0x40u, static_cast<uint8_t>(
            *reinterpret_cast<float*>(RECORD + 0x10) < GP4_GLOBAL(float, 0x005f0428)));
        Unknown_0044c080_Matrix itemMatrix = ITEM->Matrix14;
        DAT_009fb3a0 = itemMatrix;
        gp4::thiscall_<0x0044d290, int>(self, 0x8f, ITEM->Flag54 != 0 ? 1 : 0);
        if ((*reinterpret_cast<uint32_t*>(RECORD) & 0x100) == 0) {
            gp4::thiscall_<0x00467e20, int>(*reinterpret_cast<uint8_t**>(object + 0x1f0)
                + *reinterpret_cast<uint32_t*>(element + 0x10) * 0x1cc, index);
        } else {
            Unknown_0044c080_Matrix world;
            if (*reinterpret_cast<uint8_t*>(object + 0x1f8) != 0) {
                if (*reinterpret_cast<uint32_t*>(element + 0x14) != 0) {
                    pos = *reinterpret_cast<Unknown_0044c080_Vec*>(
                        (*reinterpret_cast<uint8_t***>(element + 8))[1] + 8
                        + *reinterpret_cast<uint32_t*>(element + 0xc) * 0x3c);
                }
                Unknown_0044c080_Vec pos2 = pos;
                Unknown_0044c080_Matrix camera = *reinterpret_cast<Unknown_0044c080_Matrix*>(self + 0x1fd8);
                gp4::stdcall_<0x0055bdef, int>(&pos2, &pos2, &itemMatrix);
                gp4::stdcall_<0x0055bdef, int>(&pos, &pos, &camera);
                world = camera;
                world.m[12] = pos2.x - pos.x + world.m[12];
                world.m[13] = pos2.y - pos.y + world.m[13];
                world.m[14] = pos2.z - pos.z + world.m[14];
            } else {
                world = *reinterpret_cast<Unknown_0044c080_Matrix*>(self + 0x1fd8);
                world.m[12] = itemMatrix.m[12];
                world.m[13] = itemMatrix.m[13];
                world.m[14] = itemMatrix.m[14];
            }
            DAT_009fb3a0 = world;
            gp4::thiscall_<0x00467e20, int>(*reinterpret_cast<uint8_t**>(object + 0x1f0)
                + *reinterpret_cast<uint32_t*>(element + 0x10) * 0x1cc, index);
            DAT_009fb3a0 = itemMatrix;
        }
        *reinterpret_cast<float*>(RECORD + 0x10) = saved;
        float current = *reinterpret_cast<float*>(RECORD + 0x10);
        uint32_t* flags = reinterpret_cast<uint32_t*>(RECORD);
        if (current < GP4_GLOBAL(float, 0x005f0428)) {
            *flags = *flags | 0x40;
        } else {
            *flags = *flags & ~0x40u;
        }
        exitEcx = reinterpret_cast<uint32_t>(flags);
        exitEdx = *reinterpret_cast<uint32_t*>(element + 8);
    }
#undef ITEM
#undef RECORD

    r->ecx = exitEcx;
    r->edx = exitEdx;
    uint8_t slot = self[0x582];
    if (slot != 0xff) {
        *reinterpret_cast<uint32_t*>(self + slot * 8 + 0x674) = 1;
        count = 0;
        r->eax = slot;
        return;
    } else if ((self[0x442] & 0x80) != 0 || *reinterpret_cast<uint32_t*>(self + 0x6c) != 1) {
        r->ecx = (exitEcx & 0xffffff00u) | self[0xe74];
        r->edx = self[0xe74];
        self[0x582] = self[0xe74];
        self[self[0xe74] * 8 + 0x678] = 0xe;
        *reinterpret_cast<uint32_t*>(self + self[0xe74] * 8 + 0x674) = 1;
        count = 0;
        self[0xe74] = static_cast<uint8_t>(self[0xe74] + 1);
        r->eax = self[0xe74];
        return;
    }
    r->eax = (count & 0xffffff00u) | self[0x442];
    count = 0;
}
GP4_IMPL(0x0044c080, FUN_0044c080,
    "regs(eax:u32, ecx:ptr[0x24c0]:{0x34*8/4:i32{=0,1,2}, 0x6c:u32{=0,1}, 0x434*8/1:u8, 0x442:u8{0x80,0x00,0x01}, 0x574*8/1:u8{0xff,0xff,0,1,2}, 0x582:u8{0xff,0xff,0,1,2,0xe}, 0xe74:u8, "
    "0x1fd8*16/4:f32{=0.0,1.0,-1.0,0.5,3.25}, 0x24a8:u32{=0,1,2,3,3,3}, "
    "0x24b0:ptr[0x108]:{0:u32{=0}, 4:u32{=0x005b4f00}, 8:u32[0..100], 0xc*3/0x58:f32{=1.0,-1.0,0.0,2.5}, 0x10*3/0x58:f32{=1.0,-1.0,0.0,2.5}, 0x14*16/4:f32{=1.0,-1.0,0.0,2.0}, 0x54*3/0x58:u8{=0,1,5}, "
    "0x58:ptr[0x200]:{0x1b0:u32{=2}, 0x1b4:ptr[0x68]:{8:ptr[8]:{0:ptr[0x50]:{0*4/0x14:u32{=0,0x100,0x140,0x41,0x101}, 0x10*4/0x14:f32{=1.0,-1.0,0.0,2.5}}, 4:ptr[0x100]:{0*64/4:f32{=1.0,-1.0,0.0,2.0,7.5}}}, 0xc:u32[0..3], 0x10:u32[0..1], 0x14:u32{=1,2}, 0x3c:ptr[8]:{0:ptr[0x50]:{0*4/0x14:u32{=0,0x100,0x140,0x41,0x101}, 0x10*4/0x14:f32{=1.0,-1.0,0.0,2.5}}, 4:ptr[0x100]:{0*64/4:f32{=1.0,-1.0,0.0,2.0,7.5}}}, 0x40:u32[0..3], 0x44:u32[0..1], 0x48:u32{=1,2}}, 0x1f0:ptr[0x398]:{4:ptr[0x1c0]:{0x1ac:ptr[0x2060]:{4:u32[0..9], 8:ptr[16]:com=IDirect3DDevice8}, 0x1b8:ptr[0x40]:{0:u32{=0}}}, 0x24:u32[0..1000], 0x28:ptr[0x90]:{0x80*3/4:f32{=1.0,1.0,2.0}}, 0x130:u32{=0}, 0x13c:u32[0..1000], 0x140:u32[0..1000], 0x170:u32{=1,1,1,0}, 0x1d0:ptr[0x1c0]:{0x1ac:ptr[0x2060]:{4:u32[0..9], 8:ptr[16]:com=IDirect3DDevice8}, 0x1b8:ptr[0x40]:{0:u32{=0}}}, 0x1f0:u32[0..1000], 0x1f4:ptr[0x90]:{0x80*3/4:f32{=1.0,1.0,2.0}}, 0x2fc:u32{=0}, 0x308:u32[0..1000], 0x30c:u32[0..1000], 0x33c:u32{=1,1,1,0}},0x1f8:u8{=0,1}}, "
    "0x5c:u32[0..1], 0x60:u32[0..100], 0x6c*16/4:f32{=1.0,-1.0,0.0,2.0}, 0xc4*16/4:f32{=1.0,-1.0,0.0,2.0},"
    "0xb0:ptr[0x200]:{0x1b0:u32{=2}, 0x1b4:ptr[0x68]:{8:ptr[8]:{0:ptr[0x50]:{0*4/0x14:u32{=0,0x100,0x140,0x41,0x101}, 0x10*4/0x14:f32{=1.0,-1.0,0.0,2.5}}, 4:ptr[0x100]:{0*64/4:f32{=1.0,-1.0,0.0,2.0,7.5}}}, 0xc:u32[0..3], 0x10:u32[0..1], 0x14:u32{=1,2}, 0x3c:ptr[8]:{0:ptr[0x50]:{0*4/0x14:u32{=0,0x100,0x140,0x41,0x101}, 0x10*4/0x14:f32{=1.0,-1.0,0.0,2.5}}, 4:ptr[0x100]:{0*64/4:f32{=1.0,-1.0,0.0,2.0,7.5}}}, 0x40:u32[0..3], 0x44:u32[0..1], 0x48:u32{=1,2}}, 0x1f0:ptr[0x398]:{4:ptr[0x1c0]:{0x1ac:ptr[0x2060]:{4:u32[0..9], 8:ptr[16]:com=IDirect3DDevice8}, 0x1b8:ptr[0x40]:{0:u32{=0}}}, 0x24:u32[0..1000], 0x28:ptr[0x90]:{0x80*3/4:f32{=1.0,1.0,2.0}}, 0x130:u32{=0}, 0x13c:u32[0..1000], 0x140:u32[0..1000], 0x170:u32{=1,1,1,0}, 0x1d0:ptr[0x1c0]:{0x1ac:ptr[0x2060]:{4:u32[0..9], 8:ptr[16]:com=IDirect3DDevice8}, 0x1b8:ptr[0x40]:{0:u32{=0}}}, 0x1f0:u32[0..1000], 0x1f4:ptr[0x90]:{0x80*3/4:f32{=1.0,1.0,2.0}}, 0x2fc:u32{=0}, 0x308:u32[0..1000], 0x30c:u32[0..1000], 0x33c:u32{=1,1,1,0}},0x1f8:u8{=0,1}}, 0xb4:u32[0..1]}, "
    "0x24b4:ptr[0x14]:u32[0..2]}, edx:u32) -> (eax, ecx, edx)")
