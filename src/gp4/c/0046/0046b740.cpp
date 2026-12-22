#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_0046b740_Record {  // 0x88 bytes
    uint8_t Name00[0x84];
    uint32_t Value84;
};
#pragma pack(pop)

// Looks a name up in the table of 0x88-byte records (DAT_00a03a20, DAT_00a03a1c entries), starting at the
// cached index DAT_00a05c3c and wrapping once round. When the name does not begin with the prefix at
// DAT_00a03612 (DAT_00a03608 - 2 characters) the lookup name is the string DAT_00a03608 - 1 characters on.
// Returns the record's value at +0x84 and caches its index, or 0. A regs routine: callers read ecx, which
// is whatever the last library call (or the DAT_00a03608 load) left there; stdcall, one argument.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0046b740
void __cdecl Wad_GetEntrySizeByName(gp4::Regs* r, int name) {
    gp4::Regs c = *r;
    int key = name;
    const uint32_t prefixArgs[3] = {static_cast<uint32_t>(name), 0x00a03612u,
                                    GP4_GLOBAL(uint32_t, 0x00a03608) - 2};
    gp4::call_regs_cdecl(0x005eb150, c, prefixArgs);
    uint32_t ecx = c.ecx;
    if (c.eax == 0) {
        ecx = GP4_GLOBAL(uint32_t, 0x00a03608);
        key = static_cast<int>(ecx) + name - 1;
    }
    uint32_t count = GP4_GLOBAL(uint32_t, 0x00a03a1c);
    uint32_t index = GP4_GLOBAL(uint32_t, 0x00a05c3c);
    uint32_t tried = 0;
    uint32_t result = 0;
    if (count != 0) {
        for (;;) {
            if (index >= count) {
                index = 0;
            }
            Unknown_0046b740_Record* rec =
                reinterpret_cast<Unknown_0046b740_Record*>(GP4_GLOBAL(uint32_t, 0x00a03a20)) + index;
            gp4::Regs s = *r;
            s.ecx = reinterpret_cast<uint32_t>(rec);  // the original's lea ecx, [table + index * 0x88]
            const uint32_t cmpArgs[2] = {static_cast<uint32_t>(key), reinterpret_cast<uint32_t>(rec)};
            gp4::call_regs_cdecl(0x005dc930, s, cmpArgs);
            ecx = s.ecx;
            if (s.eax == 0) {
                GP4_GLOBAL(uint32_t, 0x00a05c3c) = index;
                rec = reinterpret_cast<Unknown_0046b740_Record*>(GP4_GLOBAL(uint32_t, 0x00a03a20)) + index;
                if (rec != nullptr) {
                    result = rec->Value84;
                }
                break;
            }
            index++;
            tried++;
            if (tried >= GP4_GLOBAL(uint32_t, 0x00a03a1c)) {
                break;
            }
        }
    }
    r->eax = result;
    r->ecx = ecx;
}
GP4_IMPL(0x0046b740, Wad_GetEntrySizeByName, "regs(arg0:ptr[0x40]:u8{=65,66,0}) -> (eax, ecx); pop=4; globals=fuzz:i32; gfields={0x00a03608:u32{=2,3,4}, 0x00a03612*8/1:u8{=65,66,0}, 0x00a03a1c:u32{=0,1,2,3}, 0x00a05c3c:u32{=0,1,2,3,4}, 0x00a03a20:ptr[0x400]:{0*3/0x88:u8{=65,66,0}}}")
