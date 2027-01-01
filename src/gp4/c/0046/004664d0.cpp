#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef int(__stdcall* HeapFree_t)(void*, uint32_t, void*);

#pragma pack(push, 1)
struct Unknown_004664d0 {
    uint8_t Unknown00[0x138];
    void* Ptr138;
    uint8_t Unknown13c[0xc];
    uint32_t Value148;
    uint8_t Unknown14c[0x24];
    uint32_t Count170;
    void* Ptr174;
    uint32_t Value178;
    uint8_t Unknown17c[4];
    uint32_t Value180;
    uint8_t Unknown184[0x18];
    uint8_t Flag19c;
    uint8_t Unknown19d[0x27];
    void* Parser1c4;
    uint8_t Flag1c8;
};
#pragma pack(pop)

// Reads a mesh-part header and its keyword-bearing subblocks through the token parser whose
// pointer is the first argument. Returns 1 when the header was read, 0 when the block does
// not open with a bracket.
// FUNCTION: GP4 0x004664d0
uint8_t __fastcall FUN_004664d0(Unknown_004664d0* self, void* /*edx*/, void* parser, uint32_t flags, int extra) {
    self->Parser1c4 = parser;
    self->Flag1c8 = static_cast<uint8_t>(flags);
    self->Value148 = 0;

    gp4::Regs c = {};
    c.ecx = reinterpret_cast<uint32_t>(parser);
    gp4::call_regs(0x0045a330, c);
    if (c.eax != 0x28) {
        return 0;
    }

    gp4::thiscall_<0x0045a1d0, void>(parser);
    c.eax = gp4::thiscall_<0x0045a230, uint32_t>(parser);
    const uint32_t first = c.eax;
    c.eax = gp4::thiscall_<0x0045a230, uint32_t>(parser);
    const uint32_t second = c.eax;
    c.eax = gp4::thiscall_<0x0045a230, uint32_t>(parser);
    const uint32_t shaderKey = c.eax;
    c.eax = gp4::thiscall_<0x0045a230, uint32_t>(parser);
    c.eax = gp4::thiscall_<0x0045a230, uint32_t>(parser);
    const uint32_t shaderKind = c.eax;
    c.ecx = reinterpret_cast<uint32_t>(parser);
    gp4::call_regs(0x0045a2c0, c);

    self->Value148 = first;
    c.eax = gp4::thiscall_<0x00465cf0, int>(self, shaderKey, shaderKind);
    if (self->Flag1c8 == 0) {
        c.eax = gp4::thiscall_<0x004666e0, int>(self, second, first, extra);
    } else {
        gp4::thiscall_<0x00466820, void>(self);
        if (self->Count170 != 0) {
            void* const old = self->Ptr174;
            self->Count170 = 0;
            const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
            heapFree(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, old);
            self->Ptr174 = nullptr;
        }
        if (self->Ptr138 != nullptr) {
            void* const old = self->Ptr138;
            const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
            heapFree(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, old);
            self->Ptr138 = nullptr;
        }
        self->Value180 = first;
        self->Value178 = second;
        self->Flag19c = 0;
        c.eax = gp4::thiscall_<0x00466910, int>(self);
    }

    for (;;) {
        c.eax = gp4::thiscall_<0x0045a580, int>(parser);
        const int token = static_cast<int>(c.eax);
        if (token == -1 || token == 0x29) break;
        switch (token) {
        case 3:
            c.eax = gp4::thiscall_<0x00465250, int>(self);
            break;
        case 10:
            c.eax = gp4::thiscall_<0x00465650, int>(self);
            break;
        case 0x16:
            c.eax = gp4::thiscall_<0x004658a0, int>(self);
            break;
        case 0x21:
            c.eax = gp4::thiscall_<0x00465b60, int>(self);
            break;
        default:
            c.eax = gp4::thiscall_<0x0045a650, int>(parser);
            break;
        }
    }

    if (self->Flag1c8 == 0) {
        c.eax = gp4::thiscall_<0x00466d70, int>(self);
        if (self->Flag19c == 0) {
            c.eax = gp4::thiscall_<0x00467aa0, int>(self);
        }
    } else {
        c.eax = gp4::thiscall_<0x004669c0, int>(self);
    }
    return 1;
}
GP4_IMPL(0x004664d0, FUN_004664d0,
         "thiscall(ptr[0x1d0]:{4:ptr[0x244]:{0x1a8:u32{=0}, 0x23c:u8{=0,1}}, 0x130:u32{=0}, 0x134:u32{=0}, 0x138:nptr[16]:bytes, 0x13c:u32{=0}, 0x140:u32{=0}, 0x144:i32{=-1}, 0x160:u32{=0}, 0x170:u32{=0,1}, 0x174:nptr[16]:bytes, 0x19c:u8{=1}}, ptr[0x20]:{8:ptr[0x48]:{0:u32{=0x28,0xffffffff}, 4:u32{=0}, 8:u32{=0}, 0xc:u32{=1}, 0x10:u32{=0}, 0x14:u32{=0}, 0x18:u32{=3}, 0x1c:u32{=0}, 0x20:u32{=10}, 0x24:u32{=0}, 0x28:u32{=0x16}, 0x2c:u32{=0}, 0x30:u32{=0x21}, 0x34:u32{=0}, 0x38:u32{=1}, 0x3c:u32{=0}, 0x40:u32{=0x29,0xffffffff}}, 0x10:u8{=1}, 0x11:u8{=1}}, u32{=0,1}, i32) -> u8; gfields={0x009fb3f8*20/4:ptr[0x20]:{0xc:i32{=0,1,2,3}, 5:u8{=0,1,2,3,4}}}")
