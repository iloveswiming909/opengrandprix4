#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004d99e0 {
    uint8_t Unknown00[4];
    void* Object;                 // +0x04
    uint8_t Unknown08[0x30];
    int32_t Count;                // +0x38
    uint8_t Unknown3c[8];
    uint8_t* ItemRecords;         // +0x44: stride 0x88, argument at +8
    uint8_t* ResetRecords;        // +0x48: 14 records of 0xa0 bytes
    uint8_t Unknown4c[0x20];
    void* Field6c;                // +0x6c
};
#pragma pack(pop)

#define DAT_00a94ba4 GP4_GLOBAL(uint8_t, 0x00a94ba4)
#define g_nCrewSys_FrameDeltaMs GP4_GLOBAL(int32_t, 0x00a96a88)
#define g_bCrewSys_TimeWentBackwards GP4_GLOBAL(uint8_t, 0x00a96a8c)
#define DAT_00a96a8d GP4_GLOBAL(uint8_t, 0x00a96a8d)
#define DAT_00a96a8e GP4_GLOBAL(uint8_t, 0x00a96a8e)
#define DAT_00a96a8f GP4_GLOBAL(uint8_t, 0x00a96a8f)
#define DAT_00a96a90 GP4_GLOBAL(uint8_t, 0x00a96a90)
#define DAT_00a96a94 GP4_GLOBAL(uint32_t, 0x00a96a94)
#define DAT_00a96a98 GP4_GLOBAL(uint32_t, 0x00a96a98)
#define DAT_00a96a9c GP4_GLOBAL(uint32_t, 0x00a96a9c)
#define DAT_00a96aa0 GP4_GLOBAL(uint32_t, 0x00a96aa0)
#define DAT_00a96aa4 GP4_GLOBAL(uint8_t, 0x00a96aa4)
#define DAT_00aa1b56 GP4_GLOBAL(int8_t, 0x00aa1b56)

// FUNCTION: GP4 0x004d99e0
int __fastcall FUN_004d99e0(Unknown_004d99e0* self, void* /*edx*/) {
    if (g_bCrewSys_TimeWentBackwards != 0) {
        switch (DAT_00a96a8d) {
        case 0:
            if (DAT_00a96a8e == 0) {
                DAT_00a96a8e = 1;
            }
            break;
        case 1:
            DAT_00a96a8e = 0;
            gp4::thiscall_<0x004dd490, int>(self,
                (int32_t)(DAT_00a96a98 - (uint32_t)g_nCrewSys_FrameDeltaMs),
                (int32_t)DAT_00a96a98);
            DAT_00a96a94 = DAT_00a96a98;
            break;
        case 2:
            gp4::cdecl_<0x004dc1d0, void>(&DAT_00a94ba4);
            gp4::thiscall_<0x004e8ae0, int>(self->Field6c);
            DAT_00a96a9c = DAT_00a96a98;
            DAT_00a96aa0 = 0;
            gp4::thiscall_<0x004dcbd0, int>(self, (int32_t)DAT_00a96a98);
            gp4::thiscall_<0x004d8c30, void>(self);
            DAT_00a96a90 = 1;
            for (int32_t offset = 0; offset < 0xdc0; offset += 0xa0) {
                self->ResetRecords[offset] = 0;
                self->ResetRecords[offset + 2] = 0x3f;
            }
            gp4::thiscall_<0x004fc4b0, int>(self->Object);
            gp4::thiscall_<0x004f4860, int>(self->Object, 0);
            if (*(void**)((uint8_t*)self->Object + 0xcc) != 0 && DAT_00a96a98 != DAT_00a96a9c) {
                void* handler = *(void**)((uint8_t*)self->Object + 0xcc);
                gp4::thiscall_<0x004e4e20, int>(handler);
                handler = *(void**)((uint8_t*)self->Object + 0xcc);
                gp4::thiscall_<0x004e4e90, int>(handler);
            }
            DAT_00a96a8f = 1;
            gp4::thiscall_<0x004dd1f0, int>(self);
            DAT_00a96a8f = 0;
            DAT_00a96a8d = 0;
            DAT_00a96aa4 = 1;
            DAT_00a96a94 = DAT_00a96a98;
            break;
        }
    }

    gp4::thiscall_<0x004d9cc0, int>(self, g_nCrewSys_FrameDeltaMs);
    gp4::thiscall_<0x004f58a0, int>(self->Object);

    for (int32_t index = 0, offset = 0; index < self->Count; ++index, offset += 0x88) {
        uint32_t value;
        int32_t elapsed = (int32_t)((uint32_t)g_nCrewSys_FrameDeltaMs * 1000u);
        if (DAT_00aa1b56 <= 0) {
            value = 0x3f800000;
        }
        else {
            value = *(uint32_t*)(self->ItemRecords + offset + 8);
        }
        gp4::thiscall_<0x004f5220, int>(self->Object, index, elapsed, (int32_t)value);
    }
    return gp4::thiscall_<0x004f55d0, int>(self->Object, 0);
}
GP4_IMPL(0x004d99e0, FUN_004d99e0,
         "thiscall(ptr[0x100]:{4:ptr[0x670]:{0x18:ptr[0x10]:i32[0..0x10], 0x30:i32{=0}, 0x54:i32{=0}, 0xcc:i32{=0}, 0x1fc:ptr[0x10]:u8{=0}, 0x668:i32{=0}}, 0x38:i32[0..4], 0x44:ptr[0x300]:{0:u8{=0}, 0x88:u8{=0}, 0x110:u8{=0}, 0x198:u8{=0}}, 0x48:ptr[0xdc0]:bytes, 0x68:i32{=0}, 0x6c:ptr[0x20]:{0:u32[0..0x10], 0xc:ptr[0x20]:bytes}}) -> i32; gfields={0x00a94bac:i32{=0}, 0x00a96a88:i32[-10..40], 0x00a96a8c:u8{=0,1}, 0x00a96a8d:u8{=0,1,2,3}, 0x00a96a8e:u8{=0,1}, 0x00a96a98:i32[-10..80], 0x00a9f520:i32{=0}, 0x00a9f524:i32{=0}, 0x00aa1b54:u8{=0,1}, 0x00aa1b56:u8{=0,1,0x80}}")
