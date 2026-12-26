#include <gp4/gp4.h>
#include <gp4/dinput8.h>

#pragma pack(push, 1)
struct DInputJoyState50 {
    int32_t x;          // 0x00
    int32_t y;          // 0x04
    int32_t z;          // 0x08
    int32_t rx;         // 0x0c
    int32_t ry;         // 0x10
    int32_t rz;         // 0x14
    int32_t slider0;    // 0x18
    uint8_t pad1c[0x14];
    uint8_t buttons[32]; // 0x30
};
#pragma pack(pop)

#define g_dwJoyButtonBitmap GP4_GLOBAL(uint32_t, 0x007a979c)
#define g_dwDInput_JoyDeviceCount GP4_GLOBAL(uint32_t, 0x00ae6af8)
#define g_apDInput_JoyDevices_4 GP4_ARRAY(uint32_t, 0x00ae69a4)
#define g_abDInput_JoyIsThrustmasterFF_4 GP4_ARRAY(uint8_t, 0x00ae6a14)
#define g_abDInput_JoyHasSlider_4 GP4_ARRAY(uint8_t, 0x00ae6ac8)
#define gJoyState0 GP4_GLOBAL(DInputJoyState50, 0x00ae6758)
#define gJoyState1 GP4_GLOBAL(DInputJoyState50, 0x00ae67a8)

static uint32_t vtable_slot(uint32_t object, uint32_t offset) {
    const uint32_t vtable = *reinterpret_cast<uint32_t*>(object);
    return *reinterpret_cast<uint32_t*>(vtable + offset);
}

static uint8_t pack_button_byte(const uint8_t* end, uint32_t edx) {
    for (int i = 0; i < 8; ++i) {
        const uint8_t b = end[-i];
        edx = edx * 2 + ((b & 0x80) ? 1u : 0u);
    }
    return static_cast<uint8_t>(edx);
}

static void poll_device(gp4::Regs& r, uint32_t device, uint32_t state_addr) {
    const uint32_t vtable = *reinterpret_cast<uint32_t*>(device);
    r.eax = device;
    r.ecx = vtable;
    const uint32_t poll = *reinterpret_cast<uint32_t*>(vtable + 0x64);
    const uint32_t poll_args[] = {device};
    gp4::call_regs_stdcall(poll, r, poll_args);

    r.eax = device;
    r.edx = vtable;
    const uint32_t get_state = *reinterpret_cast<uint32_t*>(vtable + 0x24);
    const uint32_t state_args[] = {device, 0x50, state_addr};
    gp4::call_regs_stdcall(get_state, r, state_args);
}

static void reacquire_device(gp4::Regs& r, uint32_t slot) {
    const uint32_t args[] = {slot};
    gp4::call_regs_stdcall(0x00506420, r, args);
}

