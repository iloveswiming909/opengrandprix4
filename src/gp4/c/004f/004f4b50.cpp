#include <gp4/gp4.h>

#pragma pack(push, 1)
struct TweenEvent { uint32_t head[5]; uint32_t tail[8]; };
#pragma pack(pop)

#define EventQueue GP4_ARRAY(TweenEvent, 0x00a9ed00)
#define EventRead GP4_GLOBAL(int32_t, 0x00a9f520)
#define EventWrite GP4_GLOBAL(int32_t, 0x00a9f524)
#define EventPending GP4_GLOBAL(uint8_t, 0x00a9f528)

typedef void (__stdcall* OutputDebugStringA_t)(const char*);

// Offers the event to TweenSysEvents_Event; when not consumed, appends it to the 40-entry ring.
// FUNCTION: GP4 0x004f4b50
void __fastcall FUN_004f4b50(void* self, void* /*edx*/, TweenEvent e)
{
    if (!gp4::thiscall_<0x004f4cf0, uint8_t>(self, e)) {
        TweenEvent* slot = &EventQueue[EventWrite];
        int32_t next = EventWrite + 1;
        slot->head[0] = e.head[0];
        slot->head[1] = e.head[1];
        EventWrite = next;
        slot->head[2] = e.head[2];
        slot->head[3] = e.head[3];
        slot->head[4] = e.head[4];
        for (int i = 0; i < 8; ++i)
            slot->tail[i] = e.tail[i];
        if (next >= 40) {
            next = 0;
            EventWrite = 0;
        }
        if (next == EventRead && EventPending)
            GP4_IAT(OutputDebugStringA_t, 0x5f0290)("ERROR: Event buffer full.\n");
        EventPending = 1;
    }
}
GP4_IMPL(0x004f4b50, FUN_004f4b50, "thiscall(ptr[0x100]:bytes, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32, i32) -> void; gfields={0x00a9f520:i32[0..39], 0x00a9f524:i32[0..39], 0x00a9f528:u8{=0,1}}")
