#include <gp4/gp4.h>

#pragma pack(push, 1)
struct DriverMessage_004bd120 {
    int32_t Driver;
    int32_t Kind;
    int32_t Type;
    int32_t Unknown0c;
    int64_t Expiry;
};
struct Overlay_004bd120 {
    uint8_t Unknown0000[0x1b40];
    DriverMessage_004bd120 Slots[16];
    uint32_t CurrentSlot;           // +0x1cc0
    int32_t NextSlot;               // +0x1cc4
    uint32_t Ticks;                 // +0x1cc8
    uint32_t NextDriver;            // +0x1ccc
    uint8_t Unknown1cd0[0x1e38 - 0x1cd0];
    int32_t DriverState[22];        // +0x1e38
    uint8_t Unknown1e90[0x1ee8 - 0x1e90];
    int32_t FocusIndex;             // +0x1ee8
    uint8_t Unknown1eec[4];
    uint32_t LastFocusCar;          // +0x1ef0
    uint8_t BlueFlagToggle;         // +0x1ef4
};
// The second message's Expiry is never read (the queue overwrites it in the slot), so its upper
// dword is left out: that keeps both messages at the original's stack offsets, where the never-written
// dword +0x0c is copied into the queue.
struct ShortMessage_004bd120 {
    int32_t Driver;
    int32_t Kind;
    int32_t Type;
    int32_t Unknown0c;
    int32_t ExpiryLow;
};
struct Locals_004bd120 {
    DriverMessage_004bd120 Main;
    ShortMessage_004bd120 Bridge;
};
#pragma pack(pop)

#define SessionType GP4_GLOBAL(uint8_t, 0x007c2ea9)
#define BridgeDriver GP4_GLOBAL(int32_t, 0x00a69878)
#define BridgeCode GP4_GLOBAL(int32_t, 0x00a6987c)
#define BridgeKind GP4_GLOBAL(int32_t, 0x00a69880)
#define MessageScale GP4_GLOBAL(uint32_t, 0x00a67864)

static __forceinline void queueMessage(Overlay_004bd120* self, void* message) {
    gp4::thiscall_<0x004bd4d0, int32_t>(self, message, 0x10u, 0u);
}

