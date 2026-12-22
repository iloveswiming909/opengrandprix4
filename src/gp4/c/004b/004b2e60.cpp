#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Entry10_4b2e60 {
    int32_t  Gate00;       // must be -1 for the starting slot to be usable
    int32_t  Next04;       // next record index in the chain, -1 ends the walk
    float    Limit08;      // walked while this is below the caller's limit
    int32_t  Unknown0c;
};
struct Sub_4b2e60 {
    uint32_t*        Flags00;   // one u32 flag word per slot, stride 0x14
    uint8_t          Unknown04[0x0c];
    Entry10_4b2e60*  Table10;   // 0x10-byte entries indexed by Index0c
    uint8_t          Unknown14[4];
    char*            Names18;   // 0x88-byte names indexed by Index0c
};
struct Rec_4b2e60 {
    uint8_t      Unknown00[8];
    Sub_4b2e60*  Sub08;
    int32_t      Index0c;
    uint8_t      Unknown10[0x24];
};
#pragma pack(pop)

#define DAT_00a66738 GP4_ARRAY(char, 0x00a66738)

// The body. baseSlot, indexSlot and limitSlot are the original's first, second and fourth
// argument slots, which it reuses as locals: the second slot's low byte holds the digit flag,
// the fourth is overwritten with the copied name's length and the first becomes the track
// loop's counter.
static __declspec(noinline) int FUN_004b2e60_Body(Rec_4b2e60* base, int index, int mode,
                                                float limit, const char* match,
                                                uint32_t* baseSlot, char* indexSlot,
                                                uint32_t* limitSlot) {
    Rec_4b2e60* rec = base + index;
    if (gp4::cdecl_<0x005eb150, int>(rec->Sub08->Names18 + rec->Index0c * 0x88,
                                   GP4_ARRAY(const char, 0x0065e368), 7) == 0) {   // "horizon"
        return -1;
    }
    if (gp4::cdecl_<0x005eb150, int>(rec->Sub08->Names18 + rec->Index0c * 0x88,
                                   GP4_ARRAY(const char, 0x0064a018), 8) == 0) {   // "bestline"
        return -1;
    }
    if (gp4::cdecl_<0x005eb150, int>(rec->Sub08->Names18 + rec->Index0c * 0x88,
                                   GP4_ARRAY(const char, 0x0065e360), 4) == 0) {   // "haze"
        return -1;
    }
    Entry10_4b2e60* entry = rec->Sub08->Table10 + rec->Index0c;
    if (entry->Gate00 != -1) {
        return -1;
    }
    int cur = index;
    while (entry->Next04 != -1) {
        unsigned sw = gp4::x87::fcom(gp4::x87::ext_f32(entry->Limit08),
                                     gp4::x87::ext_f32(limit));
        if ((sw & 0x500) == 0 || (sw & 0x500) == 0x500) {   // test ah,5; jp : stop on >=, == or unordered
            break;
        }
        cur = entry->Next04;
        rec = base + cur;
        entry = rec->Sub08->Table10 + rec->Index0c;
    }

    const char* src = rec->Sub08->Names18 + rec->Index0c * 0x88;
    char* dst = DAT_00a66738;
    char ch;
    do {
        ch = *src;
        src = src + 1;
        *dst = ch;
        dst = dst + 1;
    } while (ch != 0);
    gp4::cdecl_<0x0046f430, void>(DAT_00a66738);

    *indexSlot = 0;                            // [esp+0x1c]: digit flag cleared in the arg slot
    int len1 = 0;
    while (DAT_00a66738[len1] != 0) {
        len1 = len1 + 1;
    }
    *limitSlot = static_cast<uint32_t>(len1);  // arg4 slot reused
    const char* tracks = GP4_ARRAY(const char, 0x0064591c);
    const char* tname = tracks;
    int digit = 0;
    *baseSlot = 0;                             // arg1 slot reused as the loop counter
    for (;;) {
        int len2 = 0;
        while (tname[len2] != 0) {
            len2 = len2 + 1;
        }
        if (len1 > len2 &&
            gp4::cdecl_<0x005eb150, int>(DAT_00a66738, tname, len2) == 0) {
            char after = DAT_00a66738[len2];
            if (after >= '0' && after <= '9') {
                digit = 1;
                break;
            }
        }
        tname = tname + 0x10;
        *baseSlot = *baseSlot + 0x10;
        if (*baseSlot >= 0x30) {
            break;
        }
    }

    if (mode == 0) {
        int len3 = 0;
        while (match[len3] != 0) {
            len3 = len3 + 1;
        }
        if (gp4::cdecl_<0x005eb150, int>(DAT_00a66738, match, len3) == 0) {
            return cur;
        }
        return -1;
    }
    if (mode == 1) {
        if (gp4::cdecl_<0x005eb150, int>(DAT_00a66738,
                                       GP4_ARRAY(const char, 0x0065e358), 7) == 0) {  // "reflect"
            return cur;
        }
        if ((rec->Sub08->Flags00[rec->Index0c * 5] & 0x1000) != 0) {
            return -1;
        }
        if (digit != 0) {
            return -1;
        }
        if (gp4::cdecl_<0x005eb150, int>(DAT_00a66738,
                                       GP4_ARRAY(const char, 0x0064a024), 6) == 0) {  // "shadow"
            return -1;
        }
        if (gp4::cdecl_<0x005eb150, int>(DAT_00a66738,
                                       GP4_ARRAY(const char, 0x0065e350), 6) == 0) {  // "fstand"
            return -1;
        }
        if (gp4::cdecl_<0x005eb150, int>(DAT_00a66738,
                                       GP4_ARRAY(const char, 0x0065e348), 5) == 0) {  // "fland"
            return -1;
        }
        if (gp4::cdecl_<0x005eb150, int>(DAT_00a66738,
                                       GP4_ARRAY(const char, 0x0065e348), 5) == 0) {  // "fland"
            return -1;
        }
        if (gp4::cdecl_<0x005eb150, int>(DAT_00a66738,
                                       GP4_ARRAY(const char, 0x0065e340), 5) == 0) {  // "ftree"
            return -1;
        }
        if (gp4::cdecl_<0x005eb150, int>(DAT_00a66738,
                                       GP4_ARRAY(const char, 0x0065e338), 6) == 0) {  // "fbuild"
            return -1;
        }
        if (gp4::cdecl_<0x005eb150, int>(DAT_00a66738,
                                       GP4_ARRAY(const char, 0x0064a018), 6) == 0) {  // "bestline"
            return -1;
        }
        if (gp4::cdecl_<0x005eb150, int>(DAT_00a66738,
                                       GP4_ARRAY(const char, 0x0065e360), 6) != 0) {  // "haze"
            return cur;
        }
        return -1;
    }
    if (mode == 2) {
        if (gp4::cdecl_<0x005eb150, int>(DAT_00a66738,
                                       GP4_ARRAY(const char, 0x0064a024), 6) != 0) {  // "shadow"
            return cur;
        }
        return -1;
    }
    return -1;
}

