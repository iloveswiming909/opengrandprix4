#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_005f0c10 GP4_GLOBAL(double, 0x005f0c10)
#define g_dwBridgeVar_87C GP4_GLOBAL(int32_t, 0x00a6987c)
#define g_dwBridgeVar_880 GP4_GLOBAL(int32_t, 0x00a69880)

static int32_t& I32_004c2500(uint8_t* base, uint32_t offset) {
    return *reinterpret_cast<int32_t*>(base + offset);
}

static double& F64_004c2500(uint8_t* base, uint32_t offset) {
    return *reinterpret_cast<double*>(base + offset);
}

static uint8_t* Entry_004c2500(uint8_t* self, int32_t index) {
    return self + index * 0x98;
}

static void Call_0051634b() {
    gp4::Regs regs{};
    gp4::call_regs(0x0051634b, regs);
}

static void Call_005164f1() {
    gp4::Regs regs{};
    gp4::call_regs(0x005164f1, regs);
}

static void Call_00516667() {
    gp4::Regs regs{};
    gp4::call_regs(0x00516667, regs);
}

static void Call_00516686() {
    gp4::Regs regs{};
    gp4::call_regs(0x00516686, regs);
}

static void Call_00516697() {
    gp4::Regs regs{};
    gp4::call_regs(0x00516697, regs);
}

static void Call_005166ae() {
    gp4::Regs regs{};
    gp4::call_regs(0x005166ae, regs);
}

static void Call_005166c5() {
    gp4::Regs regs{};
    gp4::call_regs(0x005166c5, regs);
}

static void Call_00516792() {
    gp4::Regs regs{};
    gp4::call_regs(0x00516792, regs);
}

static void Call_005167ab() {
    gp4::Regs regs{};
    gp4::call_regs(0x005167ab, regs);
}

static void Call_0051682d() {
    gp4::Regs regs{};
    gp4::call_regs(0x0051682d, regs);
}

static void Call_00516840() {
    gp4::Regs regs{};
    gp4::call_regs(0x00516840, regs);
}

// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_dwBridgeVar_87C, g_dwBridgeVar_880.
// FUNCTION: GP4 0x004c2500
int32_t __fastcall CGP4TVOverlay_RenderElement(uint8_t* self, void* /*edx*/) {
    if (I32_004c2500(self, 0x08) == 1) {
        gp4::thiscall_<0x004c2c70, void>(self);
        Call_00516840();
        I32_004c2500(Entry_004c2500(self, I32_004c2500(self, 0x0c)), 0x80) = g_dwBridgeVar_87C;
    }
    if (I32_004c2500(self, 0x08) == 2) {
        gp4::thiscall_<0x004c2c70, void>(self);
    }
    if (I32_004c2500(self, 0x08) == 6) {
        gp4::thiscall_<0x004c2c70, void>(self);
        Call_005164f1();
        uint8_t* entry = Entry_004c2500(self, I32_004c2500(self, 0x0c));
        I32_004c2500(entry, 0x70) = g_dwBridgeVar_87C;
        I32_004c2500(entry, 0x74) = 0x649;
        I32_004c2500(entry, 0x90) = 1;
    }

    int32_t result = I32_004c2500(self, 0x08);
    if (I32_004c2500(self, 0x08) == 3) {
        gp4::thiscall_<0x004c2c70, void>(self);
        uint8_t* selected = Entry_004c2500(self, I32_004c2500(self, 0x10));
        if (I32_004c2500(selected, 0x7c) == 0x20000000) {
            I32_004c2500(selected, 0x7c) = I32_004c2500(selected, 0xfc);
            I32_004c2500(self, 0xdd8 + I32_004c2500(self, 0xe30) * 4) = I32_004c2500(self, 0x10);
            ++I32_004c2500(self, 0xe30);
        }
        for (int32_t i = 0; i < 7; ++i) {
            const int32_t candidate = I32_004c2500(self, 0xd84 + i * 4);
            result = candidate;
            if (candidate == 99999) {
                continue;
            }
            uint8_t* entry = Entry_004c2500(self, candidate);
            if (I32_004c2500(entry, 0x7c) != 0x20000000) {
                continue;
            }
            if (I32_004c2500(entry, 0x100) == 2) {
                uint8_t* current = Entry_004c2500(self, I32_004c2500(self, 0x10));
                I32_004c2500(entry, 0x7c) = I32_004c2500(current, 0x7c) - I32_004c2500(entry, 0xfc);
                I32_004c2500(self, 0xdd8 + I32_004c2500(self, 0xe30) * 4) = candidate;
                ++I32_004c2500(self, 0xe30);
                result = I32_004c2500(self, 0xe30);
            }
            else {
                I32_004c2500(self, 0xddc + i * 4) = candidate;
            }
        }
    }
    if (I32_004c2500(self, 0x08) == 7) {
        uint8_t* entry = Entry_004c2500(self, I32_004c2500(self, 0x0c));
        I32_004c2500(entry, 0x84) = 1;
        Call_0051682d();
        I32_004c2500(entry, 0xcc) = g_dwBridgeVar_87C;
        result = g_dwBridgeVar_87C;
    }
    if (I32_004c2500(self, 0x08) == 9) {
        Call_0051634b();
        uint8_t* entry = Entry_004c2500(self, I32_004c2500(self, 0x0c));
        I32_004c2500(entry, 0xe8) = g_dwBridgeVar_87C;
        result = g_dwBridgeVar_87C;
    }
    if (I32_004c2500(self, 0x08) == 0xf) {
        Call_0051634b();
        uint8_t* entry = Entry_004c2500(self, I32_004c2500(self, 0x0c));
        I32_004c2500(entry, 0xe8) = g_dwBridgeVar_87C;
        result = g_dwBridgeVar_87C;
    }
    if (I32_004c2500(self, 0x08) == 0xa) {
        gp4::thiscall_<0x004c2c70, void>(self);
        Call_00516686();
        uint8_t* entry = Entry_004c2500(self, I32_004c2500(self, 0x0c));
        I32_004c2500(entry, 0xec) = g_dwBridgeVar_87C;
        Call_00516697();
        I32_004c2500(entry, 0xf0) = g_dwBridgeVar_87C;
        Call_005167ab();
        I32_004c2500(self, 0x1b10) = g_dwBridgeVar_87C;
        Call_00516667();
        F64_004c2500(entry, 0xd8) = static_cast<double>(g_dwBridgeVar_87C);
        F64_004c2500(entry, 0xd8) = F64_004c2500(entry, 0xd8) * DAT_005f0c10;
        result = static_cast<int32_t>(reinterpret_cast<uintptr_t>(entry + 0xd8));
    }
    if (I32_004c2500(self, 0x08) == 0xb) {
        gp4::thiscall_<0x004c2c70, void>(self);
        Call_005166c5();
        uint8_t* entry = Entry_004c2500(self, I32_004c2500(self, 0x0c));
        I32_004c2500(entry, 0xf4) = g_dwBridgeVar_87C;
        Call_005166ae();
        I32_004c2500(entry, 0xf8) = g_dwBridgeVar_87C;
        Call_00516667();
        F64_004c2500(entry, 0xd8) = static_cast<double>(g_dwBridgeVar_87C);
        F64_004c2500(entry, 0xd8) = F64_004c2500(entry, 0xd8) * DAT_005f0c10;
        result = static_cast<int32_t>(reinterpret_cast<uintptr_t>(entry + 0xd8));
    }
    if (I32_004c2500(self, 0x08) == 8) {
        gp4::thiscall_<0x004c2c70, void>(self);
        Call_00516792();
        uint8_t* entry = Entry_004c2500(self, I32_004c2500(self, 0x0c));
        I32_004c2500(entry, 0xfc) = g_dwBridgeVar_87C;
        I32_004c2500(entry, 0x90) = g_dwBridgeVar_880;
        Call_005167ab();
        I32_004c2500(self, 0x1b10) = g_dwBridgeVar_87C;
        if (g_dwBridgeVar_87C == 0x20000000) {
            I32_004c2500(entry, 0x74) = 0x20000000;
        }
        else {
            I32_004c2500(entry, 0x74) = I32_004c2500(entry, 0xfc) - g_dwBridgeVar_87C;
        }
        Call_00516667();
        F64_004c2500(entry, 0xd8) = static_cast<double>(g_dwBridgeVar_87C);
        F64_004c2500(entry, 0xd8) = F64_004c2500(entry, 0xd8) * DAT_005f0c10;
        result = static_cast<int32_t>(reinterpret_cast<uintptr_t>(entry + 0xd8));
    }
    return result;
}
GP4_IMPL(0x004c2500, CGP4TVOverlay_RenderElement, "thiscall(ptr[0x1b18]:{*bytes, 0x8:u32{=0,1,2,3,6,7,8,9,10,11,15}, 0xc:i32[0..21], 0x10:i32[0..21], 0x7c*22/0x98:u32{=0x20000000,0}, 0x100*22/0x98:u32{=2,0}, 0xd84*7/4:u32{0x1869f,0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21}, 0xe30:i32[0..21]}) -> i32; globals=fuzz:i32+layout=carbg_0066fef0+state_0044334d+clock_0066d814+sel_0051634b+order_00675958+keys_006759c8+ptr_00679d30+time_0040ed93+carno_0066ff6c+order_00418f8f; gfields={0x007c2ea9:u8{=0,0x80}, 0x00675958*22/1:u8[1..26], 0x00675970*22/4:u32{=0x20000000,0}, 0x007c31dc*22/1:u8[1..26], 0x0066ff6c*22/0x41c:u8[1..22], 0x0066ff6a*22/0x41c:u8{=0,0x40,0x80,1}}")
