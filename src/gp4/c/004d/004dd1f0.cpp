#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Event_004dd1f0 {
    Event_004dd1f0* Next00;
    int32_t Command04;
    int32_t Arg08;
    int32_t Arg0c;
    int32_t Time10;
    int32_t Data14[3];
    int32_t Data20[1];
};
struct Unknown_004dd1f0 {
    uint8_t Unknown00[4];
    void* Object04;
    uint8_t Unknown08[0x30];
    int32_t Count38;
    uint8_t Unknown3c[8];
    uint8_t* Records44;
    uint8_t Unknown48[0x24];
    void* Pool6c;
};
#pragma pack(pop)

#define DAT_00a94bac GP4_GLOBAL(int32_t, 0x00a94bac)
#define DAT_00a96a98 GP4_GLOBAL(int32_t, 0x00a96a98)
#define DAT_00a96aa0 GP4_GLOBAL(int32_t, 0x00a96aa0)

typedef void(__stdcall* OutputDebugStringA_t)(const char*);

// Advances the crew system by dt milliseconds-units and updates each record's animation.
static __forceinline void Step_004dd1f0(Unknown_004dd1f0* self, int32_t dt) {
    gp4::thiscall_<0x004d9cc0, void>(self, dt);
    gp4::thiscall_<0x004f58a0, void>(self->Object04);
    for (int32_t i = 0; i < self->Count38; i++) {
        gp4::thiscall_<0x004f5220, void>(self->Object04, i, dt * 1000,
                                        *reinterpret_cast<int32_t*>(self->Records44 + i * 0x88 + 8));
    }
    gp4::thiscall_<0x004f55d0, void>(self->Object04, 0);
}