// pushal/popal HUD bridge routines: no inputs, results in the bridge globals.
static __declspec(noinline) void callBridge(uintptr_t fn) {
    gp4::Regs r = {};
    gp4::call_regs(fn, r);
}

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004bd120
void __fastcall ProcessDriverStatusMessages(Overlay_004bd120* self, void* /*edx*/) {
    Locals_004bd120 locals;

    if (GP4_GLOBAL(uint8_t, 0x007c2e6c) != 0) {
        return;
    }
    const uint8_t session = SessionType;
    if (session == 1 || session == 3 || session == 0) {
        return;
    }

    if (GP4_GLOBAL(uint8_t, 0x00a67860) == 1 && GP4_GLOBAL(uint32_t, 0x00852d8e) != 0) {
        for (int i = 0; i < 16; ++i) {
            const int32_t type = self->Slots[i].Type;
            if (type == 9 || type == 0xd || type == 0xf) {
                self->Slots[i].Type = 0x10;
            }
        }
        GP4_GLOBAL(uint8_t, 0x00a67860) = 0;
    }

    ++self->Ticks;
    gp4::cdecl_<0x00515ee6, void>();
    {
        const int32_t code = BridgeCode;
        if (code != 0x10) {
            const int32_t driver = BridgeDriver;
            const int32_t kind = BridgeKind;
            locals.Bridge.Type = code;
            locals.Bridge.Driver = driver;
            locals.Bridge.Kind = kind;
            queueMessage(self, &locals.Bridge);
        }
    }

    gp4::cdecl_<0x00515f40, void>();
    const int32_t index = BridgeDriver;
    self->FocusIndex = index;
    if (GP4_ARRAY(int32_t, 0x00a532f0)[index] != -1) {
        const int32_t code = BridgeCode;
        const int32_t driver = BridgeDriver;
        const int32_t kind = BridgeKind;
        locals.Main.Driver = driver;
        locals.Main.Type = code;
        locals.Main.Kind = kind;
        const int32_t previous = self->DriverState[driver];
        self->DriverState[index] = code;

        if (BridgeCode == 0x10) {
            if (previous == 9) {
                locals.Main.Type = previous;
                for (int i = 0; i < 16; ++i) {
                    if (self->Slots[i].Type == 9 && self->Slots[i].Driver == locals.Main.Driver) {
                        self->Slots[i].Type = 0x10;
                    }
                }
            }
        }
        else if (code == 0xa || code == 0xb || code == 8) {
            if (code != 8 || previous == 0xb) {
                if (code != previous) {
                    gp4::thiscall_<0x004bd4d0, int32_t>(self, &locals.Main, 8u, 0u);
                }
            }
        }
        else if (code == 0) {
            if (previous != 0) {
                gp4::thiscall_<0x004bd4d0, int32_t>(self, &locals.Main, 0x20u, 0u);
            }
        }
        else if (code == 9) {
            if (SessionType == 0x80) {
                queueMessage(self, &locals.Main);
            }
        }
        else if (code == 1 || code == 0xc) {
            if (previous == 0xc && code == 1) {
                if (self->BlueFlagToggle == 1) {
                    queueMessage(self, &locals.Main);
                    self->BlueFlagToggle = 0;
                }
                else {
                    self->BlueFlagToggle = 1;
                    locals.Main.Type = 3;
                    gp4::thiscall_<0x004c24d0, void>(self);
                    gp4::thiscall_<0x004bd4d0, int32_t>(self, &locals.Main, 0x19u, 0u);
                }
            }
        }
        else {
            queueMessage(self, &locals.Main);
        }

        MessageScale = 0;
        const uint8_t mode = SessionType;
        if (mode == 0x44 || mode == 0x80) {
            MessageScale = 0x3e99999a;
        }
        if (self->Slots[self->CurrentSlot].Type == 1) {
            MessageScale = 0x3f800000;
        }
        if (self->Slots[self->CurrentSlot].Type == 8) {
            MessageScale = 0x3f800000;
        }
        if (GP4_GLOBAL(uint8_t, 0x0088ff46) != 0) {
            MessageScale = 0x3f800000;
        }
        callBridge(0x0051620d);
        if (BridgeCode == 1) {
            MessageScale = 0x3f59999a;
        }
        callBridge(0x0051622c);
        if (BridgeCode == 1) {
            MessageScale = 0x3f400000;
        }

        if (self->LastFocusCar != GP4_GLOBAL(uint32_t, 0x00679d30)) {
            locals.Main.Type = 2;
            locals.Main.Kind = 1;
            gp4::thiscall_<0x004bd4d0, int32_t>(self, &locals.Main, 0xau, 0u);
        }
        self->LastFocusCar = GP4_GLOBAL(uint32_t, 0x00679d30);

        if (self->Ticks >= 0x14) {
            for (uint32_t i = 0; i < 16; ++i) {
                if (GP4_GLOBAL(int64_t, 0x00a53370) >= self->Slots[i].Expiry) {
                    self->Slots[i].Type = 0x10;
                    self->NextSlot = i;
                }
            }
            self->Ticks = 0;
        }

        BridgeDriver = self->NextDriver;
        callBridge(0x005162fd);
        const int32_t pit = BridgeCode;
        if (pit != 0x10) {
            locals.Bridge.Driver = BridgeDriver;
            locals.Bridge.Type = pit;
            locals.Bridge.Kind = 1;
            gp4::thiscall_<0x004bd4d0, int32_t>(self, &locals.Bridge, 0xau, 0u);
        }
    }

    if (++self->NextDriver >= 0x15) {
        self->NextDriver = 0;
    }
}
GP4_IMPL(0x004bd120, ProcessDriverStatusMessages,
         "thiscall(ptr[0x1f00]:{*bytes, 0x8:u32{=0,1}, 0xc:i32[0..21], 0x10:i32[0..21], 0x7c*22/0x98:u32{=0x20000000,0}, 0x100*22/0x98:u32{=2,0}, 0xd80:u32{=99999,0,5}, 0xd84*7/4:u32{0x1869f,0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21}, 0xe30:i32[0..21], 0x1b40*16/0x18:u32[0..2], 0x1b48*16/0x18:u32{=0x10,9,0xe,8,0xa,0xd,0xf,1}, 0x1b50*16/0x18:u32{=0,100,0xfc6c7900}, 0x1b54*16/0x18:u32{=0,1,0xffffffff}, 0x1cc0:u32[0..15], 0x1cc4:u32{=0x11,0,3,15}, 0x1cc8:u32{=0,5,18,19,20,30}, 0x1ccc:u32[0..20], 0x1cd8*44/8:u32{=0,100,0xfc6c7900}, 0x1cdc*44/8:u32{=0,1,0xffffffff}, 0x1e38*22/4:u32{=9,0xb,0xc,0xc,0xc,0xc,0xa,0,1,0x10,8}, 0x1ef0:u32{=0x0066fef0,0x0067030c}, 0x1ef4:u8{=0,1}}) -> void; globals=layout=carbg_0066fef0+state_0044334d+cars_0066fef0+sel_0051634b+state_004320f2+clock_0066d814+order_00675958+keys_006759c8+carno_0066ff6c; gfields={0x007c2e6c:u8{=0,0,0,0,1}, 0x007c2ea9:u8{=0x80,0x80,0x44,2,4,0,1,3}, 0x00a67860:u8{=0,1}, 0x00852d8e:u32{=0,1}, 0x0088ff46:u8{=0,0,0,1}, 0x00675958*22/1:u8[1..26], 0x00675970*22/4:u32{=0x20000000,0}, 0x007c31dc*22/1:u8[1..26], 0x0066ff6c*22/0x41c:u8[1..3], 0x0066ff64*22/0x41c:u8{=0,1,2,2}, 0x0066d824:u32{=0x0066fef0,0x0067030c,0}, 0x00a69880:u32[0..3], 0x007c2e75:u8{=0xff,0xff,0,1}, 0x0066ff6a*22/0x41c:u8{=0,0x40,0x80,1}, 0x00a532f0*22/4:u32{=0,0,0,5,0xffffffff}, 0x00a53370:u32{=0,100,0xfc6c7900,0xfc6c78ff}, 0x00a53374:u32{=0,1}}")