// Polls up to two DirectInput joysticks, copies their calibrated axes, folds the
// Thrustmaster force-feedback axes back into the state and packs the first eight buttons.
// Name from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): DInput_PollJoysticks.
// FUNCTION: GP4 0x005064f0
void __cdecl DInput_PollJoysticks(gp4::Regs* r) {
    const uint32_t arg0 = GP4_REGS_ARG(0, uint32_t);
    gp4::Regs cur = *r;
    const uint32_t count = g_dwDInput_JoyDeviceCount;
    cur.eax = count;
    cur.ebx = 0;
    g_dwJoyButtonBitmap = 0;

    if (count != 0) {
        poll_device(cur, g_apDInput_JoyDevices_4[0], 0x00ae6758);
        if (static_cast<int32_t>(cur.eax) < 0) {
            reacquire_device(cur, 0);
        } else {
            const uint8_t ff0 = g_abDInput_JoyIsThrustmasterFF_4[0];
            const uint8_t slider0 = g_abDInput_JoyHasSlider_4[0];
            cur.eax = (cur.eax & 0xffffff00u) | (arg0 & 0xffu);
            cur.ecx = (cur.ecx & 0xffffff00u) | ff0;
            cur.edx = (cur.edx & 0xffffff00u) | slider0;

            if ((static_cast<uint8_t>(arg0) & 3) != 0) {
                DInputJoyState50& s = gJoyState0;
                uint32_t y = static_cast<uint32_t>(s.y);
                GP4_GLOBAL(uint32_t, 0x007ab02c) = static_cast<uint32_t>(s.x);
                GP4_GLOBAL(uint32_t, 0x007ab03c) = y;
                if ((cur.ecx & 0xffu) != 0) {
                    const uint32_t rz = static_cast<uint32_t>(s.rz);
                    s.rz = 0;
                    y += rz;
                    const uint32_t z = static_cast<uint32_t>(s.z);
                    y += z;
                    s.z = 0;
                    GP4_GLOBAL(uint32_t, 0x007ab03c) = y;
                    cur.esi = z;
                }
                if ((cur.edx & 0xffu) != 0) {
                    y += static_cast<uint32_t>(s.slider0);
                    GP4_GLOBAL(uint32_t, 0x007ab03c) = y;
                }
                GP4_GLOBAL(uint32_t, 0x007ab04c) = static_cast<uint32_t>(s.z);
                GP4_GLOBAL(uint32_t, 0x007ab05c) = static_cast<uint32_t>(s.rx);
                GP4_GLOBAL(uint32_t, 0x007ab06c) = static_cast<uint32_t>(s.ry);
                GP4_GLOBAL(uint32_t, 0x007ab07c) = static_cast<uint32_t>(s.rz);
                cur.eax = static_cast<uint32_t>(s.rz);
            }

            gp4::Regs axis = cur;
            const uint32_t axis_args[] = {cur.edx, cur.ecx};
            gp4::call_regs_stdcall(0x005036f0, axis, axis_args);
            cur = axis;
            GP4_GLOBAL(uint8_t, 0x007a979c) = pack_button_byte(gJoyState0.buttons + 7, cur.edx);
            cur.ebx = 0;
        }

        if (count > 1) {
            poll_device(cur, g_apDInput_JoyDevices_4[1], 0x00ae67a8);
            if (static_cast<int32_t>(cur.eax) < 0) {
                reacquire_device(cur, 1);
                r->eax = (cur.eax & 0xffffff00u) | 1u;
                r->ecx = cur.ecx;
                r->edx = cur.edx;
                return;
            }

            if ((static_cast<uint8_t>(arg0) & 0xfc) != 0) {
                DInputJoyState50& s = gJoyState1;
                uint32_t y = static_cast<uint32_t>(s.y);
                cur.ecx = (cur.ecx & 0xffffff00u) | g_abDInput_JoyIsThrustmasterFF_4[1];
                GP4_GLOBAL(uint32_t, 0x007ab08c) = static_cast<uint32_t>(s.x);
                GP4_GLOBAL(uint32_t, 0x007ab09c) = y;
                if ((cur.ecx & 0xffu) != 0) {
                    const uint32_t rz = static_cast<uint32_t>(s.rz);
                    s.rz = 0;
                    y += rz;
                    const uint32_t z = static_cast<uint32_t>(s.z);
                    y += z;
                    s.z = 0;
                    GP4_GLOBAL(uint32_t, 0x007ab09c) = y;
                }
                if (g_abDInput_JoyHasSlider_4[1] != 0) {
                    y += static_cast<uint32_t>(s.slider0);
                    GP4_GLOBAL(uint32_t, 0x007ab09c) = y;
                }
                cur.edx = static_cast<uint32_t>(s.z);
                cur.eax = static_cast<uint32_t>(s.rx);
                cur.ecx = static_cast<uint32_t>(s.ry);
                GP4_GLOBAL(uint32_t, 0x007ab0ac) = cur.edx;
                cur.edx = static_cast<uint32_t>(s.rz);
                GP4_GLOBAL(uint32_t, 0x007ab0bc) = cur.eax;
                GP4_GLOBAL(uint32_t, 0x007ab0cc) = cur.ecx;
                GP4_GLOBAL(uint32_t, 0x007ab0dc) = cur.edx;
            }
            GP4_GLOBAL(uint8_t, 0x007a979e) = pack_button_byte(gJoyState1.buttons + 7, cur.edx);
        }
    }

    r->eax = (cur.eax & 0xffffff00u) | 1u;
    r->ecx = cur.ecx;
    r->edx = cur.edx;
}
GP4_IMPL(0x005064f0, DInput_PollJoysticks, "regs(ecx:u32, edx:u32, arg0:i32{0,1,2,3,4,5,0x52,0xff}) -> (eax,ecx,edx); gfields={0x00ae6af8:u32{=0,1,2}, 0x00ae69a4:ptr[16]:com=IDirectInputDevice8A, 0x00ae69a8:ptr[16]:com=IDirectInputDevice8A, 0x00ae6a14:u8{=0,1}, 0x00ae6a15:u8{=0,1}, 0x00ae6ac8:u8{=0,1}, 0x00ae6ac9:u8{=0,1}, 0x00abc07c:u32{=0,1}}; pop=4")
