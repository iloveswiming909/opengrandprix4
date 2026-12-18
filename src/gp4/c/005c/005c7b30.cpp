#include <gp4/gp4.h>
#include <gp4/dinput8.h>

#pragma pack(push, 1)
struct Unknown_005c7b30 {
    IDirectInputDevice8A* Joystick00;
    IDirectInputDevice8A* Mouse04;
    uint8_t Sub08[0x20];
    int32_t Value28;
    int32_t Value2c;
    uint8_t Flag30;
    uint8_t Flag31;
    uint8_t Flag32;
    uint8_t Unknown33;
    int32_t Value34;
    float Time38;
    uint8_t Sub3c[1];
    uint8_t Flag3d;
    uint8_t Unknown3e[2];
    int32_t Value40;
    uint8_t Unknown44[8];
    uint8_t Flag4c;
    uint8_t Flag4d;
    uint8_t Flag4e;
    uint8_t Unknown4f;
    uint8_t Sub50[0x14];
    uint8_t Flag64;
    uint8_t Unknown65[3];
    int32_t Value68;
    int32_t Value6c;
    uint8_t Unknown70[0x28];
    void* Mutex98;
    int32_t Value9c;
    float TimeA0;
};
struct DiPropDword_ { uint32_t dwSize, dwHeaderSize, dwObj, dwHow, dwData; };
struct Rect_ { int32_t left, top, right, bottom; };
struct Point_ { int32_t x, y; };
#pragma pack(pop)

typedef void(__stdcall* OutputDebugStringA_t)(const char*);
typedef int(__stdcall* ShowCursor_t)(int);
typedef int(__stdcall* GetClientRect_t)(void*, Rect_*);
typedef int(__stdcall* ClientToScreen_t)(void*, Point_*);
typedef int(__stdcall* SetCursorPos_t)(int, int);
typedef void*(__stdcall* CreateMutexA_t)(void*, int, const char*);

#define g_DirectInput GP4_GLOBAL(IDirectInput8A*, 0x00b2e80c)
#define g_MainWindow GP4_GLOBAL(void*, 0x00b2dd10)
#define DebugOut GP4_IAT(OutputDebugStringA_t, 0x005f0290)

// Menu input constructor: initialises the sub-objects, creates and configures the DirectInput
// mouse device (buffered, size 0x20), uses the shared joystick device or enumerates one,
// stamps two clock() times, hides the cursor, centres it at (400,300) and creates
// "MENU_INPUT_MUTEX". Returns this.
// FUNCTION: GP4 0x005c7b30
Unknown_005c7b30* __fastcall FUN_005c7b30(Unknown_005c7b30* self, void* /*edx*/) {
    gp4::thiscall_<0x005c7920, uint32_t>(self->Sub08);
    gp4::thiscall_<0x005c0250, int32_t>(self->Sub3c);
    gp4::thiscall_<0x0050a0a0, uint32_t>(self->Sub50);
    self->Value28 = 0;
    self->Value2c = 0;
    self->Flag30 = 0;
    self->Flag31 = 0;
    self->Flag32 = 0;
    self->Value34 = 0;
    self->Flag3d = 0;
    self->Flag64 = 1;
    self->Value68 = 0;
    self->Value6c = 0;
    self->Value9c = 0;
    self->Value40 = 0;
    self->Mouse04 = nullptr;
    self->Joystick00 = nullptr;

    if ((int32_t)g_DirectInput->CreateDevice((const GUID_*)0x005f63f0, &self->Mouse04, nullptr) < 0)
        DebugOut("Failed to create mouse device!");
    if (self->Mouse04 != nullptr) {
        if ((int32_t)self->Mouse04->SetDataFormat((void*)0x005f605c) < 0)
            DebugOut("Failed to set mouse data format!");
        if ((int32_t)self->Mouse04->SetCooperativeLevel(g_MainWindow, 0x16) < 0)
            DebugOut("Failed to set mouse cooperative level!");
        DiPropDword_ prop;
        prop.dwSize = 0x14;
        prop.dwHeaderSize = 0x10;
        prop.dwObj = 0;
        prop.dwHow = 0;
        prop.dwData = 0x20;
        if ((int32_t)self->Mouse04->SetProperty((const GUID_*)1, &prop) < 0)
            DebugOut("Failed to set mouse buffer size!");
    }

    int32_t shared = GP4_GLOBAL(int32_t, 0x00ae6adc);
    if (shared != 0) {
        self->Joystick00 = (IDirectInputDevice8A*)shared;
    } else {
        g_DirectInput->EnumDevices(4, (void*)0x005c7890, nullptr, 1);
        IDirectInputDevice8A* joy = GP4_GLOBAL(IDirectInputDevice8A*, 0x00b47728);
        self->Joystick00 = joy;
        if (joy != nullptr) {
            if ((int32_t)joy->SetDataFormat((void*)0x005f6264) < 0)
                DebugOut("Set Joystick Data Format failed!\n");
            if ((int32_t)self->Joystick00->SetCooperativeLevel(g_MainWindow, 5) < 0)
                DebugOut("Failed to set Joystick cooperative level!\n");
            uint32_t caps[0x2c / 4];
            caps[0] = 0x2c;
            if ((int32_t)self->Joystick00->GetCapabilities(caps) < 0)
                DebugOut("Failed to get Joystick capabilities!\n");
            if ((int32_t)self->Joystick00->EnumObjects((void*)0x005c78c0, g_MainWindow, 3) < 0)
                DebugOut("Failed Enum Objects!\n");
        }
    }

    self->Time38 = (float)gp4::cdecl_<0x005c0260, double>();
    self->TimeA0 = (float)gp4::cdecl_<0x005c0260, double>();
    self->Flag4c = 1;
    self->Flag4d = 1;
    self->Flag4e = 0;
    GP4_IAT(ShowCursor_t, 0x005f0320)(0);
    Rect_ rc;
    GP4_IAT(GetClientRect_t, 0x005f02e8)(g_MainWindow, &rc);
    Point_ pt;
    pt.x = 400;
    pt.y = 300;
    GP4_IAT(ClientToScreen_t, 0x005f02b8)(g_MainWindow, &pt);
    GP4_IAT(SetCursorPos_t, 0x005f02cc)(pt.x, pt.y);
    self->Mutex98 = nullptr;
    self->Mutex98 = GP4_IAT(CreateMutexA_t, 0x005f028c)(nullptr, 0, "MENU_INPUT_MUTEX");
    return self;
}
GP4_IMPL(0x005c7b30, FUN_005c7b30, "thiscall(ptr[0xa8]:bytes) -> i32; gfields={0x00b2e80c:ptr[16]:com=IDirectInput8A, 0x00ae6adc:u32{=0,0x1234}, 0x00b47728:nptr[16]:com=IDirectInputDevice8A, 0x00b2dd10:u32{=0,0x5678}}; emu=skip:win32 GetClientRect+ClientToScreen+SetCursorPos+CreateMutexA")
