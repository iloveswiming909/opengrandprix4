#include <gp4/gp4.h>

struct Releasable { void** vtbl; };

#pragma pack(push, 1)
struct Unknown_00450ec0_Entry {
    uint8_t Unknown00[0x38];
    Releasable* Obj38;
    uint8_t Unknown3c[4];
    Releasable* Obj40;
    Releasable* Obj44;
    int32_t Mark48;
};
struct Unknown_00450ec0_Slot { uint8_t Unknown00[0xc]; Releasable* Obj0c; uint8_t Unknown10[4]; };
struct Unknown_00450ec0 {
    uint8_t Unknown00[8];
    uint32_t Count08;
    uint8_t Unknown0c[0x18];
    Unknown_00450ec0_Entry* Entries24;
    uint8_t Unknown28[4];
    int32_t* Items2c;
    uint8_t Unknown30[0x14];
    uint32_t Count44;
    uint8_t Unknown48[0x8c4];
    uint8_t Slots90c[0x270];
    uint8_t Pad;
};
#pragma pack(pop)

static void releaseObj(Releasable* o) {
    typedef void(__stdcall * Fn)(Releasable*);
    ((Fn)o->vtbl[2])(o);
}

// FUNCTION: GP4 0x00450ec0
void __fastcall Class_005f0504_ReleaseObjects(Unknown_00450ec0* self) {
    for (uint32_t i = 0; i < self->Count44; i++) {
        if (self->Items2c[i] != 0) {
            gp4::thiscall_<0x00458310, int>((void*)(uintptr_t)self->Items2c[i]);
        }
    }
    for (uint32_t i = 0; i < self->Count08; i++) {
        Unknown_00450ec0_Entry* e = (Unknown_00450ec0_Entry*)((uint8_t*)self->Entries24 + i * 0x4c);
        if (e->Obj44) { releaseObj(e->Obj44); ((Unknown_00450ec0_Entry*)((uint8_t*)self->Entries24 + i * 0x4c))->Obj44 = 0; }
        e = (Unknown_00450ec0_Entry*)((uint8_t*)self->Entries24 + i * 0x4c);
        if (e->Obj40) { releaseObj(e->Obj40); ((Unknown_00450ec0_Entry*)((uint8_t*)self->Entries24 + i * 0x4c))->Obj40 = 0; }
        e = (Unknown_00450ec0_Entry*)((uint8_t*)self->Entries24 + i * 0x4c);
        if (e->Obj38) { releaseObj(e->Obj38); ((Unknown_00450ec0_Entry*)((uint8_t*)self->Entries24 + i * 0x4c))->Obj38 = 0; }
        ((Unknown_00450ec0_Entry*)((uint8_t*)self->Entries24 + i * 0x4c))->Mark48 = -1;
    }
    uint8_t* depth = (uint8_t*)self + 0xb7c;
    while (*depth != 0) {
        *depth = (uint8_t)(*depth - 1);
        Releasable** slot = (Releasable**)((uint8_t*)self + 0x90c + *depth * 0x14);
        if (*slot) {
            releaseObj(*slot);
            *(Releasable**)((uint8_t*)self + 0x90c + *depth * 0x14) = 0;
        }
    }
}
GP4_IMPL(0x00450ec0, Class_005f0504_ReleaseObjects, "thiscall(ptr[0xb90]:{8:u32[0..3], 0x24:ptr[0x100]:{0x38*3/0x4c:nptr[8]:{0:ptr[0x10]:{8:u32{=0x0046b3c0}}}, 0x40*3/0x4c:nptr[8]:{0:ptr[0x10]:{8:u32{=0x0046b3c0}}}, 0x44*3/0x4c:nptr[8]:{0:ptr[0x10]:{8:u32{=0x0046b3c0}}}}, 0x2c:ptr[0x10]:{0*3/4:nptr[0x40]:bytes}, 0x44:u32[0..3], 0x90c*4/0x14:nptr[8]:{0:ptr[0x10]:{8:u32{=0x0046b3c0}}}, 0xb7c:u8[0..4]}) -> void")
