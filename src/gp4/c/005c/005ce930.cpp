#include <gp4/gp4.h>
#include <gp4/types/Class_005fa138.h>

// Slot 8 (+0x20) of the gadget vtable, called with (index, value, 0).
struct GadgetSlots_005ce930 {
    virtual void Slot00() = 0;  virtual void Slot01() = 0;  virtual void Slot02() = 0;  virtual void Slot03() = 0;
    virtual void Slot04() = 0;  virtual void Slot05() = 0;  virtual void Slot06() = 0;  virtual void Slot07() = 0;
    virtual void SetSlotValue(int index, uint32_t value, int extra) = 0;
};

// Switches the gadget to state `state` (handler table at +0x9c, current state at +0x4c) and runs
// the enter/leave handlers through 0x005c3b60, 0x005c3cf0 and 0x005c3aa0.
// FUNCTION: GP4 0x005ce930
void __fastcall FUN_005ce930(Class_005fa138* self, void* /*edx*/, int state, uint32_t arg, uint8_t flag, uint8_t value9a) {
    bool toFour = false;
    if (state == 0xc && (self->field_4c == 4 || self->field_4c == 5))
        toFour = true;
    int i = 0;
    if (self->field_3c != 0 && self->field_40 != 0 && state == 9) {
        self->field_40 = 0;
        self->field_44 = 1;
    }
    if (self->field_44 == 0 && self->field_3c != 0 && state == 9) {
        self->field_40 = 1;
    } else {
        void* cur = (void*)(uintptr_t)self->field_9c[self->field_4c];
        if (cur != 0 && (int)self->field_4c != state)
            gp4::thiscall_<0x005c3b60, int>(cur);
        self->field_4c = state;
        void* next = (void*)(uintptr_t)self->field_9c[state];
        if (next != 0)
            gp4::thiscall_<0x005c3cf0, int>(next, arg);
        if (flag != 0) {
            void* h = (void*)(uintptr_t)self->field_9c[self->field_4c];
            if (h != 0)
                gp4::thiscall_<0x005c3aa0, int>(h, self, 1);
        }
        void* h2 = (void*)(uintptr_t)self->field_9c[self->field_4c];
        if (h2 != 0)
            gp4::thiscall_<0x005c3aa0, int>(h2, self, 0);
        GadgetSlots_005ce930* g = (GadgetSlots_005ce930*)self;
        if (self->field_4c == 0xb && self->field_9c[11] == 0) {
            const uint32_t* p = &self->field_54[0];
            do {
                g->SetSlotValue(i, (*p & 0xffffff) + 0x44000000, 0);
                i++;
                p++;
            } while (i < 4);
        } else if (self->field_4c == 0xc && self->field_9c[12] == 0) {
            const uint32_t* p = &self->field_54[0];
            do {
                g->SetSlotValue(i, *p, 0);
                i++;
                p++;
            } while (i < 4);
        }
    }
    self->field_9a = value9a;
    if (state == 5 && self->field_d0[3] != 0)
        gp4::thiscall_<0x005d1fa0, int>(self->field_d0[3], 0, 1);
    if (toFour) {
        self->field_4c = 4;
        if (self->field_9c[4] != 0)
            gp4::thiscall_<0x005c3aa0, int>((void*)(uintptr_t)self->field_9c[4], self, 1);
    }
}
GP4_IMPL(0x005ce930, FUN_005ce930, "thiscall(ptr[0x100]:{0:ptr[0x40]:{0x20:u32{=0x005a8350}}, 0x3c:u32{=0,1}, 0x40:u32{=0,1}, 0x44:u32{=0,1}, 0x4c:i32[0..12], 0x9c*13/4:nptr[0x40]:{0x8:u8{=0}, 0x10:u32{=0}, 0x1c:u32{=0,1}}, 0xdc:ptr[0x20]:{0xc:u32{=0}}}, i32{=0,4,5,9,0xb,0xc}, u32, u8{=0,1}, u8) -> void")
