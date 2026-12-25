#include <gp4/gp4.h>

#define I32(off) (*reinterpret_cast<int32_t*>(self + (off)))
#define PTR(off) (*reinterpret_cast<uint8_t**>(self + (off)))
#define TEXT_AT(off) reinterpret_cast<char*>(self + (off))
#define SCREEN_FLAG(n) (PTR(0x198)[n])
#define BLOCK_FLAG(n) (PTR(0x194)[n])
#define G32(a) GP4_GLOBAL(int32_t, a)

typedef void(__stdcall* DebugStringFn)(const char*);

struct Unknown_0047acb0_Time {
    virtual void Slot00(int32_t ms) = 0;
    virtual void Slot04() = 0;
    virtual void Slot08(char* buffer) = 0;
};

#define TIMER (reinterpret_cast<Unknown_0047acb0_Time*>(self + 0x160))
#define NUMBER_FMT GP4_ARRAY(const char, 0x00642998)

static __forceinline void Hide(uint8_t* list) { gp4::thiscall_<0x0047eda0, void>(list); }
static __forceinline void Mark(uint8_t* list) { gp4::thiscall_<0x0047ed90, void>(list); }
static __forceinline int Draw(uint8_t* list) { return gp4::thiscall_<0x0047f3c0, int>(list); }
static __forceinline int Select(uint8_t* list, int32_t* selected) {
    return gp4::thiscall_<0x0047f330, int>(list, selected);
}

