#include <gp4/gp4.h>

typedef void* (__stdcall* GetProcessHeap_t)();
typedef int (__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

#pragma pack(push, 1)
// A reference-counted string: the data is preceded by a count byte (0 or 0xff: last owner).
struct RefString {
    uint8_t Unknown00[4];
    uint8_t* Data04;
    uint32_t Length08;
    uint32_t Capacity0c;
};
#pragma pack(pop)

static void ReallocBuffer(gp4::Regs* r, uint32_t self_addr, uint32_t len) {
    r->ecx = self_addr;
    gp4::gp4_call_regs_stdcall1(0x00472030, r, len);
    r->eax = (r->eax & 0xffffff00u) | 1u;
}

static void ClearFields(RefString* self) {
    self->Data04 = nullptr;
    self->Length08 = 0;
    self->Capacity0c = 0;
}

static void HeapFreeOld(uint8_t* data) {
    void* heap = GP4_IAT(GetProcessHeap_t, 0x005f02a4)();
    GP4_IAT(HeapFree_t, 0x005f02a0)(heap, 0, data - 1);
}

// Reallocates the string's buffer to hold len bytes. The count byte before the data decides
// whether the old buffer is freed or its reference dropped; the len==0 case with mode!=0
// releases the buffer entirely. Callers read the leftover eax/ecx/edx, so this is a regs
// routine: the outputs mirror the original's register state on each path.
// FUNCTION: GP4 0x00471f00
void __cdecl CountedString_Resize(gp4::Regs* r, uint32_t len, uint32_t mode) {
    const uint32_t self_addr = r->ecx;
    const uint32_t edx_in = r->edx;
    RefString* self = reinterpret_cast<RefString*>(self_addr);
    if (len > 0xfffffffdu) {
        gp4::cdecl_<0x005ec1c0, int>();
    }
    uint8_t* data = self->Data04;
    const uint32_t flag = (data != nullptr) ? data[-1] : 0;
    if (data != nullptr && flag != 0 && flag != 0xff) {
        if (len == 0) {
            const uint8_t nf = static_cast<uint8_t>(flag - 1);
            data[-1] = nf;
            ClearFields(self);
            r->eax = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(data)) & 0xffffff00u;
            r->ecx = (self_addr & 0xffffff00u) | nf;
            r->edx = edx_in;
            return;
        }
        ReallocBuffer(r, self_addr, len);
        return;
    }
    const uint8_t m = static_cast<uint8_t>(mode);
    if (len == 0) {
        if (m != 0) {
            if (data == nullptr) {
                ClearFields(self);
                r->eax = 0;
                r->ecx = (self_addr & 0xffffff00u) | m;
                r->edx = edx_in;
                return;
            }
            const uint32_t f2 = data[-1];
            if (f2 == 0 || f2 == 0xff) {
                HeapFreeOld(data);
                ClearFields(self);
                r->eax = 0;
                r->ecx = 0;
                r->edx = 0;
                return;
            }
            const uint8_t nf = static_cast<uint8_t>(f2 - 1);
            data[-1] = nf;
            ClearFields(self);
            r->eax = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(data)) & 0xffffff00u;
            r->ecx = (self_addr & 0xffffff00u) | nf;
            r->edx = edx_in;
            return;
        }
        if (data != nullptr) {
            self->Length08 = 0;
            data[0] = 0;
            r->eax = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(data)) & 0xffffff00u;
        } else {
            r->eax = 0;
        }
        r->ecx = (self_addr & 0xffffff00u) | m;
        r->edx = edx_in;
        return;
    }
    if (m != 0) {
        const uint32_t cap = self->Capacity0c;
        if (cap > 0x1f || cap < len) {
            if (data == nullptr) {
                ClearFields(self);
                ReallocBuffer(r, self_addr, len);
                return;
            }
            const uint32_t f3 = data[-1];
            if (f3 == 0 || f3 == 0xff) {
                HeapFreeOld(data);
                ClearFields(self);
                ReallocBuffer(r, self_addr, len);
                return;
            }
            data[-1] = static_cast<uint8_t>(f3 - 1);
            ClearFields(self);
            ReallocBuffer(r, self_addr, len);
            return;
        }
        r->eax = (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(data)) & 0xffffff00u) | 1u;
        r->ecx = cap;
        r->edx = edx_in;
        return;
    }
    const uint32_t cap = self->Capacity0c;
    if (cap >= len) {
        r->eax = (static_cast<uint32_t>(reinterpret_cast<uintptr_t>(data)) & 0xffffff00u) | 1u;
        r->ecx = (self_addr & 0xffffff00u) | m;
        r->edx = edx_in;
        return;
    }
    ReallocBuffer(r, self_addr, len);
}
GP4_IMPL(0x00471f00, CountedString_Resize, "regs(ecx:ptr[0x40]:{4:ptr[0x80]+1:u8{=0,1,2,0xff,0x10}, 8:u32[0..0x40], 0xc:u32[0..0x40]}, arg0:u32{=0,1,2,0x10,0x20,0x40}, arg1:u32{=0,1}) -> (eax, ecx, edx); pop=8")
