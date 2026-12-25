#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_4d5bf0 {
    uint8_t Unknown00[0x0c];
    uint8_t Unknown0c;
    uint8_t Unknown0d;
    uint8_t Unknown0e[0x12c - 0x0e];
    uint8_t Unknown12c;
    uint8_t Unknown12d;
    uint8_t Unknown12e;
    uint8_t Unknown12f;
    uint8_t Unknown130;
    uint8_t Unknown131[3];
    int32_t Unknown134;
    int32_t Unknown138;
    uint8_t Unknown13c[0x148 - 0x13c];
    uint8_t Unknown148;
    uint8_t Unknown149[3];
    void* Unknown14c;
};
#pragma pack(pop)

// FUNCTION: GP4 0x004d5bf0
int __fastcall FUN_004d5bf0(Unknown_4d5bf0* self) {
    gp4::cdecl_<0x005ae990, void>();
    if (self->Unknown14c == nullptr) {
        return 2;
    }
    if (self->Unknown0d == 0) {
        return 0xc;
    }
    if (self->Unknown0c == 1) {
        int first = self->Unknown134;
        int second = self->Unknown138;
        gp4::cdecl_<0x005ae990, void>();
        uint32_t a = gp4::thiscall_<0x004d6030, uint32_t>(self, 1, first);
        uint32_t b = gp4::thiscall_<0x004d5d50, uint32_t>(self, 1, first);
        bool low = a < b / 5 + b;
        uint32_t c = gp4::thiscall_<0x004d6030, uint32_t>(self, 0, second);
        uint32_t d = gp4::thiscall_<0x004d5d50, uint32_t>(self, 0, second);
        if (c < (d >> 1) + d) {
            self->Unknown130 = 1;
        } else {
            self->Unknown130 = 0;
        }
        if (low || self->Unknown148 == 1) {
            self->Unknown12f = 1;
        } else {
            self->Unknown12f = 0;
        }
        self->Unknown12e = 0;
    } else {
        gp4::cdecl_<0x005ae990, void>();
        int a = gp4::thiscall_<0x004d5d50, int>(self, 1, 0x10);
        int b = gp4::thiscall_<0x004d5d50, int>(self, 0, 0x10);
        if (((uint32_t)(b + a) & 0xffffffe0u) > 0xc80) {
            self->Unknown12e = 1;
        } else {
            self->Unknown12e = 0;
        }
    }
    self->Unknown12c = 1;
    if (self->Unknown134 < 0x1e) {
        self->Unknown12f = 0;
        self->Unknown134 = 0;
    }
    gp4::thiscall_<0x004d59a0, int>(self, (int)self->Unknown12f, (int)self->Unknown130,
                                    (int)self->Unknown148, (int)self->Unknown12e,
                                    (int)(self->Unknown134 == 0), (int)(self->Unknown138 == 0),
                                    (int)(self->Unknown148 == 0));
    return 0;
}
GP4_IMPL(0x004d5bf0, FUN_004d5bf0, "thiscall(ptr[0x150]:{0x0c:u8{=0,1}, 0x0d:u8{=0,1,1,1}, 0x134:i32{=0,1,2,0x1d,0x1e}, 0x138:i32{=0,1,2}, 0x148:u8{=0,1,2}, 0x14c:nptr[0x10]:{0:ptr[0x140]:{0x2c:u32{=0x005a8270},0x38:u32{=0x005a82a0},0x3c:u32{=0x005a82b0},0x78:u32{=0x005a8270},0x80:u32{=0x005a8270,0x005a82b0},0x84:u32{=0x005a9d40,0x005a9d40,0x005a9d40,0x005a8350},0x8c:u32{=0x005a82a0},0x90:u32{=0x005a82a0},0x94:u32{=0x005a9d30},0x98:u32{=0x005a9d30},0x9c:u32{=0x005a82a0},0xa0:u32{=0x005a82a0},0xa4:u32{=0x005a82a0},0xbc:u32{=0x005cb680},0xf8:u32{=0x005a8350},0x100:u32{=0x005a8350},0x138:u32{=0x005cb680}}}}) -> i32; maxinsn=40000000; wall=1800")