// HUD dashboard update: copies the LCD display values into the object, formats its texts and
// refreshes the element lists that are flagged on.
// FUNCTION: GP4 0x0047acb0
int __fastcall FUN_0047acb0(uint8_t* self, void* /*edx*/) {
    int32_t selected;
    int result;

    PTR(0x198) = GP4_ARRAY(uint8_t, 0x00865fd4);
    PTR(0x194) = GP4_ARRAY(uint8_t, 0x00866014);
    I32(0x40) = G32(0x00865fc4);
    I32(0x0c) = G32(0x008660a0);
    I32(0x10) = G32(0x008660a4);
    I32(0x38) = G32(0x00865fc8);
    I32(0x24) = G32(0x008660f4);
    I32(0x28) = G32(0x0086609c);
    I32(0x190) = G32(0x00865fd0);
    I32(0x2c) = G32(0x00866098);
    I32(0x30) = G32(0x00866094);
    I32(0x34) = G32(0x00865fcc);

    if (GP4_GLOBAL(uint8_t, 0x00865fd9) == 1) {
        gp4::cdecl_<0x005db088, int>(TEXT_AT(0x6b), NUMBER_FMT, G32(0x0086608c));
    }
    if (SCREEN_FLAG(4) == 1) {
        gp4::cdecl_<0x005db088, int>(TEXT_AT(0x61), NUMBER_FMT, G32(0x00866090));
    }
    if (SCREEN_FLAG(0xf) == 1) {
        gp4::cdecl_<0x005db088, int>(TEXT_AT(0x57), NUMBER_FMT, G32(0x00866084));
    }
    if (BLOCK_FLAG(0xa) == 1) {
        Hide(PTR(0x1a4));
        Draw(PTR(0x1a4));
    }
    if (SCREEN_FLAG(9) == 1) {
        gp4::cdecl_<0x00516750, void>();
        I32(0x44) = GP4_GLOBAL(uint32_t, 0x00a6987c) & 0xff;
        if (I32(0x44) < 0) {
            I32(0x44) = 0;
        }
        if (I32(0x44) > 999) {
            I32(0x44) = 999;
        }
        if (BLOCK_FLAG(5) == 1) {
            gp4::thiscall_<0x0047f3f0, int>(PTR(0x19c), 1, I32(0x44));
            Hide(PTR(0x19c));
            Select(PTR(0x19c), &I32(0x10));
        }
        if (BLOCK_FLAG(6) == 1) {
            gp4::thiscall_<0x0047f3f0, int>(PTR(0x1a8), 2, I32(0x44));
            Hide(PTR(0x1a8));
            Select(PTR(0x1a8), &I32(0x10));
        }
    }
    if (SCREEN_FLAG(0xa) == 1) {
        Hide(PTR(0x1a0));
        selected = 0;
        Select(PTR(0x1a0), &selected);
        I32(0x14) = G32(0x008660f8);
        I32(0x18) = G32(0x008660fc);
        I32(0x1c) = G32(0x00866100);
        I32(0x20) = G32(0x00866104);
        gp4::cdecl_<0x005db088, int>(TEXT_AT(0x52), GP4_ARRAY(const char, 0x006433ec), G32(0x008660fc),
                                     G32(0x00866100));
    }
    if (SCREEN_FLAG(2) == 1) {
        TIMER->Slot00(G32(0x00866074));
        TIMER->Slot08(TEXT_AT(0x75));
    }
    if (SCREEN_FLAG(0x16) == 1) {
        Hide(PTR(0x1b0));
        Draw(PTR(0x1b0));
    }
    if (SCREEN_FLAG(0x17) == 1) {
        if (BLOCK_FLAG(0x11) == 1) { Hide(PTR(0x1b4)); Draw(PTR(0x1b4)); }
        if (BLOCK_FLAG(0x12) == 1) { Hide(PTR(0x1b8)); Draw(PTR(0x1b8)); }
        if (BLOCK_FLAG(0x13) == 1) { Hide(PTR(0x1bc)); Draw(PTR(0x1bc)); }
        if (BLOCK_FLAG(0x14) == 1) { Hide(PTR(0x1c0)); Draw(PTR(0x1c0)); }
        if (BLOCK_FLAG(0x15) == 1) { Hide(PTR(0x1c4)); Draw(PTR(0x1c4)); }
        if (BLOCK_FLAG(0x16) == 1) { Hide(PTR(0x1c8)); Draw(PTR(0x1c8)); }
        if (BLOCK_FLAG(0x17) == 1) { Hide(PTR(0x1cc)); Draw(PTR(0x1cc)); }
        if (BLOCK_FLAG(0x18) == 1) { Hide(PTR(0x1d0)); Draw(PTR(0x1d0)); }
        if (BLOCK_FLAG(0x19) == 1) { Hide(PTR(0x1d4)); Draw(PTR(0x1d4)); }
        if (BLOCK_FLAG(0x1a) == 1) { Hide(PTR(0x1d8)); Draw(PTR(0x1d8)); }
        BLOCK_FLAG(0) = 0;
    }
    if (BLOCK_FLAG(8) == 1) {
        gp4::cdecl_<0x005db088, int>(TEXT_AT(0x6b), NUMBER_FMT, G32(0x0086608c));
        Hide(PTR(0x1dc));
        Draw(PTR(0x1dc));
    }
    if (SCREEN_FLAG(0x13) == 1) {
        I32(0x3c) = G32(0x00866054);
        if (I32(0x3c) != 0) {
            Hide(PTR(0x1e0));
            Draw(PTR(0x1e0));
        } else {
            Hide(PTR(0x220));
            Draw(PTR(0x220));
        }
        TIMER->Slot00(G32(0x0086607c));
        gp4::thiscall_<0x0046bdb0, int>(TIMER, TEXT_AT(0x84));
    }
    if (SCREEN_FLAG(0x19) == 1) {
        Hide(PTR(0x1e4));
        Draw(PTR(0x1e4));
        gp4::cdecl_<0x005166d6, void>();
        gp4::cdecl_<0x005db088, int>(TEXT_AT(0x48), NUMBER_FMT,
                                     static_cast<int>(GP4_GLOBAL(int16_t, 0x00a6987c)));
    }
    if (SCREEN_FLAG(0x1a) == 1) {
        uint32_t ms = GP4_GLOBAL(uint32_t, 0x00866080);
        uint32_t minutes;
        uint32_t seconds;
        if (ms >= 3600000) {
            // The original's hour wrap: quotient by 60 times -1251635200 (not a plain modulo).
            ms -= (ms / 60) * 1251635200u;
        }
        if (ms >= 60000) {
            minutes = ms / 60000;
            ms %= 60000;
        } else {
            minutes = 0;
        }
        if (ms >= 1000) {
            seconds = ms / 1000;
        } else {
            seconds = 0;
        }
        gp4::cdecl_<0x005db088, int>(TEXT_AT(0x93), GP4_ARRAY(const char, 0x00640898), minutes, seconds);
    }
    if (BLOCK_FLAG(9) == 1) {
        gp4::cdecl_<0x005db088, int>(TEXT_AT(0x6b), NUMBER_FMT, G32(0x0086608c));
        Hide(PTR(0x1e8));
        Draw(PTR(0x1e8));
    }
    if (SCREEN_FLAG(0x18) == 1) {
        if (BLOCK_FLAG(0x1b) == 1) { Hide(PTR(0x1ec)); Draw(PTR(0x1ec)); }
        if (BLOCK_FLAG(0x1c) == 1) { Hide(PTR(0x1f0)); Draw(PTR(0x1f0)); }
        if (BLOCK_FLAG(0x1d) == 1) { Hide(PTR(0x1f4)); Draw(PTR(0x1f4)); }
        if (SCREEN_FLAG(0x12) != 1) {
            if (BLOCK_FLAG(0x1e) == 1) { Hide(PTR(0x1f8)); Draw(PTR(0x1f8)); }
        }
        if (BLOCK_FLAG(0x1f) == 1) { Hide(PTR(0x1e4)); Draw(PTR(0x1e4)); }
    }
    if (SCREEN_FLAG(0x10) == 1) {
        Mark(PTR(0x1fc));
        Mark(PTR(0x200));
        Mark(PTR(0x204));
        Mark(PTR(0x208));
        Mark(PTR(0x20c));
        Mark(PTR(0x210));
        switch (I32(0x28)) {
        case 0: Hide(PTR(0x1fc)); Draw(PTR(0x1fc)); break;
        case 1: Hide(PTR(0x200)); Draw(PTR(0x200)); break;
        case 2: Hide(PTR(0x204)); Draw(PTR(0x204)); break;
        case 3: Hide(PTR(0x208)); Draw(PTR(0x208)); break;
        case 4: Hide(PTR(0x20c)); Draw(PTR(0x20c)); break;
        case 5: Hide(PTR(0x210)); Draw(PTR(0x210)); break;
        default: Hide(PTR(0x210)); break;
        }
        selected = 0;
        if (I32(0x10) == 2) {
            switch (I32(0x28)) {
            case 0: Select(PTR(0x1fc), &selected); break;
            case 1: Select(PTR(0x200), &selected); break;
            case 2: Select(PTR(0x204), &selected); break;
            case 3: Select(PTR(0x208), &selected); break;
            case 4: Select(PTR(0x20c), &selected); break;
            case 5: Select(PTR(0x210), &selected); break;
            }
        }
        gp4::thiscall_<0x0047a9e0, int>(self);
        Hide(PTR(0x22c));
        Draw(PTR(0x22c));
        if (I32(0x10) == 0 || I32(0x10) == 1) {
            if (I32(0x30) > 8) {
                I32(0x30) = 0;
            }
            if (I32(0x30) > 4) {
                I32(0x30)--;
            }
            gp4::thiscall_<0x0047f3a0, int>(PTR(0x22c), I32(0x30) + 5);
        }
    }
    if (SCREEN_FLAG(0x11) == 1) {
        TIMER->Slot00(G32(0x0086607c));
        TIMER->Slot08(TEXT_AT(0xa2));
    }
    if (SCREEN_FLAG(0x12) == 1) {
        TIMER->Slot00(G32(0x00866078));
        if (gp4::thiscall_<0x0046c150, uint8_t>(TIMER, TEXT_AT(0xb1), G32(0x00866078)) == 1) {
            Hide(PTR(0x218));
            Draw(PTR(0x218));
        }
    }
    if (SCREEN_FLAG(0xb) == 1) {
        const DebugStringFn debugString = GP4_IAT(DebugStringFn, 0x005f0290);
        debugString(GP4_ARRAY(const char, 0x006433d8));
        debugString(GP4_ARRAY(const char, 0x006433d4));
    }
    if (SCREEN_FLAG(0xb) == 1) {
        TIMER->Slot00(G32(0x00866070));
        TIMER->Slot08(TEXT_AT(0xc0));
    }
    if (SCREEN_FLAG(0xc) == 1) {
        Mark(PTR(0x224));
        if (G32(0x00866058) != 0) {
            gp4::thiscall_<0x0047a8f0, int>(self, G32(0x00866068), TEXT_AT(0xd4));
            TIMER->Slot00(G32(0x00866060));
            gp4::thiscall_<0x0046be40, int>(TIMER, TEXT_AT(0xf0), 0, I32(0x23c));
            Hide(PTR(0x224));
            Draw(PTR(0x224));
        }
        Mark(PTR(0x228));
        if (G32(0x0086605c) != 0) {
            TIMER->Slot00(G32(0x00866064));
            gp4::thiscall_<0x0046be40, int>(TIMER, TEXT_AT(0xff), 1, I32(0x23c));
            gp4::thiscall_<0x0047a8f0, int>(self, G32(0x0086606c), TEXT_AT(0xe2));
            Hide(PTR(0x228));
            Draw(PTR(0x228));
        }
    }
    if (SCREEN_FLAG(0x15) == 1) {
        gp4::cdecl_<0x005db088, int>(TEXT_AT(0xcf), NUMBER_FMT, I32(0x38));
        gp4::cdecl_<0x005db088, int>(TEXT_AT(0x52), NUMBER_FMT, I32(0x24));
        Hide(PTR(0x230));
        Draw(PTR(0x230));
        Mark(PTR(0x1fc));
        Mark(PTR(0x200));
        Mark(PTR(0x204));
        Mark(PTR(0x208));
        Mark(PTR(0x20c));
        Mark(PTR(0x210));
        switch (I32(0x28)) {
        case 0: Hide(PTR(0x1fc)); Draw(PTR(0x1fc)); break;
        case 1: Hide(PTR(0x200)); Draw(PTR(0x200)); break;
        case 2: Hide(PTR(0x204)); Draw(PTR(0x204)); break;
        case 3: Hide(PTR(0x208)); Draw(PTR(0x208)); break;
        case 4: Hide(PTR(0x20c)); Draw(PTR(0x20c)); break;
        case 5: Hide(PTR(0x210)); Draw(PTR(0x210)); break;
        default: Hide(PTR(0x210)); break;
        }
        result = I32(0x10);
        selected = 0;
        if (result == 2) {
            result = I32(0x28);
            switch (result) {
            case 0: result = Select(PTR(0x1fc), &selected); break;
            case 1: result = Select(PTR(0x200), &selected); break;
            case 2: result = Select(PTR(0x204), &selected); break;
            case 3: result = Select(PTR(0x208), &selected); break;
            case 4: result = Select(PTR(0x20c), &selected); break;
            case 5: result = Select(PTR(0x210), &selected); break;
            }
        }
        if (I32(0x10) == 1) {
            selected = 0;
            result = Select(PTR(0x230), &selected);
        }
        if (I32(0x10) == 0) {
            selected = 7;
            result = Select(PTR(0x230), &selected);
        }
        if (I32(0x40) != 0) {
            Hide(PTR(0x234));
            result = Draw(PTR(0x234));
        }
    } else {
        result = reinterpret_cast<int>(PTR(0x198));
    }
    if (G32(0x008660a0) == 9) {
        Hide(PTR(0x238));
        Draw(PTR(0x238));
        selected = 0;
        result = Select(PTR(0x238), &selected);
    }
    return result;
}
GP4_IMPL(0x0047acb0, FUN_0047acb0,
    "thiscall(ptr[0x240]:{*bytes, 0x160:u32{=0x005f0818}, 0x164:i32[0..999], 0x168:i32[0..59], 0x16c:i32[0..9], 0x18c:u32{0,1,5000,599999,600000}, 0x19c*40/4:ptr[0x68]:{8:u8{=0,1,2}, 0xc*3/4:ptr[0xc8]:layout=elem_0047f3a0, 0x5c:i32[1..2]}, 0x22c:ptr[0x68]:layout=list_0047f3a0, 0x23c:i32[0..3]}) -> i32; globals=layout=carbg_0066fef0+carno_0066ff6c+order_00418f8f+counter_0040f0dd+tabs_004413b7+state_0044334d+counts_0066ec49; gfields={0x00865fd4*27/1:u8{=0,1,1}, 0x00866014*32/1:u8{=0,1,1}, 0x00865fc4:u32{=0,1}, 0x0086609c:u32{=0,1,2,3,4,5,6}, 0x008660a0:u32{=0,1,9}, 0x008660a4:u32{=0,1,2}, 0x00866094:u32{=0,1,2,3,4,5,6,7,8,9}, 0x00866054:u32{=0,1}, 0x00866058:u32{=0,1}, 0x0086605c:u32{=0,1}, 0x00866060:i32[0..4000000], 0x00866064:i32[0..4000000], 0x00866068:ptr[0x40]:{0:u8{=0x41,0x6d}, 1:u8{=0x20}, 2*6/1:u8{=0x42,0x43,0x20,0}}, 0x0086606c:ptr[0x40]:{0:u8{=0x41,0x6d}, 1:u8{=0x20}, 2*6/1:u8{=0x42,0x43,0x20,0}}, 0x00866070:i32[0..4000000], 0x00866074:i32[0..4000000], 0x00866078:i32[-100000..100000], 0x0086607c:i32[0..4000000], 0x00866080:u32{0,999,1000,59999,60000,3599999,3600000,7265432}, 0x008660f8:i32[32..90], 0x008660fc:i32[32..90], 0x00866100:i32[32..90]}")
