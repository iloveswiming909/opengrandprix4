#include <gp4/gp4.h>
#include <gp4/dinput8.h>

#pragma pack(push, 1)
struct DipRange_005c78c0 {
    uint32_t Size;
    uint32_t HeaderSize;
    int32_t Obj;
    uint32_t How;
    int32_t Min;
    int32_t Max;
};
#pragma pack(pop)

// SetProperty(4 = DIPROP_RANGE, +-6) on the device in 0x00b47728 for the object id at arg+0x18;
// returns 1 when the HRESULT is non-negative.
// FUNCTION: GP4 0x005c78c0
int32_t __stdcall FUN_005c78c0(int32_t base, int32_t unused) {
    (void)unused;
    DipRange_005c78c0 prop;
    prop.Size = 0x18;
    prop.HeaderSize = 0x10;
    prop.Obj = *(int32_t*)(base + 0x18);
    prop.How = 2;
    prop.Min = -6;
    prop.Max = 6;
    IDirectInputDevice8A* dev = GP4_GLOBAL(IDirectInputDevice8A*, 0x00b47728);
    int32_t hr = (int32_t)dev->SetProperty((const GUID_*)4, &prop);
    return hr >= 0 ? 1 : 0;
}
GP4_IMPL(0x005c78c0, FUN_005c78c0, "stdcall(ptr[0x40]:bytes, i32) -> i32; gfields={0x00b47728:ptr[16]:com=IDirectInputDevice8A}")
