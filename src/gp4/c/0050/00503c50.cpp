#include <gp4/gp4.h>

#pragma pack(push, 1)
// 12-byte table entry whose first dword is the id; each table ends with id 0.
struct Entry_00503c50 { uint32_t Id00; uint32_t Unknown04; uint32_t Unknown08; };
#pragma pack(pop)

#define DAT_007ab4b4 GP4_GLOBAL(int32_t, 0x007ab4b4)

static void runEntry(Entry_00503c50* entry) {
    if (entry->Id00 == 0xa4) {
        int32_t v = DAT_007ab4b4 - 2;
        if (v < 0) {
            v = 0;
        }
        gp4::Regs r{};
        r.eax = (uint32_t)v;
        const uint32_t args[2] = {0xa4, (uint32_t)v};
        gp4::call_regs_cdecl(0x005b4b30, r, args);
    } else {
        gp4::stdcall_<0x00503f70, int>(entry);
    }
}

// For every distinct id in the list returned by 0x005b4d20, finds the first table (of eight) holding an entry with that
// id and runs it: id 0xa4 goes to 0x005b4b30, anything else to 0x00503f70.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00503c50
void __cdecl MenuBridge_RefreshScreenControlsFromVars() {
    struct {
        Entry_00503c50* tables[8];
        uint32_t ids[0x61];
    } f;
    const uint32_t* list = gp4::cdecl_<0x005b4d20, const uint32_t*>();
    if (list == nullptr) {
        return;
    }
    int count = 0;
    uint32_t id = list[0];
    while (id != 0) {
        int j = 0;
        for (; j < count; j++) {
            if (f.ids[j] == id) {
                break;
            }
        }
        if (j >= count) {
            f.ids[count] = id;
            count++;
        }
        id = list[1];
        list++;
    }
    f.tables[0] = &GP4_GLOBAL(Entry_00503c50, 0x0066a6b0);
    f.tables[1] = &GP4_GLOBAL(Entry_00503c50, 0x0066b188);
    f.tables[2] = &GP4_GLOBAL(Entry_00503c50, 0x0066b2f0);
    f.tables[3] = &GP4_GLOBAL(Entry_00503c50, 0x0066b338);
    f.tables[4] = &GP4_GLOBAL(Entry_00503c50, 0x0066b410);
    f.tables[5] = &GP4_GLOBAL(Entry_00503c50, 0x0066b498);
    f.tables[6] = &GP4_GLOBAL(Entry_00503c50, 0x0066b540);
    f.tables[7] = &GP4_GLOBAL(Entry_00503c50, 0x0066b810);
    for (int k = 0; k < count; k++) {
        for (int t = 0; t < 8; t++) {
            Entry_00503c50* e = f.tables[t];
            if (f.ids[k] == 0) {
                e = nullptr;
                runEntry(e);
                break;
            }
            bool hit = false;
            for (uint32_t v = e->Id00; v != 0; v = e->Id00) {
                if (f.ids[k] == v) {
                    hit = (e->Id00 != 0 && e != (Entry_00503c50*)-1);
                    break;
                }
                e++;
            }
            if (hit) {
                runEntry(e);
                break;
            }
        }
    }
}
GP4_IMPL(0x00503c50, MenuBridge_RefreshScreenControlsFromVars, "cdecl() -> void; globals=layout=renderprops_00503c50; gfields={0x00b2dd0c:nptr[0x2794]:layout=renderhost_00503c50,0x00b471c4:ptr[0x1010]:zero,0x007ab4b4:u32{=0,1,2,3,4}}")
