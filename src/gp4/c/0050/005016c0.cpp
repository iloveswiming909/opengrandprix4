#include <gp4/gp4.h>

#define g_nQueueReadIdx GP4_GLOBAL(uint32_t, 0x00abc06c)

static __declspec(noinline) int DrainQueue(const int* unset) {
    int lastEvent = unset[1];
    for (;;) {
        int historyCount = GP4_GLOBAL(int, 0x00abc060);
        uint32_t readIdx = g_nQueueReadIdx;
        uint8_t* item;
        int controlId;
        uint32_t value;
        bool viewOtherTrack;
        bool skip;

        do {
            if (readIdx >= 0x20) {
                readIdx = 0;
                g_nQueueReadIdx = readIdx;
            }
            if (readIdx == GP4_GLOBAL(uint32_t, 0x00abc068)) {
                return lastEvent;
            }
            lastEvent = GP4_ARRAY(int, 0x00abbc90)[readIdx * 5];
            controlId = GP4_ARRAY(int, 0x00abbc94)[readIdx * 5];
            if (lastEvent == 0) {
                return 0;
            }
            GP4_ARRAY(int, 0x00abbc90)[readIdx * 5] = 0;
            GP4_ARRAY(int, 0x00abbc94)[readIdx * 5] = 0;
            readIdx++;
            skip = false;
            g_nQueueReadIdx = readIdx;
            GP4_GLOBAL(int, 0x00abc098) = lastEvent;
            for (int i = 0; i < historyCount; i++) {
                if (lastEvent == GP4_ARRAY(int, 0x00abbf60)[i]) {
                    skip = true;
                }
            }
            GP4_ARRAY(int, 0x00abbf60)[historyCount] = lastEvent;
            if (historyCount < 0xf) {
                historyCount++;
                GP4_GLOBAL(int, 0x00abc060) = historyCount;
            }
            if (controlId == 0x73) {
                skip = true;
            }
            GP4_GLOBAL(uint8_t, 0x0082fd6a) |= 2;

            uint8_t** const menuDef = GP4_GLOBAL(uint8_t**, 0x0082fd34);
            if (menuDef == 0) {
                return 0;
            }
            item = *menuDef;
            for (int n = lastEvent - 1; n != 0; n--) {
                if (item == 0) {
                    return 0;
                }
                item = *reinterpret_cast<uint8_t**>(item);
            }
            if (item == 0) {
                return 0;
            }
            const uint32_t handler = GP4_FIELD(uint32_t, item, 0x1a);
            viewOtherTrack = handler == 0x005297f7 || handler == 0x0052988d;

            GP4_GLOBAL(int, 0x0082fd88) = lastEvent;
            value = 0;
            switch (GP4_FIELD(uint8_t, item, 0xd) & 3) {
            case 0:
                value = *GP4_FIELD(uint8_t*, item, 0xe);
                break;
            case 1:
                value = *GP4_FIELD(uint16_t*, item, 0xe);
                break;
            case 2:
                value = *GP4_FIELD(uint32_t*, item, 0xe);
                break;
            }
            GP4_GLOBAL(uint32_t, 0x0082fd8c) = value;
            GP4_GLOBAL(uint32_t, 0x0082fd90) = value;
            GP4_GLOBAL(uint8_t, 0x0082fd84) = 0xff;
            GP4_GLOBAL(uint8_t, 0x0082fd45) = static_cast<uint8_t>(lastEvent);
            if (GP4_FIELD(int8_t, item, 0x1e) < 0) {
                GP4_GLOBAL(uint8_t, 0x0081e4fa) = 0xff;
            }
        } while (skip);

        gp4::Regs send = {};
        if (!viewOtherTrack) {
            GP4_GLOBAL(uint8_t*, 0x00a69878) = item;
            GP4_GLOBAL(uint32_t, 0x00a6987c) = GP4_FIELD(uint32_t, item, 0xe);
            GP4_GLOBAL(uint32_t, 0x00a69880) = 2;
            send.eax = value & 0xffffff00u;
            gp4::call_regs(0x0053d2c1, send);
        } else if (GP4_GLOBAL(uint8_t, 0x0081d1e8) == 0) {
            GP4_GLOBAL(uint8_t*, 0x00a69878) = item;
            send.eax = GP4_FIELD(uint32_t, item, 0xe);
            GP4_GLOBAL(uint32_t, 0x00a6987c) = send.eax;
            GP4_GLOBAL(uint32_t, 0x00a69880) = 2;
            gp4::call_regs(0x0053d2c1, send);
            return 0;
        }
        GP4_GLOBAL(uint8_t*, 0x00a69878) = item;
        send.eax = GP4_FIELD(uint32_t, item, 0xe);
        GP4_GLOBAL(uint32_t, 0x00a6987c) = send.eax;
        GP4_GLOBAL(uint32_t, 0x00a69880) = 5;
        gp4::call_regs(0x0053d2c1, send);

        if (controlId != 0) {
            uint32_t table;
            switch (GP4_GLOBAL(int, 0x0066a200)) {
            case 4:
            case 0x1f:
                if (lastEvent == 0x60 || lastEvent == 0x61) {
                    const int* const current = gp4::cdecl_<0x005b4bb0, int*>(0x1fc);
                    gp4::Regs enable = {};
                    const uint32_t args[2] = {0x604, static_cast<uint32_t>(*current != 0)};
                    gp4::call_regs_cdecl(0x005b4da0, enable, args);
                }
                table = 0x0066b540;
                break;
            case 0x27:
                table = 0x0066b188;
                break;
            case 0x31:
                if (controlId == 0xba) {
                    gp4::cdecl_<0x00502f20, int>();
                    gp4::cdecl_<0x005427f9, int>();
                }
                table = 0x0066b028;
                break;
            default:
                table = 0x0066a6b0;
                break;
            }
            gp4::Regs find = {};
            const uint32_t findArgs[2] = {static_cast<uint32_t>(controlId), table};
            gp4::call_regs_stdcall(0x00503b30, find, findArgs);
            const uint32_t entry = find.eax;
            if (entry != 0xffffffffu && *reinterpret_cast<int*>(entry) != 0xa4) {
                const uint32_t args[1] = {entry};
                gp4::call_regs_stdcall(0x00503f70, find, args);
            }
        }
    }
}

