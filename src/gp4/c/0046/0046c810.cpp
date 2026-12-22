#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Object_0046c810 {
    void** Vtable00;
};
struct Slot_0046c810 {
    uint32_t Arg0_00;
    uint32_t Arg1_04;
    uint32_t Arg2_08;
    int32_t State0c;   // -1 = idle, 0 = first phase, 1 = second phase
    uint32_t Timer10;
    uint32_t Unknown14;
};
struct Unknown_0046c810 {
    uint8_t Unknown00[4];
    Object_0046c810* First04;
    Object_0046c810* Second08;
    uint8_t Unknown0c[0x28 - 0xc];
    uint32_t Duration28;
    uint32_t Duration2c;
    Slot_0046c810 Slots30[50];
};
#pragma pack(pop)

typedef void(__fastcall* Trigger_t)(Object_0046c810*, void*, int32_t, int32_t, int32_t);

static void trigger(Object_0046c810* obj, const Slot_0046c810& s) {
    gp4::thiscall_<0x00457a90, int32_t>(obj, s.Arg0_00, s.Arg1_04, s.Arg2_08, -1);
    reinterpret_cast<Trigger_t>(obj->Vtable00[4])(obj, nullptr, -1, 0, 0);
}

// Advances the 50 timed slots by `elapsed`: slots in phase 0 fire on the first object until Duration28 passes, then
// phase 1 fires on the second object until Duration2c passes, then the slot goes idle (-1).
// FUNCTION: GP4 0x0046c810
void __fastcall TimedSlots_Advance(Unknown_0046c810* self, void* /*edx*/, uint32_t elapsed) {
    gp4::thiscall_<0x00457580, int32_t>(self->First04, 1.0f, -1);
    gp4::thiscall_<0x00457580, int32_t>(self->Second08, 1.0f, -1);
    for (int i = 0; i < 50; i++) {
        Slot_0046c810* s = &self->Slots30[i];
        if (s->State0c == -1) continue;
        uint32_t t = s->Timer10 + elapsed;
        s->Timer10 = t;
        if (s->State0c == 0) {
            if (t < self->Duration28) {
                trigger(self->First04, *s);
                continue;
            }
            s->Timer10 = 0;
            s->State0c = 1;
        } else if (s->State0c != 1) {
            continue;
        }
        if (s->Timer10 >= self->Duration2c) {
            s->Timer10 = 0;
            s->State0c = -1;
            continue;
        }
        trigger(self->Second08, *s);
    }
}
GP4_IMPL(0x0046c810, TimedSlots_Advance, "thiscall(ptr[0x4e0]:{4:ptr[0x400]:{0:ptr[0x40]:{0x10:u32{=0x005a8350}}, 0x1b0:u32[0..3], 0x1b4:ptr[0x120]:{0x8*3/0x34:ptr[0x10]:{0:ptr[0x100]:f32, 4:ptr[0x100]:bytes, 8:ptr[0x300]:bytes}, 0xc*3/0x34:i32[0..3]}, 0x1c4:ptr[0x40]:{0*3/0xc:i32{=-1,0}}}, 8:ptr[0x400]:{0:ptr[0x40]:{0x10:u32{=0x005a8350}}, 0x1b0:u32[0..3], 0x1b4:ptr[0x120]:{0x8*3/0x34:ptr[0x10]:{0:ptr[0x100]:f32, 4:ptr[0x100]:bytes, 8:ptr[0x300]:bytes}, 0xc*3/0x34:i32[0..3]}, 0x1c4:ptr[0x40]:{0*3/0xc:i32{=-1,0}}}, 0x28:u32[1..0x20], 0x2c:u32[1..0x20], 0x30*50/0x18:u32[0..3], 0x34*50/0x18:u32[0..3], 0x38*50/0x18:u32[0..3], 0x3c*50/0x18:i32{=-1,0,1}, 0x40*50/0x18:u32[0..0x20]}, u32[0..8]) -> void")
