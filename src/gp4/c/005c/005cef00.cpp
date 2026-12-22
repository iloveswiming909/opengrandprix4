#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Unknown_005cef00_Node {
    uint8_t Unknown00[0x50];
    Unknown_005cef00_Node* Next50;
};
struct Unknown_005cef00 {
    IDirect3DVertexBuffer8* TextVB;
    uint32_t Unknown04;
    Unknown_005cef00_Node* NodeList;
    Unknown_005cef00_Node* NodeCur;
    int32_t Value10;
    int32_t Value14;
    uint32_t Unknown18;
    int32_t Value1c;
    int32_t Count20;
    uint32_t Unknown24;
    uint32_t Unknown28;
    uint8_t* LockData;
    float Value30;
    uint8_t Flag34;
    uint8_t Unknown35[3];
};
#pragma pack(pop)

typedef uint32_t (__stdcall* OutputDebugStringA_t)(const char*);

// Releases the old text vertex buffer and its node list, creates a new vertex
// buffer of Count20 * 0x50 bytes, zeroes it through Lock, and records the
// float argument at +0x30 with a range flag at +0x34 (set unless the float is
// strictly between the two double bounds at 0x005fa738 and 0x005fa730).
// Returns the original's exit edx in the high half: the last stack argument,
// the device vptr once the device is used, or the buffer size on the Lock path.
// FUNCTION: GP4 0x005cef00
uint64_t __fastcall FUN_005cef00(Unknown_005cef00* self, void* /*edx*/, int32_t count,
                                 int32_t value1c, float thresh, int32_t value10, int32_t value14) {
    uint32_t edxv = static_cast<uint32_t>(value14);
    uint32_t eaxv = 0;
    self->Value1c = value1c;
    self->Count20 = count;
    self->Value10 = value10;
    self->Value14 = value14;

    Unknown_005cef00_Node* node = self->NodeList;
    self->NodeCur = node;
    bool loopRan = false;
    while (node != nullptr) {
        loopRan = true;
        Unknown_005cef00_Node* next = node->Next50;
        self->NodeCur = next;
        gp4::cdecl_<0x00446a60, int>(node);
        node = self->NodeCur;
    }
    self->NodeCur = nullptr;
    self->NodeList = nullptr;
    if (loopRan) {
        edxv = 0;
    }

    OutputDebugStringA_t outputDebugString = GP4_IAT(OutputDebugStringA_t, 0x005f0290);
    if (self->TextVB != nullptr) {
        edxv = *reinterpret_cast<uint32_t*>(GP4_D3D_DEVICE);
        GP4_D3D_DEVICE->SetStreamSource(0, nullptr, 0);
        eaxv = self->TextVB->Release();
        if (eaxv != 0) {
            eaxv = outputDebugString(GP4_ARRAY(const char, 0x009edb18));
        }
        edxv = 0;
    }
    self->TextVB = nullptr;

    const uint32_t count4 = static_cast<uint32_t>(count) * 4u;
    if (static_cast<int32_t>(count4) > 0) {
        eaxv = 0;
        const uint32_t sizeBytes = static_cast<uint32_t>(count) * 0x50u;
        edxv = *reinterpret_cast<uint32_t*>(GP4_D3D_DEVICE);
        GP4_D3D_DEVICE->CreateVertexBuffer(sizeBytes, 8, 0x102, 1, &self->TextVB);
        edxv = 0;
        self->Value30 = thresh;
        const uint16_t sw1 = gp4::x87::fcom(gp4::x87::ext_f32(thresh),
                                            gp4::x87::ext(GP4_GLOBAL(double, 0x005fa738)));
        if ((sw1 & 0x4100u) != 0) {
            self->Flag34 = 1;
        } else {
            const uint16_t sw2 = gp4::x87::fcom(gp4::x87::ext_f32(thresh),
                                                gp4::x87::ext(GP4_GLOBAL(double, 0x005fa730)));
            self->Flag34 = (sw2 & 0x0100u) == 0 ? 1 : 0;
        }
        if (self->TextVB != nullptr) {
            if (self->TextVB->Lock(0, sizeBytes, &self->LockData, 0) < 0) {
                outputDebugString(GP4_ARRAY(const char, 0x009edb00));
            }
            edxv = sizeBytes;
            uint8_t* buf = self->LockData;
            uint32_t ndwords = sizeBytes >> 2;
            while (ndwords-- != 0) {
                *reinterpret_cast<uint32_t*>(buf) = 0;
                buf += 4;
            }
            uint32_t nbytes = sizeBytes & 3u;
            while (nbytes-- != 0) {
                *buf = 0;
                ++buf;
            }
        }
    }
    return (static_cast<uint64_t>(edxv) << 32) | eaxv;
}
GP4_IMPL(0x005cef00, FUN_005cef00, "thiscall(ptr[0x100]:{0:nptr[16]:com=IDirect3DVertexBuffer8, 8:nptr[0x54]:{0x50:nptr[0x54]:{0x50:nptr[0x54]:{0x50:u32{=0}}}}, 0x2c:ptr[0x200]:bytes}, i32[0..2], i32, f32{=-1000000.0,-10000.0,-100.0,-10.0,-1.0,-0.5,0.0,0.5,1.0,10.0,100.0,10000.0,1000000.0}, i32, i32) -> i32; globals=layout=d3ddev_00b2e808")
