#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004f46d0_Matrix {
    uint32_t M[16];
};
struct Unknown_004f46d0_Big {
    uint8_t Pad00[0x38];
    uint32_t Field38;
    uint8_t Pad3c[0xa0 - 0x3c];
};
struct Unknown_004f46d0_Record {
    uint32_t Field00;
    uint32_t Field04;
    uint32_t Field08;
    uint8_t Flag0c;
    uint8_t Flag0d;
    uint8_t Pad0e[0x18 - 0x0e];
    int32_t Handle18;
    uint32_t Field1c;
};
struct Unknown_004f46d0 {
    uint8_t Pad00[0x14];
    int32_t* Count14;
    int32_t* First18;
    uint8_t Pad1c[0x194 - 0x1c];
    void* Object194;
    uint8_t Pad198[0x1fc - 0x198];
    uint8_t* Flags1fc;
    uint8_t* Flags200;
    uint8_t Pad204[0x20c - 0x204];
    uint8_t* Flags20c;
    Unknown_004f46d0_Matrix* Matrices210;
    uint8_t* Flags214;
    Unknown_004f46d0_Big* Items218;
    uint8_t Pad21c[0x224 - 0x21c];
    int32_t Count224;
    uint8_t Pad228[0x650 - 0x228];
    Unknown_004f46d0_Record* Records650;
    uint8_t Pad654[0x658 - 0x654];
    uint32_t* Table658;
    uint8_t Pad65c[0x664 - 0x65c];
    uint8_t* Flags664;
};
#pragma pack(pop)

// Releases one slot group: clears its flags and resets every entry of its range (matrix to
// identity, record to empty), releasing the handle each record holds through 0x004e3620.
// FUNCTION: GP4 0x004f46d0
uint64_t __fastcall FUN_004f46d0(Unknown_004f46d0* self, void* /*edx*/, int32_t index)
{
    if (self->Flags1fc[index] != 0) {
        --self->Count224;
    }
    self->Flags1fc[index] = 0;
    self->Flags200[index] = 0;
    self->Table658[index] = 0;
    int32_t i = self->First18[index];
    int32_t end = self->Count14[index] + i;
    if (i >= end) {
        return (static_cast<uint64_t>(static_cast<uint32_t>(end)) << 32) | reinterpret_cast<uint32_t>(self->Count14);
    }
    for (; i < self->Count14[index] + self->First18[index]; ++i) {
        self->Flags20c[i] = 0;
        self->Flags214[i] = 0;
        self->Items218[i].Field38 = 0;
        uint32_t* m = self->Matrices210[i].M;
        m[15] = 0x3f800000;
        m[10] = 0x3f800000;
        m[5] = 0x3f800000;
        m[0] = 0x3f800000;
        m[3] = 0;
        m[2] = 0;
        m[1] = 0;
        m[7] = 0;
        m[6] = 0;
        m[4] = 0;
        m[11] = 0;
        m[9] = 0;
        m[8] = 0;
        m[14] = 0;
        m[13] = 0;
        m[12] = 0;
        if (self->Records650[i].Handle18 != -1) {
            gp4::thiscall_<0x004e3620, int>(self->Object194, self->Records650[i].Handle18);
        }
        self->Records650[i].Field1c = 0;
        self->Records650[i].Handle18 = -1;
        self->Records650[i].Field00 = 0;
        self->Records650[i].Field04 = 0;
        self->Records650[i].Field08 = 0;
        self->Records650[i].Flag0c = 1;
        self->Records650[i].Flag0d = 0;
        self->Records650[i].Handle18 = -1;
        self->Records650[i].Field1c = 0;
        self->Flags664[i] = 0;
    }
    // A caller reads edx: the original leaves the range-start array pointer there.
    end = self->Count14[index] + self->First18[index];
    return (static_cast<uint64_t>(reinterpret_cast<uint32_t>(self->First18)) << 32) | static_cast<uint32_t>(end);
}
GP4_IMPL(0x004f46d0, FUN_004f46d0, "thiscall(ptr[0x668]:{0x14:ptr[0x20]:u32[0..3], 0x18:ptr[0x20]:u32[0..3], 0x194:ptr[0x40]:{0x30:u32{=0}}, 0x1fc:ptr[0x10]:u8{0,1}, 0x200:ptr[0x10]:bytes, 0x20c:ptr[0x10]:bytes, 0x210:ptr[0x200]:bytes, 0x214:ptr[0x10]:bytes, 0x218:ptr[0x400]:bytes, 0x224:u32, 0x650:ptr[0x100]:{0x18*8/0x20:u32{0xffffffff,1}}, 0x658:ptr[0x20]:bytes, 0x664:ptr[0x10]:bytes}, i32[0..3]) -> i64")