// Resolves a record index through a name table. Rejects slots whose name begins "horizon",
// "bestline" or "haze", requires the slot's gate word to be -1, then follows the next-index
// chain while the slot limit stays below the caller's limit. The selected name is copied to
// the scratch buffer, lower-cased, and checked against the "track" table for a name followed
// by a digit. Mode 0 accepts names matching the caller's string, mode 1 accepts "reflect" and
// rejects flagged/digit/reserved names (shadow, fstand, fland x2, ftree, fbuild, bestline,
// haze), mode 2 rejects "shadow"; anything else fails. Returns the selected index or -1.
// FUNCTION: GP4 0x004b2e60
int __cdecl Feature_ResolveIndex(Rec_4b2e60* base, int index, int mode, float limit, const char* match) {
    return FUN_004b2e60_Body(base, index, mode, limit, match,
                             reinterpret_cast<uint32_t*>(&base),
                             reinterpret_cast<char*>(&index),
                             reinterpret_cast<uint32_t*>(&limit));
}
GP4_IMPL(0x004b2e60, Feature_ResolveIndex, "cdecl(ptr[0x2a4]:{0x08*13/0x34:ptr[0x1c]:{0x00:ptr[0x104]:{0xb4:u32{=0x1000}},0x10:ptr[0xd0]:{0x00*12/0x10:u32{=0xffffffff},0x04:i32{=1},0x14:i32{=2},0x24:i32{=3},0x34:i32{=4},0x44:i32{=5},0x54:i32{=6},0x64:i32{=7},0x74:i32{=8},0x84:i32{=9},0x94:i32{=10},0xa4:i32{=11},0xb4:i32{=12},0xc4:i32{=0xffffffff},0x08*13/0x10:f32,0xc0:u32{=0xffffffff,0}},0x18:ptr[0x6e8]:{0x000:u8{=0x68},0x001:u8{=0x6f},0x002:u8{=0x72},0x003:u8{=0x69},0x004:u8{=0x7a},0x005:u8{=0x6f},0x006:u8{=0x6e},0x088:u8{=0x62},0x089:u8{=0x65},0x08a:u8{=0x73},0x08b:u8{=0x74},0x08c:u8{=0x6c},0x08d:u8{=0x69},0x08e:u8{=0x6e},0x08f:u8{=0x65},0x110:u8{=0x68},0x111:u8{=0x61},0x112:u8{=0x7a},0x113:u8{=0x65},0x198:u8{=0x72},0x199:u8{=0x65},0x19a:u8{=0x66},0x19b:u8{=0x6c},0x19c:u8{=0x65},0x19d:u8{=0x63},0x19e:u8{=0x74},0x220:u8{=0x73},0x221:u8{=0x68},0x222:u8{=0x61},0x223:u8{=0x64},0x224:u8{=0x6f},0x225:u8{=0x77},0x2a8:u8{=0x66},0x2a9:u8{=0x73},0x2aa:u8{=0x74},0x2ab:u8{=0x61},0x2ac:u8{=0x6e},0x2ad:u8{=0x64},0x330:u8{=0x66},0x331:u8{=0x6c},0x332:u8{=0x61},0x333:u8{=0x6e},0x334:u8{=0x64},0x3b8:u8{=0x66},0x3b9:u8{=0x74},0x3ba:u8{=0x72},0x3bb:u8{=0x65},0x3bc:u8{=0x65},0x440:u8{=0x66},0x441:u8{=0x62},0x442:u8{=0x75},0x443:u8{=0x69},0x444:u8{=0x6c},0x445:u8{=0x64},0x4c8:u8{=0x71},0x4c9:u8{=0x77},0x4ca:u8{=0x65},0x4cb:u8{=0x72},0x4cc:u8{=0x74},0x4cd:u8{=0x79},0x550:u8{=0x74},0x551:u8{=0x72},0x552:u8{=0x61},0x553:u8{=0x63},0x554:u8{=0x6b},0x555:u8{=0x37},0x556:u8{=0x7a},0x557:u8{=0x7a},0x5d8:u8{=0x74},0x5d9:u8{=0x72},0x5da:u8{=0x61},0x5db:u8{=0x63},0x5dc:u8{=0x6b},0x5dd:u8{=0x2f},0x5de:u8{=0x7a},0x5df:u8{=0x7a},0x660:u8{=0x62},0x661:u8{=0x65},0x662:u8{=0x73},0x663:u8{=0x74},0x664:u8{=0x6c},0x665:u8{=0x69},0x666:u8{=0x30}}},0x0c:i32{=0},0x40:i32{=1},0x74:i32{=2},0xa8:i32{=3},0xdc:i32{=4},0x110:i32{=5},0x144:i32{=6},0x178:i32{=7},0x1ac:i32{=8},0x1e0:i32{=9},0x214:i32{=10},0x248:i32{=11},0x27c:i32{=12}}, i32[0..12], i32{=0,1,2,3}, f32{=-1.0,0.0,0.5,1.5}, ptr[0x10]:{0:u8{=0x72,0x00},1:u8{=0x65},2:u8{=0x66}}) -> i32; gfields={0x0064591c:u8{=0x74},0x0064591d:u8{=0x72},0x0064591e:u8{=0x61},0x0064591f:u8{=0x63},0x00645920:u8{=0x6b},0x00645921:u8{=0}}")
