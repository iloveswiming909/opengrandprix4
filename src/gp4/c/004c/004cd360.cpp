#include <gp4/gp4.h>

typedef int32_t(__fastcall* VCall3)(void* obj, void* edx, int32_t a, int32_t b, uint16_t* c);
typedef int32_t(__fastcall* VCallGet)(void* obj, void* edx, int32_t a, int32_t* b, uint16_t* c);
typedef int32_t(__fastcall* VCall1)(void* obj, void* edx, int32_t a);
typedef int32_t(__fastcall* VCall0)(void* obj, void* edx);

static inline void* VSlot(void* obj, uint32_t off) {
    return *reinterpret_cast<void**>(*reinterpret_cast<uint8_t**>(obj) + off);
}

// Per-frame update of the renderer's sound-voice helper: applies the pending bit masks at +0x110 and
// at [[+0x68]+0x68]+0xa4 through the voice table at +0x108, then, when that table has entries and the
// current voice (+0x10c) is no longer playing, fetches the next one, starts it and fills in its settings.
// FUNCTION: GP4 0x004cd360
int32_t __fastcall FUN_004cd360(uint8_t* self, void* /*edx*/) {
    uint16_t a;
    int32_t b;
    uint32_t out;
    void* table = GP4_FIELD(void*, self, 0x108);
    uint32_t pending = GP4_FIELD(uint32_t, self, 0x110);
    if (pending != 0) {
        uint32_t bit = 1;
        for (int32_t i = 1; i <= 0x20; i++) {
            if ((GP4_FIELD(uint32_t, self, 0x110) & bit) != 0) {
                reinterpret_cast<VCall3>(VSlot(GP4_FIELD(void*, self, 0x108), 0x14))(GP4_FIELD(void*, self, 0x108), nullptr, i, 2, &a);
            }
            bit += bit;
        }
        GP4_FIELD(uint32_t, self, 0x110) = 0;
    }
    uint8_t* p = GP4_FIELD(uint8_t*, GP4_FIELD(uint8_t*, self, 0x68), 0x68);
    if (p != nullptr) {
        uint32_t mask = GP4_FIELD(uint32_t, p, 0xa4);
        if (mask != 0) {
            uint32_t bit = 1;
            for (int32_t i = 1; i <= 0x20; i++) {
                if ((mask & bit) != 0) {
                    void* t = GP4_FIELD(void*, self, 0x108);
                    reinterpret_cast<VCall3>(VSlot(t, 0x14))(t, nullptr, i, 1, &a);
                }
                bit += bit;
            }
        }
    }
    table = GP4_FIELD(void*, self, 0x108);
    if (GP4_FIELD(uint16_t, table, 4) == 0) return 0;
    uint16_t cur = GP4_FIELD(uint16_t, self, 0x10c);
    if (cur != 0xffff) {
        if (gp4::thiscall_<0x005a7740, uint8_t>(GP4_FIELD(void*, self, 0x7c), cur) != 0) return 0;
    }
    table = GP4_FIELD(void*, self, 0x108);
    reinterpret_cast<VCallGet>(VSlot(table, 8))(table, nullptr, 0, &b, &a);
    if (b == 0) return 0;
    table = GP4_FIELD(void*, self, 0x108);
    reinterpret_cast<VCall1>(VSlot(table, 4))(table, nullptr, 0);
    table = GP4_FIELD(void*, self, 0x108);
    reinterpret_cast<VCall0>(VSlot(table, 0x1c))(table, nullptr);
    int32_t idx = 0;
    if (a == 2) idx = 0x13;
    idx += b;
    uint16_t id = GP4_FIELD(uint16_t, self, 0x80 + idx * 4);
    GP4_FIELD(uint16_t, self, 0x10c) = id;
    gp4::thiscall_<0x005a7460, int32_t>(GP4_FIELD(void*, self, 0x7c), id, 0);
    gp4::thiscall_<0x005a7680, int32_t>(GP4_FIELD(void*, self, 0x7c), GP4_FIELD(uint16_t, self, 0x10c), 0);
    gp4::thiscall_<0x005a7700, int32_t>(GP4_FIELD(void*, self, 0x7c), GP4_FIELD(uint16_t, self, 0x10c), &out);
    gp4::thiscall_<0x005a7540, int32_t>(GP4_FIELD(void*, self, 0x7c), GP4_FIELD(uint16_t, self, 0x10c), out);
    gp4::thiscall_<0x005a7770, int32_t>(GP4_FIELD(void*, self, 0x7c), GP4_FIELD(uint16_t, self, 0x10c));
    return 0;
}
GP4_IMPL(0x004cd360, FUN_004cd360, "thiscall(ptr[0x120]:{0x68:ptr[0x100]:{0x68:nptr[0xb0]:{0xa4:u32}}, 0x7c:ptr[0x10]:{4:nptr[0x20]:{8:ptr[0x20]:{0:u32{=0x005f9a10}, 6:u16[0..8], 8:ptr[0x40]:{0*16/4:u32{=0}}, 0xc:ptr[8]:bytes}}}, 0x80*25/4:u32{=0,1,2,3,4}, 0x108:ptr[0x10]:{0:u32{=0x005f9a10}, 4:u16{=0,1,3}, 6:u16{=0x20}, 8:ptr[0x80]:u32{=0,1,2,3,5}, 0xc:ptr[0x40]:u16{=0,1,2}}, 0x10c:u16{=0,0xffff,3}, 0x110:u32}) -> i32")
