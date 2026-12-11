#include <gp4/gp4.h>
#include <gp4/types/Class_005f0d3c.h>

#pragma pack(push, 1)
struct Unknown_004cb050_Vec {
    uint8_t Unknown00[4];
    void* Items04;
    uint8_t Unknown08[4];
    int32_t Count0c;
};
#pragma pack(pop)

// Copies up to 16 entries from the pointer vector at +8 into the 0x14-byte records at +0x1578 (byte and
// dword fields picked out of each source item), then releases the vector through FUN_004e44b0.
// FUNCTION: GP4 0x004cb050
void __fastcall FUN_004cb050(Class_005f0d3c* self, void* /*edx*/) {
    uint8_t* base = (uint8_t*)self;
    for (int i = 0; i < 16; i++) {
        base[0x157a + i * 0x14] = 0;
    }
    Unknown_004cb050_Vec* vec = (Unknown_004cb050_Vec*)self->field_008;
    if (vec == nullptr) {
        return;
    }
    int count = vec->Count0c;
    if (count <= 0) {
        return;
    }
    for (int i = 0; i < count; i++) {
        uint8_t* item = nullptr;
        gp4::thiscall_<0x004e4510, int>(vec, i, (uint8_t**)&item);
        if (item != nullptr) {
            uint8_t* rec = base + 0x1578 + i * 0x14;
            rec[0] = item[0];
            rec[3] = item[0x18];
            *(uint32_t*)(rec + 4) = *(uint32_t*)(item + 8);
            *(uint32_t*)(rec + 8) = *(uint32_t*)(item + 0xc);
            *(uint32_t*)(rec + 0xc) = *(uint32_t*)(item + 0x10);
            rec[2] = item[0x14];
            rec[2] = (uint8_t)(item[0x20] << 7) + item[0x14];
            rec[1] = item[4];
            rec[0x10] = item[0x1c];
        }
    }
    gp4::thiscall_<0x004e44b0, int>(vec);
}
GP4_IMPL(0x004cb050, FUN_004cb050, "thiscall(ptr[0x1600]:{8:nptr[0x10]:{4:ptr[0x100]:{0*16/4:nptr[0x30]:bytes}, 0xc:i32[-1..8]}}) -> void")
