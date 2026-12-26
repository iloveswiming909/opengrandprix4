#include <gp4/gp4.h>

#define EventHead GP4_GLOBAL(int32_t, 0x00a9f520)
#define EventTail GP4_GLOBAL(int32_t, 0x00a9f524)
#define EventPending GP4_GLOBAL(uint8_t, 0x00a9f528)

typedef void (__stdcall* OutputDebugStringA_t)(const char*);

struct EventRecord {
    int32_t Field[13];
};

// Queues a 13-dword continue event in the 40-entry ring at 0x00a9ed00, unless the event system
// handles it itself; an event already queued with the same second field is refused.
// FUNCTION: GP4 0x004f4c00
void __fastcall FUN_004f4c00(void* self, void* /*edx*/, int32_t a1, int32_t a2, int32_t a3, int32_t a4,
                             int32_t a5, int32_t a6, int32_t a7, int32_t a8, int32_t a9, int32_t a10,
                             int32_t a11, int32_t a12, int32_t a13) {
    if (gp4::thiscall_<0x004f4cf0, uint8_t>(self, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13)) {
        return;
    }
    int32_t head = EventHead;
    int32_t tail = EventTail;
    EventRecord* queue = GP4_ARRAY(EventRecord, 0x00a9ed00);
    for (int32_t i = head; i != tail; i = (i + 1) % 0x28) {
        if (queue[i].Field[1] == a2) {
            GP4_IAT(OutputDebugStringA_t, 0x5f0290)("** AddContinueEvent: Already received event for this crew.\n");
            return;
        }
    }
    EventRecord* e = &queue[tail];
    ++tail;
    e->Field[0] = a1;
    e->Field[1] = a2;
    EventTail = tail;
    e->Field[2] = a3;
    e->Field[3] = a4;
    e->Field[4] = a5;
    const int32_t rest[8] = {a6, a7, a8, a9, a10, a11, a12, a13};
    for (int k = 0; k < 8; ++k) {
        e->Field[5 + k] = rest[k];
    }
    if (tail >= 0x28) {
        tail = 0;
        EventTail = 0;
    }
    if (tail == head && EventPending) {
        GP4_IAT(OutputDebugStringA_t, 0x5f0290)("ERROR: Event buffer full.\n");
    }
    EventPending = 1;
}
GP4_IMPL(0x004f4c00, FUN_004f4c00, "thiscall(ptr[0x100]:bytes, i32, u32{=0,1,2,3}, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32) -> void; gfields={0x00a9ed04*40/0x34:u32{=0,1,2,9}, 0x00a9f520:u32{=0,1,38,39}, 0x00a9f524:u32{=0,1,38,39}, 0x00a9f528:u8{=0,1}}")
