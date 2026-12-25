#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00458740_Owner {
    uint32_t* Flags0;   // array of 0x14-byte records, flag dword at +0
    uint8_t Unknown04[0xc];
    uint32_t* Next10;   // array of 0x10-byte records, next index at +4
};
struct Unknown_00458740_Rec {
    uint8_t Unknown00[8];
    Unknown_00458740_Owner* Owner8;
    uint32_t Index0c;
    uint8_t Unknown10[0x24];
};
struct Unknown_00458740 {
    uint8_t Unknown00[0x1b0];
    uint32_t Count1b0;
    Unknown_00458740_Rec* Recs1b4;   // 0x34-byte records
    uint8_t* Masks1b8;               // 0x14-byte records, 64-bit mask at +8
    uint8_t Unknown1bc[0xc];
    int32_t* Keys1c8;                // 0x10-byte records, key dword at +0
};
#pragma pack(pop)

// FUNCTION: GP4 0x00458740
void __fastcall FUN_00458740(Unknown_00458740* self, void* /*edx*/, int /*a1*/, uint32_t maskLo, uint32_t maskHi, int /*a4*/) {
    uint32_t count = self->Count1b0;
    uint32_t i = 0;
    if (count != 0) {
        do {
            if (*reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(self->Keys1c8) + i * 0x10) == -1) {
                uint32_t* m = reinterpret_cast<uint32_t*>(self->Masks1b8 + i * 0x14);
                uint32_t lo = m[2];
                uint32_t hi = m[3];
                if ((lo | hi) != 0 && ((lo & maskLo) | (hi & maskHi)) == 0) {
                    if (static_cast<int32_t>(i * 0x10) < 0 || static_cast<int32_t>(i) >= static_cast<int32_t>(count)) {
                        for (int32_t j = 0; j < static_cast<int32_t>(self->Count1b0); j++) {
                            Unknown_00458740_Rec* r = &self->Recs1b4[j];
                            uint32_t* f = reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(r->Owner8->Flags0) + r->Index0c * 0x14);
                            *f |= 0x10;
                        }
                    } else {
                        uint32_t idx = i;
                        do {
                            Unknown_00458740_Rec* r = &self->Recs1b4[idx];
                            uint32_t* f = reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(r->Owner8->Flags0) + r->Index0c * 0x14);
                            *f |= 0x10;
                            r = &self->Recs1b4[idx];
                            idx = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(r->Owner8->Next10) + r->Index0c * 0x10 + 4);
                        } while (idx != 0xffffffffu);
                    }
                }
            }
            count = self->Count1b0;
            i++;
        } while (i < count);
    }
}
GP4_IMPL(0x00458740, FUN_00458740, "thiscall(ptr[0x1d0]:{0x1b0:u32[0..4], 0x1b4:ptr[0x200]:{8*2/0x34:ptr[0x40]:{0:ptr[0x100]:bytes, 0x10:ptr[0x80]:{4*8/16:i32{=-1,-1,-1,2}}}, 0x70:ptr[0x40]:{0:ptr[0x100]:bytes, 0x10:ptr[0x80]:{4*8/16:i32{=-1}}}, 0xa4*3/0x34:ptr[0x40]:{0:ptr[0x100]:bytes, 0x10:ptr[0x80]:{4*8/16:i32{=-1,-1,-1,2}}}, 0xc*6/0x34:u32[0..3]}, 0x1b8:ptr[0x80]:{8*6/0x14:u32{0,0,1,2,4}, 0xc*6/0x14:u32{0,0,1,2}}, 0x1c8:ptr[0x80]:{0*6/16:i32{-1,-1,-1,3}}}, i32, u32{0,1,2,4,0xff}, u32{0,1,2}, i32) -> void")
