#include <gp4/gp4.h>
#include <gp4/dsound.h>
#include <gp4/types/CAAudioDriverDX8EAX.h>

// IKsPropertySet (dsound.h): QueryInterface, AddRef, Release, Get, Set (+0x10), QuerySupport (+0x14).
struct IKsPropertySet_005add50 : IUnknown_ {
    virtual HRESULT_ __stdcall Get(const GUID_* set, uint32_t id, void* instance, uint32_t instanceLength, void* data,
                                   uint32_t dataLength, uint32_t* returned) = 0;
    virtual HRESULT_ __stdcall Set(const GUID_* set, uint32_t id, void* instance, uint32_t instanceLength, void* data,
                                   uint32_t dataLength) = 0;
};

// Sets property id 2 of the property set 0x005fbb30 to the negated 16-bit argument (4 bytes, passed
// by address) on the per-channel property set at +0x278[index]. Returns 1 when the object is not in
// use (+0x274 clear), the property is unsupported (+0x289 clear) or the channel has no property
// set; 0xbbf when the channel has no 3D buffer; otherwise whether the HRESULT was non-zero.
// ckpt 7: the property set is the IKsPropertySet model (com=IKsPropertySet): Set's set GUID, id and
// value are compared and its S_OK path runs (the former stand-in 0x005a82e0 compared nothing).
// FUNCTION: GP4 0x005add50
int32_t __fastcall FUN_005add50(CAAudioDriverDX8EAX* self, void* /*edx*/, uint32_t index, int16_t value) {
    if (self->flag_274 == 0) {
        return 1;
    }
    if (self->flag_289 == 0) {
        return 1;
    }
    uint32_t slot = index & 0xffff;
    if (reinterpret_cast<void**>(self->buffers3d)[slot] == nullptr) {
        return 0xbbf;
    }
    IKsPropertySet_005add50* propertySet = reinterpret_cast<IKsPropertySet_005add50**>(self->unk_278)[slot];
    if (propertySet == nullptr) {
        return 1;
    }
    int32_t data = -(int32_t)value;
    HRESULT_ hr = propertySet->Set(GP4_ARRAY(const GUID_, 0x005fbb30), 2, nullptr, 0, &data, 4);
    return hr != 0;
}
GP4_IMPL(0x005add50, FUN_005add50, "thiscall(ptr[0x290]:{0x274:u8{=0,1}, 0x289:u8{=0,1}, 0x260:ptr[0x40]:{0*16/4:nptr[8]:bytes}, 0x278:ptr[0x40]:{0*16/4:nptr[16]:com=IKsPropertySet}}, u32{=0,1,2,3,0x10001}, i32) -> i32")
