#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004ca7f0_Grid {
    uint8_t Unknown00[0x86];
    int8_t Field86;
    uint8_t Unknown87[8];
    uint8_t Flags8f[0x16];
};
struct Unknown_004ca7f0_Target {
    uint8_t Unknown00[0x110];
    uint32_t Field110;
};
struct Unknown_004ca7f0_Holder {
    uint8_t Unknown00[0x88];
    Unknown_004ca7f0_Target* Field88;
};
struct Unknown_004ca7f0_Owner {
    uint8_t Unknown00[0x208];
    Unknown_004ca7f0_Holder* Field208;
    uint8_t Unknown20c[0x4c];
    Unknown_004ca7f0_Grid* Field258;
};
struct Unknown_004ca7f0 {
    uint8_t Unknown00[0x68];
    Unknown_004ca7f0_Owner* Field68;
};
struct Unknown_004ca7f0_Event {
    uint8_t Unknown00;
    uint8_t Field01;
    uint8_t Unknown02[0xe];
    int8_t Field10;
};
#pragma pack(pop)

// Adds a randomly chosen flag bit, selected by the event type, to the target's dword at +0x110.
// FUNCTION: GP4 0x004ca7f0
void __fastcall FUN_004ca7f0(Unknown_004ca7f0* self, void* /*edx*/, Unknown_004ca7f0_Event* event) {
    gp4::cdecl_<0x005ae990, void>();
    if (self->Field68 == 0) {
        return;
    }
    Unknown_004ca7f0_Grid* grid = self->Field68->Field258;
    int8_t found = 100;
    for (int8_t i = 0; i < 22; i++) {
        uint8_t flags = grid->Flags8f[i];
        if ((flags & 0xc0) != 0 && (flags & 0x40) == 0) {
            found = i;
        }
    }
    if (grid->Field86 != 0 || event->Field10 != found) {
        return;
    }
    gp4::cdecl_<0x005ae990, void>();
    Unknown_004ca7f0_Holder* holder = self->Field68->Field208;
    if (holder == 0) {
        return;
    }
    Unknown_004ca7f0_Target* target = holder->Field88;
    if (target == 0) {
        return;
    }
    switch (event->Field01) {
    case 0x17:
        switch ((uint16_t)gp4::cdecl_<0x005a7a60, int>() % 3) {
        case 0:
            target->Field110 += 0x20;
            break;
        case 1:
            target->Field110 += 4;
            break;
        case 2:
            target->Field110 += 0x10;
            break;
        }
        break;
    case 0x18:
        switch ((uint16_t)gp4::cdecl_<0x005a7a60, int>() % 4) {
        case 0:
            target->Field110 += 0x40;
            break;
        case 1:
            target->Field110 += 4;
            break;
        case 2:
            target->Field110 += 8;
            break;
        case 3:
            target->Field110 += 0x10;
            break;
        }
        break;
    case 0x19:
        switch ((uint16_t)gp4::cdecl_<0x005a7a60, int>() % 3) {
        case 0:
            target->Field110 += 0x80;
            break;
        case 1:
            target->Field110 += 4;
            break;
        case 2:
            target->Field110 += 0x10;
            break;
        }
        break;
    case 0x1a:
        switch ((uint16_t)gp4::cdecl_<0x005a7a60, int>() % 4) {
        case 0:
            target->Field110 += 0x100;
            break;
        case 1:
            target->Field110 += 4;
            break;
        case 2:
            target->Field110 += 8;
            break;
        case 3:
            target->Field110 += 0x10;
            break;
        }
        break;
    case 0x1b:
        if ((uint16_t)gp4::cdecl_<0x005a7a60, int>() % 2) {
            target->Field110 += 2;
        } else {
            target->Field110 += 1;
        }
        break;
    case 0x1c:
        target->Field110 += 0x800;
        break;
    case 0x1d:
        target->Field110 += 0x2000;
        break;
    case 0x1e:
        target->Field110 += 0x400;
        break;
    case 0x1f:
        target->Field110 += 0x1000;
        break;
    case 0x20:
        target->Field110 += 0x4000;
        gp4::cdecl_<0x005ae990, void>();
        break;
    }
}
GP4_IMPL(0x004ca7f0, FUN_004ca7f0, "thiscall(ptr[0x70]:{0x68:nptr[0x260]:{0x208:nptr[0x90]:{0x88:nptr[0x118]:bytes}, 0x258:ptr[0xa8]:{0x86:u8{=0,0,0,0,0,1}, 0x8f*22/1:u8{=0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0x80,0x40,0xc0,0x3f}}}}, ptr[0x18]:{1:u8{=0x16,0x17,0x18,0x19,0x1a,0x1b,0x1c,0x1d,0x1e,0x1f,0x20,0x21}, 0x10:u8{=100,100,100,100,21,20,19,0}}) -> void")
