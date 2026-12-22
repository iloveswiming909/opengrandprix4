#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00465b60_Table {
    uint8_t Unknown000[0x1b0];
    uint32_t Count1b0;
    uint8_t* Records1b4;   // array of 0x34-byte records, each an 0x0045b000 object
};

struct Unknown_00465b60 {
    uint8_t Unknown00[4];
    Unknown_00465b60_Table* Table04;
    int32_t Value08;
    uint8_t Unknown0c[0x1b8];
    void* Parser1c4;
};
#pragma pack(pop)

// Reads a counted block of per-record dword arrays from the token parser at +0x1c4: expects index
// 0x11, reads the count, then for every record skips one dword, reads the element count n, asks
// the record's 0x0045b000 object (record i of the table at +4, when i is in range) for an n-dword
// heap block and fills it with n tokens. Ends with an index read and the line-end skip; returns
// 0 on a wrong leading index (low byte of eax cleared, as the original's xor al,al), else 1.
// FUNCTION: GP4 0x00465b60
int __fastcall MeshBin_ReadDwordArrays(Unknown_00465b60* self, void* /*edx*/) {
    void* const parser = self->Parser1c4;
    // eax/ecx/edx leftovers flow through the register calls exactly like the original's registers.
    gp4::Regs c = {};
    c.ecx = reinterpret_cast<uint32_t>(parser);
    gp4::call_regs(0x0045a330, c);
    if (c.eax != 0x11) {
        return static_cast<int>(c.eax & 0xffffff00u);
    }
    gp4::thiscall_<0x0045a1d0, void>(parser);
    c.eax = gp4::thiscall_<0x0045a230, uint32_t>(parser);
    const uint32_t count = c.eax;
    c.ecx = reinterpret_cast<uint32_t>(parser);
    gp4::call_regs(0x0045a2c0, c);
    uint32_t off = 0;
    for (uint32_t i = 0; i < count; ++i, off += 0x34) {
        gp4::thiscall_<0x0045a230, uint32_t>(parser);
        c.eax = gp4::thiscall_<0x0045a230, uint32_t>(parser);
        const uint32_t n = c.eax;
        if (n != 0) {
            const Unknown_00465b60_Table* const table = self->Table04;
            uint8_t* rec = nullptr;
            if (i < table->Count1b0) {
                rec = table->Records1b4 + off;
            }
            uint32_t* const dest = reinterpret_cast<uint32_t*>(
                gp4::thiscall_<0x0045b000, uint32_t>(rec, self->Value08, n));
            for (uint32_t j = 0; j < n; ++j) {
                c.eax = gp4::thiscall_<0x0045a230, uint32_t>(parser);
                dest[j] = c.eax;
            }
        }
        c.ecx = reinterpret_cast<uint32_t>(parser);
        gp4::call_regs(0x0045a2c0, c);
    }
    c.ecx = reinterpret_cast<uint32_t>(parser);
    gp4::call_regs(0x0045a330, c);
    c.ecx = reinterpret_cast<uint32_t>(parser);
    gp4::call_regs(0x0045a2c0, c);
    return static_cast<int>((c.eax & 0xffffff00u) | 1u);
}
GP4_IMPL(0x00465b60, MeshBin_ReadDwordArrays,
         "thiscall(ptr[0x1c8]:{4:ptr[0x1c0]:{0x1b0:u32{=4}, 0x1b4:ptr[0xd0]:{0x08:ptr[0x10]:{0:ptr[0x60]:bytes}, 0x0c:i32[0..3], 0x18:nptr[0x20]:bytes, 0x3c:ptr[0x10]:{0:ptr[0x60]:bytes}, 0x40:i32[0..3], 0x4c:nptr[0x20]:bytes, 0x70:ptr[0x10]:{0:ptr[0x60]:bytes}, 0x74:i32[0..3], 0x80:nptr[0x20]:bytes, 0xa4:ptr[0x10]:{0:ptr[0x60]:bytes}, 0xa8:i32[0..3], 0xb4:nptr[0x20]:bytes}}, 8:i32, 0x1c4:ptr[0x60]:{8:ptr[0x100]:{0:u32{=0x11,0x22}, 4*0x3f/4:u32{=0,1,2}}, 0x10:u8{=1}, 0x11:u8{=1}}}) -> i32")
