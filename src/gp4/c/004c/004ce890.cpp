#include <gp4/gp4.h>
#include <gp4/types/Class_005f0e6c.h>

static uint32_t Ptr32(const void* p) {
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p));
}

static void* Obj32(uint32_t p) {
    return reinterpret_cast<void*>(static_cast<uintptr_t>(p));
}

static void CallSelect(void* child, uint32_t index, uint32_t code) {
    gp4::thiscall_<0x004d2f70, uint32_t>(child, index, code);
}

static int Lookup(uint32_t manager, uint16_t code) {
    return gp4::thiscall_<0x005a79d0, int>(Obj32(manager), code);
}

static void QueueLookup(Class_005f0e6c* self, uint16_t code) {
    gp4::thiscall_<0x004d4b80, int>(self, Lookup(self->field_078, code));
}

static void SetValue(uint32_t manager, uint16_t code, uint32_t value) {
    gp4::thiscall_<0x005a7820, int>(Obj32(manager), code, value);
}

static void SetSound(uint32_t manager, uint16_t code, int32_t value) {
    gp4::thiscall_<0x005a7640, int>(Obj32(manager), code, value);
}

static void SetWord(uint32_t manager, uint16_t code, uint32_t value) {
    gp4::thiscall_<0x005a7860, int>(Obj32(manager), code, value);
}

static void RunEntry(uint32_t manager, uint16_t code, uint32_t edx) {
    gp4::Regs regs = {};
    regs.ecx = manager;
    regs.edx = edx;
    const uint32_t args[2] = {code, 1};
    gp4::call_regs_stdcall(0x005a77d0, regs, args);
}

static const uint16_t kPresetWords[25] = {
    0x5b, 0x5c, 0x1e, 0x6e, 0x64, 0x76, 0x62, 0x63,
    0x61, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
    0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x5d, 0x5e, 0x5f,
    0x87
};

static const uint16_t kAltWords[25] = {
    0xc3, 0xdb, 0xcf, 0xc4, 0xdc, 0xe8, 0xf3, 0xf4,
    0xcb, 0xcc, 0xcd, 0xce, 0xe5, 0xe6, 0xe7, 0xed,
    0xee, 0xef, 0xe2, 0xe3, 0xe4, 0xf0, 0xf1, 0xf2,
    0xca
};

static const uint8_t kPresetGroups[6] = {5, 5, 6, 6, 6, 7};

static const uint16_t kAltCodes[6][8] = {
    {0xc4, 0xc5, 0xc6, 0xc7, 0xff, 0xc8, 0xc9, 0xff},
    {0xc4, 0xc5, 0xc6, 0xc7, 0xff, 0xc8, 0xc9, 0xff},
    {0xdc, 0xdd, 0xde, 0xdf, 0xff, 0xe0, 0xe1, 0xff},
    {0xdc, 0xdd, 0xde, 0xdf, 0xff, 0xe0, 0xe1, 0xff},
    {0xdc, 0xdd, 0xde, 0xdf, 0xff, 0xe0, 0xe1, 0xff},
    {0xe8, 0xff, 0xe9, 0xea, 0xff, 0xff, 0xeb, 0xec}
};