// Replays the queued crew commands in time order, stepping the crew system between them in
// slices of at most 40 time units, then up to the current time.
// FUNCTION: GP4 0x004dd1f0
void __fastcall FUN_004dd1f0(Unknown_004dd1f0* self) {
    if (DAT_00a94bac <= 0) return;
    int32_t remaining;
    do {
        Event_004dd1f0* event =
            gp4::cdecl_<0x004dc1e0, Event_004dd1f0*>(GP4_ARRAY(uint32_t, 0x00a94ba4));
        gp4::thiscall_<0x004da6b0, int>(self, event->Command04, event->Arg08, event->Arg0c,
                                        event->Data14, event->Data20);
        if (DAT_00a94bac == 0) {
            Step_004dd1f0(self, DAT_00a96a98 - event->Time10);
            return;
        }
        int32_t dt = event->Next00->Time10 - event->Time10;
        if (dt > 0x28) dt = 0x28;
        Step_004dd1f0(self, dt);
        if (DAT_00a94bac <= 0) {
            remaining = DAT_00a96a98 - DAT_00a96aa0;
            break;
        }
        Event_004dd1f0* next = event->Next00;
        if (next->Time10 == DAT_00a96a98) {
            GP4_IAT(OutputDebugStringA_t, 0x005f0290)(
                GP4_ARRAY(const char, 0x00662064));
        }
        remaining = next->Time10 - event->Time10 - 0x28;
        while (remaining > 0) {
            int32_t step = remaining - 0x28 < 0 ? remaining : 0x28;
            Step_004dd1f0(self, step);
            remaining -= step;
        }
        gp4::thiscall_<0x004e8b30, void>(self->Pool6c, event);
    } while (DAT_00a94bac > 0);
    while (remaining > 0) {
        int32_t step = remaining - 0x28 < 0 ? remaining : 0x28;
        Step_004dd1f0(self, step);
        remaining -= step;
    }
}
GP4_IMPL(0x004dd1f0, FUN_004dd1f0, "thiscall(ptr[0x78]:{4:ptr[0x670]:{0x10:ptr[0x10]:u8{=0,1}, 0x14:ptr[0x10]:i32[0..3], 0x18:ptr[0x10]:i32[0..0x10], 0x30:u32[0..4], 0x194:ptr[0x40]:{0x28:ptr[0x400]:u8{=0}, 0x30:i32{=0}, 0x38:i32[0..3]}, 0x1f8:ptr[0x100]:{0x7c:i32{=0}, 0x84:ptr[0x80]:bytes, 0x88:ptr[0x160]:{0*88/4:ptr[0x80]:bytes}, 0x8c:ptr[0x300]:f32, 0x90:ptr[0x300]:f32, 0x94:ptr[0xc0]:f32, 0x98:ptr[0xc0]:f32, 0x9c:f32[0..3]}, 0x1fc:ptr[0x10]:u8{=0,1}, 0x20c:ptr[0x20]:u8{=0,1}, 0x218:ptr[0xC00]:i32[0..1], 0x224:i32[0..4], 0x650:ptr[0x300]:{0*96/4:i32[0..1], 0x4*0x18/0x20:i32[0..3], 0x1c*0x18/0x20:ptr[0x90]:{0:i32[1..3], 4:ptr[0x100]:i32[0..3]}}, 0x654:ptr[0x200]:u32{=0,1}, 0x658:ptr[0x10]:i32[0..1], 0x65c:ptr[0x80]:i32{=0}, 0x660:ptr[0x80]:i32[0..3], 0x664:ptr[0x20]:u8{=0,1}, 0x668:u32[0..4]}, 0x30:ptr[0xb0]:{0x20:i32{=0,1}, 0x24:ptr[0x100]+0x60:{0:i32[0..100]},0x28:ptr[0x10]:{0:i32{=1}}}, 0x38:i32{=0,1,2}, 0x44:u32{=0x00a94b8c}, 0x48:ptr[0x280]:bytes, 0x58:ptr[0x400]:bytes, 0x60:ptr[0x400]:bytes, 0x64:i32{=0},0x6c:ptr[0x20]:{4:i32{=0x40000000}, 0xc:u32{=0x00a94bac,0x00a95000}, 0x10:i32{=0}}}) -> void; gfields={0x00a94ba4:ptr[0x40]:{0:ptr[0x40]:{0:ptr[0x40]:{0:ptr[0x40]:{0x10:i32[0..200]}, 4:i32{=1}, 8:i32[0..3], 0xc:i32[0..3], 0x10:i32[0..200], 0x14:i32[0..100]}, 4:i32{=1}, 8:i32[0..3], 0xc:i32[0..3], 0x10:i32[0..200], 0x14:i32[0..100]}, 4:i32{=1}, 8:i32[0..3], 0xc:i32[0..3], 0x10:i32[0..200], 0x14:i32[0..100]}, 0x00a94bac:i32{=0,1,2,3}, 0x00a94b8c:u8{=0,1}, 0x00a94b8d:u8{=1}, 0x00a94b8e:u8{=0}, 0x00a94b8f:u8{=1}, 0x00a94b94:i32{0x3f800000}, 0x00a96a98:i32{0x50,0x64},0x00a96aa0:i32[0..200], 0x00a96a8c:u8{=0,1}, 0x00a9f520:u32{=0}, 0x00a9f524:u32{=0}, 0x00a9ec64:ptr[0x40]:{0x00:i32[0..2], 0x08:ptr[0x10]:i32{=8,0x11}, 0x10:i32[0..2], 0x18:ptr[0x10]:i32{=8,0x11}, 0x20:i32[0..2], 0x28:ptr[0x10]:i32{=8,0x11}, 0x30:i32[0..2], 0x38:ptr[0x10]:i32{=8,0x11}}, 0x00a539c0:ptr[0x70]:{0x44:ptr[0x220]:i32[0..21], 0x48:ptr[0xdc0]:f32}, 0x00aa1b54:u8{=0,1}, 0x00aa1b56:u8{=0}, 0x00aa1b20:i32[0..4], 0x00a539bc:ptr[0x10]:{0:u8{=0,1}}, 0x00aa0820:ptr[0x30]:f32, 0x00aa1ae8:ptr[0x100]:f32, 0x00662380*48/4:f32, 0x00662440*44/4:f32}")