// Drains the menu bridge event queue: records each event in the history list, sends the pointer events to the
// menu item it names and, for events with a control id, applies that control's option table entry.
// FUNCTION: GP4 0x005016c0
int __cdecl MenuBridge_ProcessQueuedLegacyItems() {
    // The original never initialises its "last event" local: with the queue empty on entry it returns whatever
    // the stack slot at entry esp - 0x14 holds. Element 1 of this unset array occupies that slot
    // (below the saved ebp).
    int unset[5];
    return DrainQueue(unset);
}
GP4_IMPL(0x005016c0, MenuBridge_ProcessQueuedLegacyItems, "cdecl() -> i32; gfields={0x00abc060:u32[0..15], 0x00abc06c:u32{=0,1,2,3,0x1f,0x20,0x21}, 0x00abc068:u32{=0,1,2,3,4,5}, 0x00abbc90*32/20:u32{=0,1,2,3,7,0x60,0x61,0x60,0x61}, 0x00abbc94*32/20:u32{=0,1,0x73,0xba,0xba,0xba,2}, 0x00abbf60*16/4:u32{=8,9,10,11,12,1,0x60}, 0x0082fd34:u32{=0,0xa70000,0xa70000,0xa70000,0xa70000,0xa70000,0xa70000}, 0x00a70000:u32{=0,0xa70100,0xa70100,0xa70100,0xa70100,0xa70100,0xa70100}, 0x00a70100:u32{=0,0xa70140,0xa70140,0xa70140}, 0x00a7010d:u8[0..3], 0x00a7010e:u32{=0x00a70300}, 0x00a7011a:u32{=0x0050193c,0x005297f7,0x0052988d}, 0x00a7011e:u8{=0,0x80,0x7f}, 0x00a70300:u32, 0x00a70140:u32{=0xa70180}, 0x00a7014d:u8[0..3], 0x00a7014e:u32{=0x00a70310}, 0x00a7015a:u32{=0x0050193c,0x005297f7,0x0052988d}, 0x00a7015e:u8{=0,0x80,0x7f}, 0x00a70310:u32, 0x00a70180:u32{=0xa70180,0xa70180,0xa70180,0xa70180,0xa70180,0}, 0x00a7018d:u8[0..3], 0x00a7018e:u32{=0x00a70320}, 0x00a7019a:u32{=0x0050193c,0x005297f7,0x0052988d}, 0x00a7019e:u8{=0,0x80,0x7f}, 0x00a70320:u32, 0x0082fd6a:u8, 0x0081d1e8:u8{=0,1,0xff}, 0x0066a200:u32{=4,0x1f,0x27,0x31,0,5,0x40}, 0x00a70800:u32{=0,1}, 0x00a70804:u32{=0,5}, 0x00a70810:u32{=0xa4,1}, 0x00a70820:u32{=0xa3}}; model=0x53d2c1+0x5b4bb0+0x5b4da0+0x502f20+0x5427f9+0x503b30+0x503f70")
