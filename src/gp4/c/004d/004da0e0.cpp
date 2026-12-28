#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_004da0e0_Car {
    uint8_t Unknown00[8];
    float Unknown08;
    uint8_t Unknown0c[0x1c];
    int32_t Unknown28;
    int32_t Unknown2c[8];
    uint8_t Unknown4c[0x3c];
};
// 6-dword event record.
struct Unknown_004da0e0_Event {
    int32_t Time00;
    int32_t Type04;
    int32_t Code08;
    int32_t Value0C;
    int32_t Unknown10;
    int32_t Unknown14;
};
struct Unknown_004da0e0_Msg {
    int32_t Code00;
    int32_t Car04;
    int32_t Unknown08;
    int32_t Unknown0c;
    int32_t Unknown10;
    int32_t Unknown14[8];
};
struct Unknown_004da0e0 {
    uint8_t Unknown00[4];
    void* Unknown04;
    uint8_t Unknown08[0x3c];
    Unknown_004da0e0_Car* Cars44;
};
#pragma pack(pop)

#define DAT_005f0770 GP4_GLOBAL(float, 0x005f0770)
#define DAT_007ad8b8 GP4_GLOBAL(int32_t, 0x007ad8b8)
#define DAT_00a96a8c GP4_GLOBAL(uint8_t, 0x00a96a8c)

static int32_t EventTime(const Unknown_004da0e0* self, int car, const Unknown_004da0e0_Event* ev) {
    if (ev->Type04 == 1 && ev->Code08 >= 2 && ev->Code08 <= 7 && ev->Value0C == 1) {
        int32_t step = DAT_007ad8b8;
        gp4::Regs c{};
        c.st_in = 1;
        gp4::x87::set_in_st(c, 0,
                            gp4::x87::ext_f32(self->Cars44[car].Unknown08) *
                                gp4::x87::ext_f32(DAT_005f0770) * gp4::x87::ext_i32(step));
        gp4::call_regs(0x005daabc, c);
        int32_t v = (int32_t)c.eax;
        return ev->Time00 - (v / 65536) * 7 / 2;
    }
    return ev->Time00;
}

#define SET_BIT(addr) \
    GP4_GLOBAL(uint32_t, addr) |= 1u << (self->Cars44[car].Unknown28 & 0x1f)

// Runs the crew events whose time lies in [from, to): type 0 goes to the event queue, type 1 sets
// a per-car flag or bit and, when the car's record changed, is added to the replay as a command.
// The original leaves Unknown0c and Unknown10 of the queued message unwritten.
// FUNCTION: GP4 0x004da0e0
void __fastcall FUN_004da0e0(Unknown_004da0e0* self, void* /*edx*/, int car, int a2, int a3, int a4,
                             int a5, int a6, int a7, int a8, int a9, int a10, int now, int count,
                             Unknown_004da0e0_Event* events, int from, int to) {
    int i = 0;
    int code = -1;
    bool changed = false;
    if (from > now || count <= 0)
        return;
    Unknown_004da0e0_Event* ev = events;
    for (;;) {
        if (EventTime(self, car, ev) >= from)
            break;
        ++i;
        ++ev;
        if (i >= count)
            return;
    }
    int32_t value;
    uint8_t text[32];
    for (; i < count; ++i, ++ev) {
        if (EventTime(self, car, ev) >= to)
            continue;
        if (ev->Type04 == 0) {
            Unknown_004da0e0_Msg msg;
            msg.Code00 = ev->Code08;
            msg.Car04 = car;
            msg.Unknown08 = self->Cars44[car].Unknown28;
            for (int k = 0; k < 8; ++k)
                msg.Unknown14[k] = self->Cars44[car].Unknown2c[k];
            gp4::thiscall_<0x004f4b50, void>(self->Unknown04, msg);
        } else if (ev->Type04 == 1 && DAT_00a96a8c == 0) {
            switch (ev->Code08) {
            case 0:
                code = 0x47;
                SET_BIT(0x00a9556c);
                GP4_ARRAY(uint8_t, 0x00a954d8)[self->Cars44[car].Unknown28 * 4] = (uint8_t)ev->Value0C;
                value = ev->Value0C;
                break;
            case 1:
                code = 0x48;
                SET_BIT(0x00a95570);
                GP4_ARRAY(uint8_t, 0x00a954d9)[self->Cars44[car].Unknown28 * 4] = (uint8_t)ev->Value0C;
                value = ev->Value0C;
                break;
            case 2:
                code = (ev->Value0C != 0) + 0x3b;
                goto record;
            case 3:
                code = (ev->Value0C != 0) + 0x3d;
                goto record;
            case 4:
                code = (ev->Value0C != 0) + 0x3f;
                goto record;
            case 5:
                code = (ev->Value0C != 0) + 0x41;
                goto record;
            case 6:
                code = (ev->Value0C != 0) + 0x43;
                goto record;
            case 7:
                code = (ev->Value0C != 0) + 0x45;
            record:
                gp4::thiscall_<0x004d9f30, void>(self, self->Cars44[car].Unknown28, *ev, i);
                changed = true;
                break;
            case 8:
                code = 0x49;
                SET_BIT(0x00a95574);
                break;
            case 9:
                code = 0x4a;
                SET_BIT(0x00a95578);
                break;
            case 10:
                code = 0x4b;
                SET_BIT(0x00a9557c);
                break;
            case 11:
                code = 0x4c;
                SET_BIT(0x00a95580);
                break;
            case 12:
                code = 0x4d;
                SET_BIT(0x00a95584);
                break;
            case 13:
                code = 0x4e;
                SET_BIT(0x00a95568);
                break;
            case 14:
                code = 0x4f;
                SET_BIT(0x00a95588);
                break;
            }
            if (changed)
                gp4::thiscall_<0x004dc340, void>(self, car, code, &value, &text[0]);
        }
    }
}
GP4_IMPL(0x004da0e0, FUN_004da0e0,
         "thiscall(ptr[0x70]:{0x58:ptr[0x10]:bytes,0x5c:u8{=0,0,0,1}, 0x60:ptr[0x400]:bytes, 0x64:u32[0..50], 0x68:u32[0..3], 4:ptr[0x200]:bytes,0x44:ptr[0x220]:{8*4/0x88:f32{=0.0,1.0,100.0,-50.0,1234.5}, 0x28*4/0x88:u32[0..7]}, 0x48:ptr[0x500]:bytes}, i32[0..3], i32, i32, i32, i32, i32, i32, i32, i32, i32, i32{=10,1000,100000}, i32[0..4], ptr[0x60]:{0*4/0x18:i32{=0,5,500,2000,200000}, 4*4/0x18:u32{=0,1,1,2}, 8*4/0x18:u32[0..15], 0xc*4/0x18:u32{=0,1}}, i32{=0,3,100}, i32{=4,1000,100000}) -> void; cases=1000; wall=1800; gfields={0x00a95568*9/4:u32, 0x00a96a84:u32, 0x00a9f520:i32[0..39], 0x00a9f524:i32[0..39], 0x00a9f528:u8{=0,1}, 0x007ad8b8:u32{=0,100,1000,65536}, 0x00a96a8c:u8{=0,0,0,1}}")
