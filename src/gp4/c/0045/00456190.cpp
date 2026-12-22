#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);

#pragma pack(push, 1)
struct Unknown_00456190 {
    uint8_t Unknown000[0x1d4];
    uint32_t Count1d4;
    uint8_t* Elements1d8;
    uint8_t Unknown1dc[0x40];
    void* Parser21c;
};

// One 0x8c-byte record of the list this loads; the vector ctor (0x005dbb2e calling ctor 0x0044e6f0,
// dtor 0x0044e740) runs first, then this function writes the identity matrix at +8 before the tags
// are checked and overwrites +4 (a dword), +0x48 (a 0x40-byte name read as a token through
// 0x0045a490) and +0x88 (the owner link).
struct NamedMatrixEntry_00456190 {
    uint32_t Vtable00;
    uint32_t Value04;
    float Matrix08[16];
    char Name48[0x40];
    Unknown_00456190* Owner88;
};
#pragma pack(pop)

// Reads a counted list of named matrix records from the token parser at +0x21c (a section of the
// GP4MESHBIN/GP4MESHTXT file format; sibling of 0x00455d50, also reached only from 0x00456650).
// Expects index 0x11, reads the record count into +0x1d4, allocates one count-prefixed block for
// the records, links each record's +0x88 back to this object, then for every record writes the
// identity matrix at +8, expects index 0x35, reads a name token into the record's +0x48 name and
// normalises it with 0x0046f430, reads the dword at +4, expects index 0x36 and reads the 16 floats
// of the matrix. Returns 0 on a wrong index (low byte of eax cleared, as the original's xor al,al),
// 1 at the end.
// FUNCTION: GP4 0x00456190
int __fastcall MeshBin_ReadNamedMatrixList(Unknown_00456190* self, void* /*edx*/) {
    void* const parser = self->Parser21c;
    // eax/ecx/edx leftovers flow through the register calls exactly like the original's registers.
    gp4::Regs c = {};
    c.ecx = reinterpret_cast<uint32_t>(parser);
    gp4::call_regs(0x0045a330, c);
    if (c.eax != 0x11) {
        return static_cast<int>(c.eax & 0xffffff00u);
    }
    gp4::thiscall_<0x0045a1d0, void>(parser);
    c.eax = gp4::thiscall_<0x0045a230, uint32_t>(parser);
    self->Count1d4 = c.eax;
    c.ecx = reinterpret_cast<uint32_t>(parser);
    gp4::call_regs(0x0045a2c0, c);
    if (self->Count1d4 != 0) {
        const uint32_t bytes = self->Count1d4 * 0x8c + 4;
        uint32_t* block = static_cast<uint32_t*>(
            GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, bytes));
        uint8_t* elements = nullptr;
        if (block != nullptr) {
            elements = reinterpret_cast<uint8_t*>(block + 1);
            *block = self->Count1d4;
            gp4::stdcall_<0x005dbb2e, int32_t>(reinterpret_cast<uint32_t>(elements), 0x8c,
                                             self->Count1d4, 0x0044e6f0, 0x0044e740);
        }
        self->Elements1d8 = elements;
        if (self->Count1d4 != 0) {
            uint32_t off = 0;
            uint32_t i = 0;
            do {
                ++i;
                reinterpret_cast<NamedMatrixEntry_00456190*>(self->Elements1d8 + off)->Owner88 = self;
                off += 0x8c;
            } while (i < self->Count1d4);
        }
    }
    uint32_t off = 0;
    uint32_t k = 0;
    while (k < self->Count1d4) {
        NamedMatrixEntry_00456190* const e =
            reinterpret_cast<NamedMatrixEntry_00456190*>(self->Elements1d8 + off);
        e->Matrix08[0] = 1.0f;
        e->Matrix08[1] = 0.0f;
        e->Matrix08[2] = 0.0f;
        e->Matrix08[3] = 0.0f;
        e->Matrix08[4] = 0.0f;
        e->Matrix08[5] = 1.0f;
        e->Matrix08[6] = 0.0f;
        e->Matrix08[7] = 0.0f;
        e->Matrix08[8] = 0.0f;
        e->Matrix08[9] = 0.0f;
        e->Matrix08[10] = 1.0f;
        e->Matrix08[11] = 0.0f;
        e->Matrix08[12] = 0.0f;
        e->Matrix08[13] = 0.0f;
        e->Matrix08[14] = 0.0f;
        e->Matrix08[15] = 1.0f;
        c.ecx = reinterpret_cast<uint32_t>(parser);
        gp4::call_regs(0x0045a330, c);
        if (c.eax != 0x35) {
            return static_cast<int>(c.eax & 0xffffff00u);
        }
        gp4::thiscall_<0x0045a1d0, void>(parser);
        c.ecx = reinterpret_cast<uint32_t>(parser);
        gp4::call_regs(0x0045a490, c);
        gp4::cdecl_<0x005dba30, char*>(e->Name48, reinterpret_cast<char*>(parser) + 0x12, 0x40);
        e->Name48[0x3f] = 0;
        gp4::cdecl_<0x0046f430, void>(e->Name48);
        gp4::thiscall_<0x0045a1d0, void>(parser);
        c.eax = e->Value04 = gp4::thiscall_<0x0045a230, uint32_t>(parser);
        c.ecx = reinterpret_cast<uint32_t>(parser);
        gp4::call_regs(0x0045a2c0, c);
        c.ecx = reinterpret_cast<uint32_t>(parser);
        gp4::call_regs(0x0045a330, c);
        if (c.eax != 0x36) {
            return static_cast<int>(c.eax & 0xffffff00u);
        }
        for (int j = 0; j < 16; ++j) {
            gp4::thiscall_<0x0045a1d0, void>(parser);
            e->Matrix08[j] = gp4::thiscall_<0x0045a3f0, float>(parser);
        }
        c.ecx = reinterpret_cast<uint32_t>(parser);
        gp4::call_regs(0x0045a2c0, c);
        ++k;
        off += 0x8c;
    }
    c.ecx = reinterpret_cast<uint32_t>(parser);
    gp4::call_regs(0x0045a330, c);
    c.ecx = reinterpret_cast<uint32_t>(parser);
    gp4::call_regs(0x0045a2c0, c);
    return static_cast<int>((c.eax & 0xffffff00u) | 1u);
}
GP4_IMPL(0x00456190, MeshBin_ReadNamedMatrixList, "thiscall(ptr[0x228]:{0x1d4:u32, 0x1d8:u32, 0x21c:ptr[0x60]:{8:ptr[0x100]:{0:u32{=0x11,0x22}, 4:u32{=0,1,2}, 8:u32{=0x35,0x10}, 0xc:u8{=0x22}, 0xd:u8{=0x41}, 0xe:u8{=0x42}, 0xf:u8{=0x22}, 0x10:u32, 0x14:u32{=0x36,0x10}, 0x18*16/4:f32, 0x58:u32{=0x35,0x10}, 0x5c:u8{=0x22}, 0x5d:u8{=0x41}, 0x5e:u8{=0x42}, 0x5f:u8{=0x22}, 0x60:u32, 0x64:u32{=0x36,0x10}, 0x68*16/4:f32, 0xa8:u32{=0xffffffff,0,1,5,59}}, 0x10:u8{=1}, 0x11:u8{=1}}}) -> i32")
