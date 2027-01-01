#include <gp4/gp4.h>
#include <gp4/dinput8.h>

// Calls CreateDevice (vtable +0xc) of the DirectInput object in 0x00b2e80c with the GUID at arg+4,
// the output slot 0x00b47728 and no outer; returns 1 when the HRESULT is negative.
// FUNCTION: GP4 0x005c7890
int32_t __stdcall FUN_005c7890(int32_t guidBase, int32_t unused) {
    (void)unused;
    IDirectInput8A* input = GP4_GLOBAL(IDirectInput8A*, 0x00b2e80c);
    int32_t hr = (int32_t)input->CreateDevice((const GUID_*)(guidBase + 4), (void*)0x00b47728, nullptr);
    return hr < 0 ? 1 : 0;
}
GP4_IMPL(0x005c7890, FUN_005c7890, "stdcall(ptr[0x20]:{4*4/4:u32}, i32) -> i32; gfields={0x00b2e80c:ptr[16]:com=IDirectInput8A}")
