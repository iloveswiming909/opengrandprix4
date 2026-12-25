#include <gp4/gp4.h>

typedef int(__stdcall* OutputDebugStringA_t)(const char*);

#define g_dwDInput_JoyDeviceCount GP4_GLOBAL(uint32_t, 0x00ae6af8)
#define g_apDInput_JoyDevices_4 GP4_ARRAY(uint32_t*, 0x00ae69a4)
#define g_abDInput_JoyState_4x0x50 GP4_ARRAY(uint8_t, 0x00ae6758)
#define DAT_00ae6a1c GP4_ARRAY(uint8_t, 0x00ae6a1c)
#define g_bFFB_MasterEnable_NoWriter GP4_GLOBAL(uint8_t, 0x007a8e0c)
#define g_apDInput_JoyEffects_4x10 GP4_ARRAY(uint32_t*, 0x00ae68b8)

static __forceinline uint32_t Addr(const void* p) { return reinterpret_cast<uint32_t>(p); }

// Re-acquires joystick `joy` and, when it has force feedback, downloads and restarts its effects
// (device vtable +0x1c Acquire, +0x24 GetDeviceState; effect +0x28 Download, +0x1c Start).
// Only al is the boolean result; eax, ecx and edx otherwise keep what the last call or load left,
// so the calls are made with live registers.
// FUNCTION: GP4 0x00506420
void __cdecl DInput_ReacquireDeviceAndRestartEffects(gp4::Regs* r, int joy) {
    const OutputDebugStringA_t debugString = GP4_IAT(OutputDebugStringA_t, 0x005f0290);
    gp4::Regs c = *r;
    const uint32_t hello[1] = {Addr("\nReAquiring")};
    gp4::call_regs_stdcall(reinterpret_cast<uintptr_t>(debugString), c, hello);
    bool ok = true;
    c.eax = g_dwDInput_JoyDeviceCount;
    if (c.eax != 0) {
        uint32_t* device = g_apDInput_JoyDevices_4[joy];
        c.eax = Addr(device);
        c.ecx = device[0];
        const uint32_t self1[1] = {Addr(device)};
        gp4::call_regs_stdcall(reinterpret_cast<uint32_t*>(device[0])[7], c, self1);
        if (static_cast<int32_t>(c.eax) < 0) {
            ok = false;
        } else {
            device = g_apDInput_JoyDevices_4[joy];
            c.eax = Addr(device);
            c.ecx = Addr(g_abDInput_JoyState_4x0x50 + joy * 0x50);
            c.edx = device[0];
            const uint32_t state[3] = {Addr(device), 0x50, c.ecx};
            gp4::call_regs_stdcall(reinterpret_cast<uint32_t*>(device[0])[9], c, state);
            const int32_t hr = static_cast<int32_t>(c.eax);
            c.edx = joy * 5;
            c.eax = joy * 11;
            c.ecx = *reinterpret_cast<uint32_t*>(DAT_00ae6a1c + joy * 0x2c);
            if ((c.ecx & 0x100) != 0 && g_bFFB_MasterEnable_NoWriter != 0) {
                c.ecx = joy * 5;
                uint32_t** effects = g_apDInput_JoyEffects_4x10 + joy * 10;
                for (int i = 0; i < 10; ++i) {
                    uint32_t* effect = effects[i];
                    c.eax = Addr(effect);
                    if (effect != 0) {
                        c.edx = effect[0];
                        const uint32_t self2[1] = {Addr(effect)};
                        gp4::call_regs_stdcall(reinterpret_cast<uint32_t*>(effect[0])[10], c, self2);
                        if (static_cast<int32_t>(c.eax) >= 0) {
                            effect = effects[i];
                            c.eax = Addr(effect);
                            c.ecx = effect[0];
                            const uint32_t start[3] = {Addr(effect), 1, 0};
                            gp4::call_regs_stdcall(reinterpret_cast<uint32_t*>(effect[0])[7], c, start);
                        }
                    }
                    if (hr < 0) {
                        const uint32_t message[1] = {Addr("Could not re-initialise force feedback for joystick\n")};
                        gp4::call_regs_stdcall(reinterpret_cast<uintptr_t>(debugString), c, message);
                        ok = false;
                        break;
                    }
                }
            }
        }
    }
    r->eax = (c.eax & ~0xffu) | (ok ? 1u : 0u);
    r->ecx = c.ecx;
    r->edx = c.edx;
}
GP4_IMPL(0x00506420, DInput_ReacquireDeviceAndRestartEffects, "regs(arg0:i32[0..3]) -> (eax, ecx, edx); pop=4; gfields={0x00ae6af8:u32{=0,1,1,1}, 0x00ae69a4*4/4:ptr[16]:com=IDirectInputDevice8A, 0x00ae68b8*40/4:nptr[16]:com=IDirectInputEffect, 0x00ae6a1c*4/44:u32{=0,0x100,0x100}, 0x007a8e0c:u8{=0,1,1}}")
