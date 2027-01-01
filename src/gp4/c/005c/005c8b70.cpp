#include <gp4/gp4.h>

typedef uint32_t(__stdcall* WaitForSingleObject_t)(uint32_t handle, uint32_t milliseconds);
typedef int32_t(__stdcall* ReleaseMutex_t)(uint32_t handle);

#pragma pack(push, 1)
struct InputEvent {
    uint32_t unknown00;
    uint32_t code;
    uint32_t x;
    uint32_t y;
    union {
        uint16_t flags;
        uint32_t flagsDword;
    };
};
struct Unknown_005c8b70 {
    void* keyboard;
    void* mouse;
    uint8_t queue[0x48];
    InputEvent event;
    uint8_t unknown64[0x34];
    uint32_t mutex;
};
#pragma pack(pop)
enum { kInfinite = -1 };

// Reads the mouse and the keyboard and returns the oldest event, or an empty one. Only the lower half of the flags is set.
// FUNCTION: GP4 0x005c8b70
InputEvent* __fastcall FUN_005c8b70(Unknown_005c8b70* self, void* /*edx*/, InputEvent* result)
{
    void* const mouse = self->mouse;
    self->event.code = 0;
    self->event.x = 0;
    self->event.y = 0;
    self->event.flags = 0;
    self->event.unknown00 = 0;
    if (mouse != 0) gp4::thiscall_<0x005c7eb0, void>(self);  // MenuInput_PollMouse
    if (self->keyboard != 0) gp4::thiscall_<0x005c8170, void>(self);
    GP4_IAT(WaitForSingleObject_t, 0x005f0284)(self->mutex, static_cast<uint32_t>(kInfinite));
    const InputEvent* const oldest = gp4::thiscall_<0x005c7ac0, const InputEvent*>(self->queue);
    if (oldest != 0) {
        self->event.x = oldest->x;
        self->event.y = oldest->y;
        self->event.flags = oldest->flags;
        self->event.code = oldest->code;
    }
    GP4_IAT(ReleaseMutex_t, 0x005f0288)(self->mutex);
    *result = self->event;
    return result;
}
GP4_IMPL(0x005c8b70, FUN_005c8b70, "thiscall(ptr[0xa0]:{*bytes, 0:nptr[4]:bytes, 4:nptr[4]:bytes}, ptr[0x14]:bytes) -> u32; model=0x5c7eb0+0x5c8170+0x5c7ac0")