// FUNCTION: GP4 0x004ce890
// The two child tables feed the same long sequence of sound-slot updates.
int __fastcall FUN_004ce890(Class_005f0e6c* self, void* /*edx*/) {
    self->field_068 = Ptr32(self->link_058);
    if (self->field_068 == 0) {
        return 1;
    }
    void* link = Obj32(self->field_068);
    self->field_06c = GP4_FIELD(uint32_t, link, 0x6c);
    if (self->field_06c == 0) {
        return 1;
    }
    void* data = Obj32(self->field_06c);
    self->field_070 = GP4_FIELD(uint32_t, data, 0x258) + 0x14;
    if (self->field_070 == 0) {
        return 1;
    }
    void* holder = Obj32(GP4_FIELD(uint32_t, data, 0x238));
    self->field_078 = GP4_FIELD(uint32_t, holder, 8);
    if (self->field_078 == 0) {
        return 1;
    }
    self->field_074 = GP4_FIELD(uint32_t, data, 0x248);
    if (self->field_074 == 0) {
        return 1;
    }

    if (self->mode_0b8 == 1) {
        const uint8_t preset = GP4_FIELD(uint8_t, link, 0x8d);
        if (preset == 0xff) {
            for (int i = 0; i < 25; ++i) {
                self->words_07c[i + 2] = kPresetWords[i];
            }
            for (int group = 0; group < 6; ++group) {
                const uint16_t base = self->words_07c[kPresetGroups[group]];
                for (int i = 0; i < 8; ++i) {
                    CallSelect(self->children_280[group], i, base + i);
                }
            }
        } else {
            for (int i = 0; i < 25; ++i) {
                self->words_07c[i + 2] = kAltWords[i];
            }
            for (int group = 0; group < 6; ++group) {
                for (int i = 0; i < 8; ++i) {
                    CallSelect(self->children_280[group], i, kAltCodes[group][i]);
                }
            }
        }

        gp4::thiscall_<0x004d4bc0, int>(self);

        static const int first[] = {4, 2, 3, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25};
        for (int i = 0; i < 18; ++i) {
            QueueLookup(self, self->words_07c[first[i]]);
        }
        for (int base = 5; base <= 7; ++base) {
            for (int i = 0; i < 8; ++i) {
                QueueLookup(self, self->words_07c[base] + i);
            }
        }

        for (int i = 0; i < 3; ++i) {
            SetValue(self->field_078, self->words_07c[first[i]], 0);
        }
        for (int i = 3; i < 18; ++i) {
            SetValue(self->field_078, self->words_07c[first[i]], 5);
        }

        const uint16_t arg = GP4_FIELD(uint16_t, self->arg_0e8, 0x264);
        for (uint16_t i = 0; i < 8; ++i) {
            const uint16_t a = self->words_07c[5] + i;
            const uint16_t b = self->words_07c[6] + i;
            const uint16_t c = self->words_07c[7] + i;
            SetValue(self->field_078, a, 0);
            SetValue(self->field_078, b, 0);
            SetValue(self->field_078, c, 0);
            SetWord(self->field_078, a, arg);
            SetWord(self->field_078, b, arg);
            SetWord(self->field_078, c, arg);
        }
        SetValue(self->field_078, self->words_07c[8], 0);
        SetValue(self->field_078, self->words_07c[9], 0);
        SetValue(self->field_078, self->words_07c[10], 5);
        SetValue(self->field_078, self->words_07c[26], 0);

        for (int i = 0; i < 3; ++i) {
            SetSound(self->field_078, self->words_07c[first[i]], 0);
        }
        for (int i = 3; i < 18; ++i) {
            SetSound(self->field_078, self->words_07c[first[i]], 0);
        }
        for (uint16_t i = 0; i < 8; ++i) {
            SetSound(self->field_078, self->words_07c[5] + i, 0);
            SetSound(self->field_078, self->words_07c[6] + i, 0);
            SetSound(self->field_078, self->words_07c[7] + i, 0);
        }
        SetSound(self->field_078, self->words_07c[8], 0);
        SetSound(self->field_078, self->words_07c[9], 0);
        SetSound(self->field_078, self->words_07c[10], 0);

        for (uint16_t i = 0; i < 8; ++i) {
            const uint16_t edx = self->words_07c[5] + i;
            RunEntry(self->field_078, edx, edx);
            RunEntry(self->field_078, self->words_07c[6] + i, edx);
            RunEntry(self->field_078, self->words_07c[7] + i, edx);
        }
        RunEntry(self->field_078, self->words_07c[8], self->words_07c[8]);
        RunEntry(self->field_078, self->words_07c[9], self->words_07c[8]);
        RunEntry(self->field_078, self->words_07c[10], self->words_07c[8]);
        gp4::cdecl_<0x005ae990, void>();
        return 0;
    }

    static const uint8_t codes[8] = {0x89, 0x8b, 0x8d, 0x8f, 0x91, 0x93, 0xf5, 0xf7};
    const uint16_t code = codes[self->id];
    self->words_07c[0] = code;
    self->words_07c[1] = code + 1;

    SetValue(self->field_078, code, 3);
    SetValue(self->field_078, self->words_07c[1], 3);
    SetSound(self->field_078, code, 0);
    SetSound(self->field_078, self->words_07c[1], 0);
    RunEntry(self->field_078, code, code);
    RunEntry(self->field_078, self->words_07c[1], code);
    gp4::thiscall_<0x004d4bc0, int>(self);
    QueueLookup(self, code);
    QueueLookup(self, self->words_07c[1]);
    gp4::cdecl_<0x005ae990, void>();
    return 0;
}

GP4_IMPL(0x004ce890, FUN_004ce890, "thiscall(ptr[0x2a0]:{0:u32{=0x005f0e6c}, 4:u16[0..7], 0x54:ptr[8]:{4:u16{=0}}, 0x58:nptr[0x90]:{0x6c:nptr[0x25c]:{0x238:ptr[0xc]:{8:nptr[8]:{4:u32{=0}}}, 0x248:nptr[8]:bytes, 0x258:u32{=0,0xffffffec}}, 0x8d:u8{=0,0xff}}, 0x64:u8{=0}, 0x65:u8{=0}, 0xb8:u8{=0,1}, 0xe8:ptr[0x268]:{0x264:u16}, 0x280*6/4:ptr[0xa8]:{0x9c:u32{=0}, 0xa0:u32{=0}}}) -> i32")
