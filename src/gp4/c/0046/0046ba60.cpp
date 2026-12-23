#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0046ba60_Block {
    uint32_t size;
    const uint8_t* data;
    uint32_t Unknown08;
    uint32_t fileName;
    uint32_t line;
};
#pragma pack(pop)

// Checks the eight 0xbd guard bytes before and after a heap block (only when the byte at 0x0064066d is
// set) and reports damage through the logging callback at 0x00640664. Returns 1 in al when damaged;
// the caller also reads the leftover ecx.
// FUNCTION: GP4 0x0046ba60
void __cdecl FUN_0046ba60(gp4::Regs* r, const Unknown_0046ba60_Block* block) {
    const uint8_t enabled = GP4_GLOBAL(uint8_t, 0x0064066d);
    r->ecx = (r->ecx & 0xffffff00u) | enabled;
    r->eax &= 0xffffff00u;
    if (enabled == 0) {
        return;
    }
    char buffer[0x64];
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;

    bool headerBad = false;
    const uint8_t* head = block->data - 8;
    for (int i = 0; i < 8; ++i) {
        if (head[i] != 0xbd) {
            headerBad = true;
        }
    }
    uint32_t result = r->eax;
    if (headerBad) {
        uint32_t args[1];
        args[0] = 0x0064083cu;
        gp4::call_regs_cdecl(GP4_GLOBAL(uint32_t, 0x00640664), c, args);
        gp4::cdecl_<0x005db088, int>(buffer, GP4_ARRAY(const char, 0x00640678), block->fileName, block->line,
                                     block->data, block->size);
        args[0] = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(buffer));
        gp4::call_regs_cdecl(GP4_GLOBAL(uint32_t, 0x00640664), c, args);
        args[0] = 0x00640830u;
        gp4::call_regs_cdecl(GP4_GLOBAL(uint32_t, 0x00640664), c, args);
        result = (c.eax & 0xffffff00u) | 1u;
    }

    bool tailBad = false;
    const uint8_t* tail = block->data + block->size;
    for (int i = 0; i < 8; ++i) {
        if (tail[i] != 0xbd) {
            tailBad = true;
        }
    }
    uint32_t leftover = 8u;
    if (tailBad) {
        uint32_t args[1];
        args[0] = 0x006407fcu;
        gp4::call_regs_cdecl(GP4_GLOBAL(uint32_t, 0x00640664), c, args);
        gp4::cdecl_<0x005db088, int>(buffer, GP4_ARRAY(const char, 0x00640678), block->fileName, block->line,
                                     block->data, block->size);
        args[0] = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(buffer));
        gp4::call_regs_cdecl(GP4_GLOBAL(uint32_t, 0x00640664), c, args);
        args[0] = 0x00640830u;
        gp4::call_regs_cdecl(GP4_GLOBAL(uint32_t, 0x00640664), c, args);
        result = (c.eax & 0xffffff00u) | 1u;
        leftover = c.ecx;
    }
    r->eax = result;
    r->ecx = leftover;
}
GP4_IMPL(0x0046ba60, FUN_0046ba60, "regs(eax:u32, ecx:u32, edx:u32, arg0:ptr[0x18]:{0:u32{=0,4,8}, 4:ptr[0x30]+8:u8{0xbd}, 8:u32, 0xc:u32{=0x00640830}, 0x10:u32[0..999]}) -> (eax, ecx); gfields={0x0064066d:u8{=0,1,1,1}}")
