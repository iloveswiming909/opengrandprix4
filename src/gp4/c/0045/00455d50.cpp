#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);

#pragma pack(push, 1)
struct Unknown_00455d50 {
    uint8_t Unknown000[0x1dc];
    uint32_t Count1dc;
    uint8_t* Elements1e0;
    uint8_t Unknown1e4[0x38];
    void* Parser21c;
};

// One 0x54-byte record of the list this loads; the vector ctor (0x005dbb2e calling ctor 0x0045c120)
// stamps the vtable 0x005f05c8 at +0 and the 4x4 identity matrix at +0x14 before this function
// overwrites +4 (owner link), +8/+0xc/+0x10 and the matrix.
struct MatrixEntry_00455d50 {
    uint32_t Vtable00;
    Unknown_00455d50* Owner04;
    uint32_t Value08;
    uint32_t Value0c;
    uint32_t Value10;
    float Matrix14[16];
};
#pragma pack(pop)

// Reads a counted list of matrix records from the token parser at +0x21c (a section of the
// GP4MESHBIN/GP4MESHTXT file format; only reached by 0x00456650 when the file version exceeds 6).
// Expects index 0x11, reads the record count into +0x1dc, allocates one count-prefixed block for
// the records, links each record's +4 back to this object, then for every record reads three dwords
// (+8, +0x10, +0xc), expects index 0x36 and reads the 16 floats of the matrix at +0x14. Returns 0 on
// a wrong index (low byte of eax cleared, as the original's xor al,al), 1 at the end.
// FUNCTION: GP4 0x00455d50
int __fastcall MeshFile_ReadMatrixSection(Unknown_00455d50* self, void* /*edx*/) {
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
    self->Count1dc = c.eax;
    c.ecx = reinterpret_cast<uint32_t>(parser);
    gp4::call_regs(0x0045a2c0, c);
    if (self->Count1dc != 0) {
        const uint32_t bytes = self->Count1dc * 0x54 + 4;
        uint32_t* block = static_cast<uint32_t*>(
            GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, bytes));
        uint8_t* elements = nullptr;
        if (block != nullptr) {
            elements = reinterpret_cast<uint8_t*>(block + 1);
            *block = self->Count1dc;
            gp4::stdcall_<0x005dbb2e, int32_t>(reinterpret_cast<uint32_t>(elements), 0x54,
                                             self->Count1dc, 0x0045c120, 0x0045c170);
        }
        self->Elements1e0 = elements;
        if (self->Count1dc != 0) {
            uint32_t off = 0;
            uint32_t i = 0;
            do {
                ++i;
                reinterpret_cast<MatrixEntry_00455d50*>(self->Elements1e0 + off)->Owner04 = self;
                off += 0x54;
            } while (i < self->Count1dc);
        }
    }
    uint32_t off = 0;
    uint32_t k = 0;
    while (k < self->Count1dc) {
        MatrixEntry_00455d50* const e =
            reinterpret_cast<MatrixEntry_00455d50*>(self->Elements1e0 + off);
        c.eax = e->Value08 = gp4::thiscall_<0x0045a230, uint32_t>(parser);
        c.ecx = reinterpret_cast<uint32_t>(parser);
        gp4::call_regs(0x0045a2c0, c);
        c.eax = e->Value10 = gp4::thiscall_<0x0045a230, uint32_t>(parser);
        gp4::thiscall_<0x0045a1d0, void>(parser);
        c.eax = e->Value0c = gp4::thiscall_<0x0045a230, uint32_t>(parser);
        c.ecx = reinterpret_cast<uint32_t>(parser);
        gp4::call_regs(0x0045a2c0, c);
        c.ecx = reinterpret_cast<uint32_t>(parser);
        gp4::call_regs(0x0045a330, c);
        if (c.eax != 0x36) {
            return static_cast<int>(c.eax & 0xffffff00u);
        }
        for (int j = 0; j < 16; ++j) {
            gp4::thiscall_<0x0045a1d0, void>(parser);
            e->Matrix14[j] = gp4::thiscall_<0x0045a3f0, float>(parser);
        }
        c.ecx = reinterpret_cast<uint32_t>(parser);
        gp4::call_regs(0x0045a2c0, c);
        ++k;
        off += 0x54;
    }
    c.ecx = reinterpret_cast<uint32_t>(parser);
    gp4::call_regs(0x0045a330, c);
    c.ecx = reinterpret_cast<uint32_t>(parser);
    gp4::call_regs(0x0045a2c0, c);
    return static_cast<int>((c.eax & 0xffffff00u) | 1u);
}
GP4_IMPL(0x00455d50, MeshFile_ReadMatrixSection, "thiscall(ptr[0x228]:{0x1dc:u32, 0x1e0:u32, 0x21c:ptr[0x20]:{8:ptr[0x100]:{0:u32{=0x11,0x22}, 4:u32{=0,1,2}, 8:u32{=5,59}, 0xc:u32, 0x10:u32, 0x14:u32{=0x36,0x10}, 0x18*16/4:f32, 0x58:u32{=5,59}, 0x5c:u32, 0x60:u32, 0x64:u32{=0x36,0x10}, 0x68*16/4:f32, 0xa8:u32[0..59]}, 0x10:u8{=1}, 0x11:u8{=1}}}) -> i32")
