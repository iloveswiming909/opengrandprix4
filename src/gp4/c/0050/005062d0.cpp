#include <gp4/gp4.h>
#include <gp4/dinput8.h>

typedef void(__stdcall* OutputDebugStringA_t)(const char* text);

#define DAT_00ae6898 GP4_GLOBAL(IDirectInput8A*, 0x00ae6898)
#define DAT_00ae6af8 GP4_GLOBAL(uint32_t, 0x00ae6af8)
#define DInputDevices GP4_ARRAY(IDirectInputDevice8A*, 0x00ae69a4)
#define DInputEffects GP4_ARRAY(IDirectInputEffect*, 0x00ae68b8)

// Shuts DirectInput down: for every device slot (count at 0x00ae6af8) that holds a device, unacquires
// it, releases its ten effects (0x00ae68b8 + slot*10 entries), unacquires and releases the device,
// then releases the DirectInput object.
// FUNCTION: GP4 0x005062d0
void __cdecl DInput_Shutdown() {
    if (DAT_00ae6898 != nullptr) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)("Closing DINPUT\n");
        if (DAT_00ae6af8 != 0) {
            IDirectInputEffect** effects = DInputEffects;
            for (uint32_t i = 0; i < DAT_00ae6af8; i++) {
                if (DInputDevices[i] != nullptr) {
                    DInputDevices[i]->Acquire();
                    for (int k = 0; k < 10; k++) {
                        if (effects[k] != nullptr) {
                            effects[k]->Stop();
                            effects[k]->Release();
                            effects[k] = nullptr;
                        }
                    }
                    DInputDevices[i]->Unacquire();
                    DInputDevices[i]->Release();
                    DInputDevices[i] = nullptr;
                }
                effects += 10;
            }
        }
        DAT_00ae6898->Release();
        DAT_00ae6898 = nullptr;
    }
}
GP4_IMPL(0x005062d0, DInput_Shutdown, "cdecl() -> void; gfields={0x00ae6898:nptr[16]:com=IDirectInput8A, 0x00ae6af8:u32[0..3], 0x00ae69a4*3/4:nptr[16]:com=IDirectInputDevice8A, 0x00ae68b8*30/4:nptr[16]:com=IDirectInputEffect}")
