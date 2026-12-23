#include <gp4/gp4.h>

typedef void(__stdcall* OutputDebugStringA_t)(const char*);

struct IKsPropertySetVtbl_005ae270 {
    void* slot[5];
    int32_t(__stdcall* QuerySupport)(void* self, const void* set, uint32_t id, uint32_t* support);
};
struct IKsPropertySet_005ae270 { IKsPropertySetVtbl_005ae270* vtbl; };

// Asks the EAX listener property set (+0x284) whether property 1 of the listener property set can be both got and set.
// FUNCTION: GP4 0x005ae270
bool __fastcall CAAudioDriverDX8EAX_GetEAXAvailablity(void* self, void* /*edx*/) {
    uint32_t support = 0;
    IKsPropertySet_005ae270* listener = GP4_FIELD(IKsPropertySet_005ae270*, self, 0x284);
    if (listener == nullptr) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x009ecf70));
        return false;
    }
    if (listener->vtbl->QuerySupport(listener, GP4_ARRAY(const uint8_t, 0x005fbb20), 1, &support) < 0) {
        return false;
    }
    return (support & 3) == 3;
}
GP4_IMPL(0x005ae270, CAAudioDriverDX8EAX_GetEAXAvailablity, "thiscall(ptr[0x290]:{0x284:nptr[16]:com=IKsPropertySet}) -> u8")
