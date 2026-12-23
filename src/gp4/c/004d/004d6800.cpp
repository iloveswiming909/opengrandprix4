#include <gp4/gp4.h>

typedef int16_t(__stdcall* GetAsyncKeyState_t)(int32_t);
typedef void(__fastcall* Call0_t)(void* obj, void* edx);
typedef void(__fastcall* Call2_t)(void* obj, void* edx, int32_t a, uint32_t b);
typedef void(__fastcall* Load_t)(void* obj, void* edx, void* bank, const char* path);

#define DAT_00a71878_b GP4_GLOBAL(uint8_t, 0x00a71878)
#define g_nGameMode GP4_GLOBAL(int32_t, 0x007ad898)

static void* Slot(void* obj, int off) {
    return *reinterpret_cast<void**>(*reinterpret_cast<uint8_t**>(obj) + off);
}

// Per-frame audio update taking the session's audio state block (stored at +0x258). The first call
// after a reset builds the session, sound-bank and crowd-data paths for the track and starts the
// driver; later calls refresh the loaded mix, the listener and the looping sources.
// FUNCTION: GP4 0x004d6800
void __fastcall FUN_004d6800(uint8_t* self, void* /*edx*/, uint8_t* state) {
    gp4::cdecl_<0x005ae990, void>();
    if (*reinterpret_cast<uint32_t*>(self + 0x234) == 0) {
        return;
    }
    ++*reinterpret_cast<int32_t*>(self + 0x230);
    if (self[4] == 1) {
        self[4] = 0;
        gp4::thiscall_<0x004d6b60, int>(self);
    }
    gp4::thiscall_<0x005a9180, int>(*reinterpret_cast<void**>(self + 0x238));
    const int32_t frame = *reinterpret_cast<int32_t*>(self + 0x230);
    *reinterpret_cast<uint8_t**>(self + 0x258) = state;
    if (frame == 1) {
        char crowdPath[100];
        char bankPath[100];
        crowdPath[0] = '\0';
        switch (*reinterpret_cast<uint32_t*>(state + 0x54)) {
        case 0:
        case 3:
            gp4::cdecl_<0x005db088, int>(crowdPath, "samples\\session_snd.bnk");
            break;
        case 1:
        case 4:
            gp4::cdecl_<0x005db088, int>(crowdPath, "samples\\session_snd.bnk");
            break;
        case 2:
        case 5:
            gp4::cdecl_<0x005db088, int>(crowdPath, "samples\\session_snd.bnk");
            break;
        }
        bankPath[0] = '\0';
        crowdPath[0] = '\0';
        const char* track = GP4_ARRAY(const char, 0x00645720) +
                            *reinterpret_cast<int32_t*>(*reinterpret_cast<uint8_t**>(self + 0x258) + 0x50) * 0x18;
        gp4::cdecl_<0x005db088, int>(bankPath, "samples\\%s_snd.bnk", track);
        gp4::cdecl_<0x005db088, int>(crowdPath, "samples\\crowddata\\%s.crd", track);
        if (crowdPath[0] != '\0') {
            gp4::thiscall_<0x004d8020, int>(self, crowdPath);
        }
        gp4::thiscall_<0x004d70c0, int>(self);
        void* drv = *reinterpret_cast<void**>(self + 0x238);
        reinterpret_cast<Call0_t>(Slot(drv, 0x13c))(drv, nullptr);
    } else {
        DAT_00a71878_b = state[0x86];
        gp4::cdecl_<0x005ae990, void>();
        uint8_t* drv = *reinterpret_cast<uint8_t**>(self + 0x238);
        void* mix = *reinterpret_cast<void**>(drv + 0x10);
        if (mix != nullptr) {
            int32_t key = GP4_IAT(GetAsyncKeyState_t, 0x005f02c8)(0x6e) & 0x8000;
            if (key | static_cast<int32_t>((*reinterpret_cast<uint8_t**>(self + 0x258))[0x73] == 1)) {
                reinterpret_cast<Load_t>(Slot(mix, 4))(mix, nullptr, GP4_ARRAY(uint8_t, 0x009fb2d4),
                                                       "samples\\mix.bin");
            }
            uint32_t code = gp4::thiscall_<0x004d8620, uint8_t>(self, static_cast<uint32_t>(DAT_00a71878_b));
            gp4::thiscall_<0x005aed60, uint32_t>(mix, code);
            if (static_cast<int8_t>((*reinterpret_cast<uint8_t**>(self + 0x258))[0x87]) > 1) {
                uint32_t second = gp4::thiscall_<0x004d8620, uint8_t>(self, 1u);
                void* d = *reinterpret_cast<void**>(self + 0x238);
                reinterpret_cast<Call2_t>(Slot(d, 0x128))(d, nullptr, 0, second);
            }
        }
        gp4::thiscall_<0x004d7920, void>(self, static_cast<uint32_t>(DAT_00a71878_b));
        if ((*reinterpret_cast<uint8_t**>(self + 0x258))[0x87] == 2) {
            gp4::thiscall_<0x004d7920, void>(self, 1u);
        }
        self[0x266] = 1;
        const int32_t mode = g_nGameMode;
        self[0x26a] = 1;
        self[0x268] = 1;
        if (mode == 4) {
            self[0x269] = 0;
            self[0x26b] = 0;
            self[0x267] = 1;
        } else {
            self[0x26b] = 1;
            self[0x269] = 1;
            self[0x267] = 0;
        }
        gp4::thiscall_<0x004d7290, void>(self);
        gp4::cdecl_<0x005ae990, void>();
        const uint8_t active = self[0x268];
        uint8_t* ambient = *reinterpret_cast<uint8_t**>(self + 0x224);
        if (active != 0) {
            if (ambient != nullptr) {
                reinterpret_cast<Call0_t>(Slot(ambient, 0xc))(ambient, nullptr);
            }
        } else if (ambient != nullptr) {
            gp4::thiscall_<0x004d4e40, int>(ambient);
        }
        gp4::cdecl_<0x005ae990, void>();
        void* extra = *reinterpret_cast<void**>(self + 0x22c);
        if (extra != nullptr) {
            reinterpret_cast<Call0_t>(Slot(extra, 0xc))(extra, nullptr);
        }
        gp4::cdecl_<0x005ae990, void>();
        void* d = *reinterpret_cast<void**>(self + 0x238);
        reinterpret_cast<Call0_t>(Slot(d, 0x138))(d, nullptr);
        gp4::thiscall_<0x005a84f0, int>(*reinterpret_cast<void**>(self + 0x238));
    }
    gp4::thiscall_<0x005a9190, void>(*reinterpret_cast<void**>(self + 0x238));
}
GP4_IMPL(0x004d6800, FUN_004d6800,
         "thiscall(ptr[0x270]:{4:u8{=0,1}, 0x224:nptr[0x80]:{0:ptr[0x20]:{4:u32{=0x005cb680}, 0xc:u32{=0x005cb680}}, "
         "0x54:ptr[8]:{4:u16{=0}}, 0x65:u8{=0}, 0x68:ptr[0xb0]:bytes, 0x6c:u32{=0}}, "
         "0x22c:nptr[0x10]:{0:ptr[0x20]:{4:u32{=0x005cb680}, 0xc:u32{=0x005cb680}}}, 0x230:u32{=0,0,1,5}, "
         "0x234:u32{=0,1,1,1,1}, 0x238:ptr[0x290]:{0:u32{=0x005f9c80}, 8:ptr[0x10]:{4:u32{=0}}, "
         "0x10:nptr[0x40]:{0:ptr[0x10]:{4:u32{=0x005a82a0}}}, 0x4c:i32{=0,4}, 0xfe:u16{=0,1,2}, "
         "0x1d0:nptr[16]:com=IDirectSound3DListener}, 0x244:ptr[0x20]:{0x14:u32{=0}}, 0x248:u32{=0}, 0x260:u32{=0}}, "
         "ptr[0x1180]:{0x14*2/4:u32{0,0x80,0xa0,0xb0,0xc0,0x40,0x1000}, 0x1c*9/4:f32[-1000..1000], "
         "0x34*4/2:i16[-720..720], 0x3c*4/2:i16[0..12], 0x50:u32[0..3], 0x54:u32{=0,1,2,3,4,5,6}, "
         "0x5c*24:u8{=0,1,2,3,4,5,6,7,255}, 0x73:u8{=0,1,2}, 0x74*4/1:u8{=0,1,2,3}, 0x78:u8{=0,1,2,3,4,6,255}, "
         "0x7a:u8{=0,1,2,3,4,6,255}, 0x86:u8{=0,1}, 0x87:u8{=0,1,2,3,255}, 0xbc*22/192:f32[-1000..1000], "
         "0xc0*22/192:f32[-1000..1000], 0xc4*22/192:f32[-1000..1000], 0xc8*6/4:f32[-1000..1000], "
         "0x17c*6/4:f32[-1000..1000], 0x23c*6/4:f32[-1000..1000], 0x2fc*6/4:f32[-1000..1000]}) -> void"
         "; gfields={0x007ad898:u32{=0,4}, 0x00a05c28:u32{=0}, 0x00a05c38:u32{=0}, 0x00b48ea0:u32{=0}}")
