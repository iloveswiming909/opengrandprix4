#include <gp4/gp4.h>
#include <gp4/types/Class_005fa850.h>

typedef void(__fastcall* SlotFn)(Class_005fa850*, void*);
typedef void(__fastcall* GadgetFn)(void*, void*, int32_t);

// Per-frame update of a menu video item: optionally calls virtual slot +0x64, updates the embedded
// Bink video, then on a new frame dispatches by the id at +0x238 (0x10000000 bit selects the holder
// table at 0x00b35afc, else the gadget table at 0x00b3d52c; calls 0x005c09f0 or gadget slot +0x6c).
// FUNCTION: GP4 0x005d4240
void __fastcall MenuVideoItem_Update(Class_005fa850* self) {
    if (GP4_GLOBAL(uint8_t, 0x00b4764a) == 0) {
        const uint32_t* vt = *reinterpret_cast<const uint32_t* const*>(self);
        ((SlotFn)vt[0x64 / 4])(self, 0);
    }
    uint8_t newFrame = gp4::thiscall_<0x005da240, uint8_t>(&self->member_0e0);
    if (newFrame == 0) {
        return;
    }
    uint32_t id = GP4_FIELD(uint32_t, self, 0x238);
    if (id == 0) {
        return;
    }
    int32_t arg = self->field_28;
    if ((id & 0x10000000u) != 0) {
        void* holder = *(void* const*)(uintptr_t)(id * 4u - 0x3f4ca504u);
        gp4::Regs r = {};
        r.ecx = reinterpret_cast<uint32_t>(holder);
        r.eax = id;
        r.edx = 0;
        const uint32_t args[1] = {static_cast<uint32_t>(arg)};
        gp4::call_regs_stdcall(0x005c09f0, r, args);
        return;
    }
    void* gadget = *(void* const*)(uintptr_t)(id * 4u + 0x00b3d52cu);
    const uint32_t* vt = *reinterpret_cast<const uint32_t* const*>(gadget);
    ((GadgetFn)vt[0x6c / 4])(gadget, 0, arg);
}
GP4_IMPL(0x005d4240, MenuVideoItem_Update, "thiscall(ptr[0x2c4]:{*bytes, 0:u32{=0x005fa850}, 0x238:u32{=0,1,2,0x10000000,0x10000001}}) -> void; gfields={0x00b4764a:u8{=0,1}, 0x00b3d530*2/4:ptr[0x2c4]:{*bytes, 0:u32{=0x005fa850}}, 0x00b35afc*2/4:u32}; model=0x5da240+0x5cebf0+0x5cee70+0x5c09f0")
