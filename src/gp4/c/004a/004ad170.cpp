#include <gp4/gp4.h>
#include <gp4/dinput8.h>

typedef void(__stdcall* OutputDebugStringA_t)(const char*);
typedef void*(__stdcall* GetModuleHandleA_t)(const char*);

#pragma pack(push, 1)
struct CHWMouse {
    IDirectInputDevice8A* Device;   // +0x00
    int32_t Param04;                // +0x04 constructor argument
    int32_t DeviceCreated;          // +0x08
};
#pragma pack(pop)

// Writes the formatted message to the debugger and appends it (plus the line terminator at 0x0063e31c) to
// "\tmp\mouse.txt"; the first log of the run deletes the old file.
static void MouseLog(const char* message) {
    char text[200];
    gp4::cdecl_<0x005db088, int>(text, message);
    GP4_IAT(OutputDebugStringA_t, 0x005f0290)(text);
    if (GP4_GLOBAL(uint32_t, 0x00a66198) == 0) {
        gp4::cdecl_<0x005ddaa4, int>(GP4_ARRAY(const char, 0x0064be70));
        GP4_GLOBAL(uint32_t, 0x00a66198) = 1;
    }
    int file = gp4::cdecl_<0x005e9d87, int>(GP4_ARRAY(const char, 0x0064be70), 0x101, 0x180);
    gp4::cdecl_<0x005e448d, int>(file, 0, 2);
    uint32_t length = 0;
    while (text[length] != 0) {
        length++;
    }
    gp4::cdecl_<0x005e37f7, int>(file, text, length);
    gp4::cdecl_<0x005e37f7, int>(file, GP4_ARRAY(const char, 0x0063e31c), 2);
    gp4::cdecl_<0x005e35b5, int>(file);
}

// CHWMouse::CHWMouse: creates the DirectInput 8 interface (global 0x00a66194), the system mouse device,
// sets its data format (0x005f605c) and the co-operative level (window 0x00b1c7f0, flags 5); each failure is
// logged and leaves the object partly initialised.
// FUNCTION: GP4 0x004ad170
CHWMouse* __fastcall CHWMouse_Constructor(CHWMouse* self, void* /*edx*/, int32_t param) {
    self->Device = 0;
    self->DeviceCreated = 0;
    self->Param04 = param;
    IDirectInput8A*& input = GP4_GLOBAL(IDirectInput8A*, 0x00a66194);
    input = 0;
    void* instance = GP4_IAT(GetModuleHandleA_t, 0x005f0238)(0);
    if (gp4::stdcall_<0x005a45d0, int>(instance, 0x800, (const void*)0x005f6480, &input, 0) < 0) {
        MouseLog(GP4_ARRAY(const char, 0x0064be80));
        return self;
    }
    if (input->CreateDevice((const GUID_*)0x005f63f0, &self->Device, 0) < 0) {
        MouseLog(GP4_ARRAY(const char, 0x0064be38));
        return self;
    }
    self->DeviceCreated = 1;
    if (self->Device->SetDataFormat((void*)0x005f605c) < 0) {
        MouseLog(GP4_ARRAY(const char, 0x0064bdf8));
        return self;
    }
    if (self->Device->SetCooperativeLevel(GP4_GLOBAL(void*, 0x00b1c7f0), 5) < 0) {
        MouseLog(GP4_ARRAY(const char, 0x0064bdb8));
    }
    return self;
}

GP4_IMPL(0x004ad170, CHWMouse_Constructor, "thiscall(ptr[0x10]:bytes, i32) -> i32; gfields={0x00a66198:u32{=0,1}, 0x00b1c7f0:u32{=0x1234,0x5678}}; emu=skip:win32 GetModuleHandleA+GetFileType")
