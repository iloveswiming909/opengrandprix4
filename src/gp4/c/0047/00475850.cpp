#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00475850 {
    uint8_t Unknown00[4];
    uint8_t* Data04;  // reference count byte lives at Data04[-1]
    uint32_t Length08;
    uint32_t Capacity0c;
};
#pragma pack(pop)

typedef void* (__stdcall *GetProcessHeap_t)();
typedef int (__stdcall *HeapFree_t)(void*, uint32_t, void*);

static __forceinline void Tidy(gp4::Regs& c, Unknown_00475850* self, uint32_t freeOld) {
    c.ecx = reinterpret_cast<uint32_t>(self);
    const uint32_t args[1] = {freeOld};
    gp4::call_regs_stdcall(0x00471df0, c, args);
}

static __forceinline void Grow(gp4::Regs& c, Unknown_00475850* self, uint32_t n) {
    c.ecx = reinterpret_cast<uint32_t>(self);
    const uint32_t args[1] = {n};
    gp4::call_regs_stdcall(0x00472030, c, args);
}

static __forceinline bool Resize(gp4::Regs& c, Unknown_00475850* self, uint32_t n) {
    c.ecx = reinterpret_cast<uint32_t>(self);
    const uint32_t args[2] = {n, 0};
    gp4::call_regs_stdcall(0x00471f00, c, args);
    return static_cast<uint8_t>(c.eax) != 0;
}

static __forceinline void Move(gp4::Regs& c, uint8_t* to, uint8_t* from, uint32_t n) {
    c.eax = n;
    c.ecx = reinterpret_cast<uint32_t>(to);
    c.edx = reinterpret_cast<uint32_t>(from);
    const uint32_t args[3] = {c.ecx, c.edx, n};
    gp4::call_regs_cdecl(0x005db480, c, args);
}

// Assigns to a counted string the substring [pos, pos+count) of src (clamped); shares src's buffer when the
// whole string is taken, and trims in place when src is the string itself. Callers read the leftover ecx/edx.
// FUNCTION: GP4 0x00475850
void __cdecl AnsiStr_AssignSubstr(gp4::Regs* r, Unknown_00475850* src, uint32_t pos, uint32_t count) {
    Unknown_00475850* self = reinterpret_cast<Unknown_00475850*>(r->ecx);
    gp4::Regs c = *r;
    if (src->Length08 < pos) {
        gp4::cdecl_<0x005ec3ec, int>();
    }
    uint32_t n = src->Length08 - pos;
    if (count < n) n = count;
    r->eax = reinterpret_cast<uint32_t>(self);
    if (self == src) {
        uint32_t end = n + pos;
        if (self->Length08 < end) {
            gp4::cdecl_<0x005ec3ec, int>();
        }
        c.ecx = reinterpret_cast<uint32_t>(self);
        gp4::call_regs(0x00475c10, c);
        uint32_t tail = self->Length08 - end;
        uint32_t cut = 0xffffffffu;
        if (tail < cut) cut = tail;
        if (cut > 0) {
            uint8_t* at = self->Data04 + end;
            Move(c, at, at + cut, tail - cut);
            uint32_t newLen = self->Length08 - cut;
            if (Resize(c, self, newLen)) {
                self->Length08 = newLen;
                self->Data04[newLen] = 0;
            }
        }
        c.ecx = reinterpret_cast<uint32_t>(self);
        gp4::call_regs(0x00475c10, c);
        uint32_t len = self->Length08;
        uint32_t head = pos;
        if (len < head) head = len;
        if (head > 0) {
            uint8_t* data = self->Data04;
            Move(c, data, data + head, len - head);
            uint32_t newLen = self->Length08 - head;
            if (Resize(c, self, newLen)) {
                c.ecx = reinterpret_cast<uint32_t>(self);
                const uint32_t args[1] = {newLen};
                gp4::call_regs_stdcall(0x00471ee0, c, args);
            }
        }
        r->ecx = c.ecx;
        r->edx = c.edx;
        return;
    }
    if (n > 0 && n == src->Length08) {
        uint8_t* from = src->Data04;
        if (from == nullptr) from = &GP4_GLOBAL(uint8_t, 0x005f07d4);
        if (from[-1] < 0xfe) {
            uint8_t* data = self->Data04;
            if (data != nullptr) {
                uint8_t rc = data[-1];
                if (rc == 0 || rc == 0xff) {
                    GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, data - 1);
                } else {
                    data[-1] = static_cast<uint8_t>(rc - 1);
                }
            }
            self->Data04 = nullptr;
            self->Length08 = 0;
            self->Capacity0c = 0;
            uint8_t* shared = src->Data04;
            if (shared == nullptr) shared = &GP4_GLOBAL(uint8_t, 0x005f07d4);
            self->Data04 = shared;
            uint32_t len = src->Length08;
            self->Length08 = len;
            uint32_t cap = src->Capacity0c;
            self->Capacity0c = cap;
            uint8_t rc = static_cast<uint8_t>(shared[-1] + 1);
            shared[-1] = rc;
            r->ecx = (len & 0xffffff00u) | rc;
            r->edx = cap;
            return;
        }
    }
    c.edx = 0;
    c.ecx = reinterpret_cast<uint32_t>(self);
    if (gp4::cdecl_<0x00475c00, uint32_t>() < n) {
        gp4::cdecl_<0x005ec1c0, int>();
    }
    uint8_t* data = self->Data04;
    c.eax = reinterpret_cast<uint32_t>(data);
    if (data != nullptr && data[-1] != 0 && data[-1] != 0xff) {
        if (n == 0) {
            data[-1] = static_cast<uint8_t>(data[-1] - 1);
            Tidy(c, self, 0);
            r->ecx = c.ecx;
            r->edx = c.edx;
            return;
        }
        Grow(c, self, n);
    } else {
        if (n == 0) {
            Tidy(c, self, 1);
            r->ecx = c.ecx;
            r->edx = c.edx;
            return;
        }
        uint32_t cap = self->Capacity0c;
        if (cap > 0x1f || cap < n) {
            c.eax = cap;
            Tidy(c, self, 1);
            Grow(c, self, n);
        }
    }
    const uint8_t* from = src->Data04;
    if (from == nullptr) from = &GP4_GLOBAL(uint8_t, 0x005f07d4);
    from += pos;
    uint8_t* dst = self->Data04;
    for (uint32_t i = 0; i < n; i++) dst[i] = from[i];
    self->Length08 = n;
    r->ecx = reinterpret_cast<uint32_t>(self->Data04);
    self->Data04[n] = 0;
    r->edx = c.edx;
}
GP4_IMPL(0x00475850, AnsiStr_AssignSubstr, "regs(ecx:u32{=0x00a52000}, edx:u32, arg0:u32{=0x00a52000,0x00a52020}, arg1:u32{=0,0,0,0,1,2,3}, arg2:u32{=0,1,5,0x10,0x20,0xffffffff}) -> (eax, ecx, edx); pop=12; gfields={0x00a52004:ptr[0x100]+1:u8{=0,1,2,0xff,0x10}, 0x00a52008:u32{=0,1,2,3,5,0x10,0x1f,0x20,0x30}, 0x00a5200c:u32[0..0x30], 0x00a52024:nptr[0x100]+1:u8{=0,1,2,0xff,0x10}, 0x00a52028:u32{=0,1,2,3,5,0x10,0x1f,0x20,0x30}, 0x00a5202c:u32[0..0x30]}; env=throw")
