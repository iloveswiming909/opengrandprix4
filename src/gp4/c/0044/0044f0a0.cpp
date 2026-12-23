#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct VertexBufferEntry_0044f0a0 {
    const char* Name00;
    uint32_t Length04;
    IDirect3DVertexBuffer8* Buffer08;
};
struct DeviceHolder_0044f0a0 {
    uint8_t Unknown00[8];
    IDirect3DDevice8* Device08;
};
struct Unknown_0044f0a0 {
    uint32_t Unknown00;
    DeviceHolder_0044f0a0* Holder04;
    uint8_t Unknown08[0xb78];
    uint32_t Count0b80;
    uint8_t Unknown0b84[0xc];
    VertexBufferEntry_0044f0a0* Entries0b90;
    uint32_t Unknown0b94;
    uint32_t NextFree0b98;
};
#pragma pack(pop)

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);
typedef void*(__stdcall* HeapReAlloc_t)(void*, uint32_t, void*, uint32_t);
typedef void(__stdcall* OutputDebugStringA_t)(const char*);

extern "C" void* __cdecl memset(void*, int, size_t);

// Creates a vertex buffer and records it in the table of 12-byte entries (name, length, buffer) at
// +0xb90, growing the table by 0x400 entries when no slot is free. A non-null *out is reported.
// Written as a regs routine because callers read ecx and edx after the call, as well as eax.
// FUNCTION: GP4 0x0044f0a0
void __cdecl CreateTrackedVertexBuffer(gp4::Regs* r, uint32_t length, uint32_t usage, uint32_t fvf, uint32_t pool,
                          IDirect3DVertexBuffer8** out, const char* name) {
    Unknown_0044f0a0* self = reinterpret_cast<Unknown_0044f0a0*>(r->ecx);
    uint32_t i;
    if (*out != 0) {
        for (i = 0; i < self->Count0b80; i++) {
            if (*out == self->Entries0b90[i].Buffer08) {
                break;
            }
        }
        const OutputDebugStringA_t debugString = GP4_IAT(OutputDebugStringA_t, 0x005f0290);
        debugString("\n*ERROR* Attempt to create vertex buffer in non-NULL ptr\n");
        if (i != self->Count0b80) {
            debugString("Matches previous allocation from ");
            debugString(self->Entries0b90[i].Name00);
            debugString(GP4_ARRAY(const char, 0x0063e31c));
        }
    }
    i = self->NextFree0b98;
    if (i == 0xffffffff) {
        uint32_t count = self->Count0b80;
        for (i = 0; i < count; i++) {
            if (self->Entries0b90[i].Buffer08 == 0) {
                break;
            }
        }
        if (i >= count) {
            VertexBufferEntry_0044f0a0* entries = self->Entries0b90;
            i = count;
            uint32_t newCount = count + 0x400;
            self->Count0b80 = newCount;
            if (entries == 0) {
                entries = (VertexBufferEntry_0044f0a0*)GP4_IAT(HeapAlloc_t, 0x005f02a8)(
                    GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, newCount * 12);
            } else {
                entries = (VertexBufferEntry_0044f0a0*)GP4_IAT(HeapReAlloc_t, 0x005f029c)(
                    GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, entries, newCount * 12);
            }
            self->Entries0b90 = entries;
            memset(&entries[i], 0, 0x400 * 12);
        }
    } else {
        self->NextFree0b98 = 0xffffffff;
    }
    self->Entries0b90[i].Name00 = name;
    self->Entries0b90[i].Length04 = length;
    int32_t result = self->Holder04->Device08->CreateVertexBuffer(length, usage, fvf, pool,
                                                                   &self->Entries0b90[i].Buffer08);
    *out = self->Entries0b90[i].Buffer08;
    uint32_t ecx = reinterpret_cast<uint32_t>(out);
    uint32_t edx = self->Count0b80 - 1;
    if (i < edx) {
        VertexBufferEntry_0044f0a0* entries = self->Entries0b90;
        ecx = reinterpret_cast<uint32_t>(entries);
        edx = reinterpret_cast<uint32_t>(entries[i + 1].Buffer08);
        if (edx == 0) {
            self->NextFree0b98 = i + 1;
        }
    }
    r->eax = static_cast<uint32_t>(result);
    r->ecx = ecx;
    r->edx = edx;
}
GP4_IMPL(0x0044f0a0, CreateTrackedVertexBuffer, "regs(ecx:ptr[0xba0]:{4:ptr[0x10]:{8:ptr[16]:com=IDirect3DDevice8}, 0xb80:u32{=0,0,1,2,3}, 0xb90:ptr[0x80]:{0*4/12:u32{=0x0063e890,0x0063e31c}, 8*4/12:u32{=0,0x1111,0x2222,0x2222,0x4444}}@heap, 0xb98:u32{=0xffffffff,0xffffffff,0}}, eax:u32, edx:u32, arg0:i32, arg1:i32{=0,8,0x208}, arg2:i32{0,0x102,0x112,0x142}, arg3:i32{0,1}, arg4:ptr[0x10]:{0:u32{=0,0x1111,0x3333}}, arg5:i32) -> (eax, ecx, edx); pop=24; corr={ecx+0xb90:nonzero_if[ecx+0xb80],ecx+0xb98:const_if_zero[ecx+0xb80,0xffffffff]}")

// Lane A2 item-49 retry: correlate null backing store and free cursor with capacity.

// Lane A2 item-49 retry: uses the ledger name.
