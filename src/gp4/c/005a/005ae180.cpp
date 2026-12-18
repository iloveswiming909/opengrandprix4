#include <gp4/gp4.h>
#include <gp4/dsound.h>
#include <gp4/types/CAAudioDriverDX8EAX.h>

// IKsPropertySet (dsound.h): QueryInterface, AddRef, Release, Get, Set (+0x10), QuerySupport (+0x14).
struct IKsPropertySet_005ae180 : IUnknown_ {
    virtual HRESULT_ __stdcall Get(const GUID_* set, uint32_t id, void* instance, uint32_t instanceLength, void* data,
                                   uint32_t dataLength, uint32_t* returned) = 0;
    virtual HRESULT_ __stdcall Set(const GUID_* set, uint32_t id, void* instance, uint32_t instanceLength, void* data,
                                   uint32_t dataLength) = 0;
    virtual HRESULT_ __stdcall QuerySupport(const GUID_* set, uint32_t id, uint32_t* support) = 0;
};

// Sends the 4-byte argument to the EAX listener property set at +0x284 (IKsPropertySet::Set, vtable slot 0x10,
// property 0xd of the set 0x005fbb20) when the flags at +0x274 and +0x289 are set and the object exists.
// Returns true when there is nothing to send or the call returns nonzero.
// ckpt 7: the property set is the IKsPropertySet model (com=IKsPropertySet): Set's set GUID, id and
// value are compared and its S_OK path runs (the former stand-in 0x005a82e0 compared nothing).
// FUNCTION: GP4 0x005ae180
int32_t __fastcall FUN_005ae180(CAAudioDriverDX8EAX* self, void* /*edx*/, int32_t value) {
    if (self->flag_274 == 0) {
        return 1;
    }
    IKsPropertySet_005ae180* eaxListener = static_cast<IKsPropertySet_005ae180*>(self->eaxListener);
    if (eaxListener == nullptr) {
        return 1;
    }
    if (self->flag_289 == 0) {
        return 1;
    }
    int32_t result = eaxListener->Set(GP4_ARRAY(const GUID_, 0x005fbb20), 0xdu, nullptr, 0u, &value, 4u);
    return result != 0;
}
GP4_IMPL(0x005ae180, FUN_005ae180, "thiscall(ptr[0x300]:{0x274:u8{=0,1,1}, 0x284:nptr[16]:com=IKsPropertySet, 0x289:u8{=0,1,1}}, i32) -> i32")
