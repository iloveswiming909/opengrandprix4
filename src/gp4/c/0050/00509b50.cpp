#include <gp4/gp4.h>

typedef int32_t(__stdcall* PeekMessageFn)(void*, void*, uint32_t, uint32_t, uint32_t);
typedef int32_t(__stdcall* GetMessageFn)(void*, void*, uint32_t, uint32_t);
typedef int32_t(__stdcall* MessagePumpFn)(void*);
typedef void(__stdcall* SleepFn)(uint32_t);

#define MSG_BUFFER GP4_ARRAY(uint8_t, 0x00b1c7f4)
#define QUIT_FLAG GP4_GLOBAL(int32_t, 0x00b1c8c8)

static __declspec(noinline) int32_t PeekQueue(void* msg) {
    return GP4_IAT(PeekMessageFn, 0x005f0300)(msg, nullptr, 0, 0, 0);
}
static __declspec(noinline) int32_t GetQueued(void* msg) {
    return GP4_IAT(GetMessageFn, 0x005f02fc)(msg, nullptr, 0, 0);
}
static __declspec(noinline) void Translate(void* msg) {
    GP4_IAT(MessagePumpFn, 0x005f02f8)(msg);
}
static __declspec(noinline) void Dispatch(void* msg) {
    GP4_IAT(MessagePumpFn, 0x005f02f4)(msg);
}
static __declspec(noinline) void SleepMs(uint32_t ms) {
    GP4_IAT(SleepFn, 0x005f024c)(ms);
}

// Message pump: until the quit flag at 0x00b1c8c8 is set, drains the window message queue into the
// MSG at 0x00b1c7f4 (flagging 0x0066d0d9 when the message id equals the global at 0x00b1c7dc),
// then sleeps 250 ms. Returns the flag in eax.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00509b50
void __cdecl Win_WaitWhileInactive_PumpMessages(gp4::Regs* r) {
    while (QUIT_FLAG == 0) {
        void* msg = MSG_BUFFER;
        int32_t pending = PeekQueue(msg);
        while (pending != 0) {
            int32_t got = GetQueued(msg);
            if (got != -1) {
                if (got == 0) break;
                if (GP4_GLOBAL(int32_t, 0x00b1c7f8) == GP4_GLOBAL(int32_t, 0x00b1c7dc)) {
                    GP4_GLOBAL(uint8_t, 0x0066d0d9) = 1;
                }
                Translate(msg);
                Dispatch(msg);
            }
            pending = PeekQueue(msg);
        }
        // ecx and edx leave this function as Sleep leaves them.
        const uint32_t ms[1] = {0xfa};
        gp4::call_regs_stdcall(GP4_GLOBAL(uint32_t, 0x005f024c), *r, ms);
    }
    r->eax = (uint32_t)QUIT_FLAG;
}
GP4_IMPL(0x00509b50, Win_WaitWhileInactive_PumpMessages, "regs(ecx:u32, edx:u32) -> (eax, ecx, edx); globals=fuzz:i32; env=messages; gfields={0x00b1c7dc:u32{=0xc0a1}, 0x00b1c8c8:u32{=0,0,1}}")
