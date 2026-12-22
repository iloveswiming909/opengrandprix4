#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_00485ae0Item {
    uint8_t Unknown00[0x24];
    int32_t Kind24;
    uint8_t Unknown28[8];
    int32_t Amount30;
    uint8_t Unknown34[0xc];
};
struct Unknown_00485ae0Inner {
    uint8_t Unknown00[0x170];
    uint32_t Count170;
    Unknown_00485ae0Item* Items174;
};
struct Unknown_00485ae0Obj {
    uint8_t Unknown00[0x1f0];
    Unknown_00485ae0Inner* Inner1f0;
};
struct Unknown_00485ae0 {
    uint8_t Unknown00[4];
    Unknown_00485ae0Obj* Slots[1];
};
#pragma pack(pop)

static inline int32_t FloatToInt(const gp4::x87::Ext& value) {
    gp4::Regs c = {};
    c.st_in = 1;
    gp4::x87::set_in_st(c, 0, value);
    gp4::call_regs(0x005daabc, c);
    return static_cast<int32_t>(c.eax);
}

// Scales a float by a per-slot quantity: with kind -1 the lesser of a (a = FUN_00458270 total) and
// b * scale (b = FUN_004582c0 total), otherwise b * (sum of items of that kind / sum of all) * scale; the
// result is converted by the CRT float-to-int. An empty slot converts the constant at 0x005f0420.
// FUNCTION: GP4 0x00485ae0
int32_t __fastcall SlotItem_ScaleAmount(Unknown_00485ae0* self, void* /*edx*/, int32_t slot, float scale, int32_t kind) {
    using namespace gp4::x87;
    Unknown_00485ae0Obj* obj = self->Slots[slot];
    if (obj == nullptr) {
        return FloatToInt(ext_f32(GP4_GLOBAL(float, 0x005f0420)));
    }
    uint32_t total = gp4::thiscall_<0x00458270, uint32_t>(obj);
    float totalF = narrow_f32(ext_i64(static_cast<int64_t>(total)));
    uint32_t other = gp4::thiscall_<0x004582c0, uint32_t>(obj);
    Ext b = ext_i64(static_cast<int64_t>(other));
    if (kind == -1) {
        Ext prod = b * ext_f32(scale);
        if ((fcom(ext_f32(totalF), prod) & 0x4100) != 0) {
            return FloatToInt(prod);
        }
        return FloatToInt(ext_f32(totalF));
    }
    Unknown_00485ae0Inner* inner = obj->Inner1f0;
    uint32_t sum = 0;
    uint32_t match = 0;
    uint32_t n = inner->Count170;
    if (n != 0) {
        const Unknown_00485ae0Item* it = inner->Items174;
        do {
            uint32_t v = static_cast<uint32_t>(it->Amount30);
            sum += v;
            if (it->Kind24 == kind) match += v;
            it++;
        } while (--n != 0);
    }
    Ext q = ext_i64(static_cast<int64_t>(match)) / ext_i32(static_cast<int32_t>(sum));
    return FloatToInt((b * q) * ext_f32(scale));
}
GP4_IMPL(0x00485ae0, SlotItem_ScaleAmount, "thiscall(ptr[0x20]:{4*4/4:nptr[0x800]:{0x1ec:u32[0..3], 0x1f0:ptr[0x760]:{*bytes, 0x14c*4/0x1cc:u32{0,1,2,3}, 0x170:u32[0..4], 0x174:ptr[0x140]:{*bytes, 0x24*4/0x40:u32{=0,1}, 0x30*4/0x40:u32[0..100]}}}}, i32[0..3], f32[0..4], i32{=-1,0,1}) -> i32")
