#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_005ae9c0_Row {
    uint8_t* Cells00;     // Columns08 entries of 5 bytes
    uint8_t* Lines04;     // Lines0c entries of 4 bytes
    uint8_t* Bytes08;     // Bytes10 entries
    uint32_t Unknown0c;
};
struct Unknown_005ae9c0_Tables {
    uint32_t* Columns00;
    uint32_t* Lines04;
    uint32_t* Rows08;
};
struct Unknown_005ae9c0 {
    const void* Vptr00;
    uint32_t Unknown04;
    int32_t Columns08;
    int32_t Lines0c;
    int32_t Bytes10;
    int32_t Rows14;
    Unknown_005ae9c0_Row* Current18;
    uint8_t Flag1c;
    uint8_t Pad1d[3];
    Unknown_005ae9c0_Row* Rows20;
    Unknown_005ae9c0_Tables* Tables24;
    uint8_t* ColumnPairs28;
    uint8_t* LinePairs2c;
};
#pragma pack(pop)


static void* Alloc(uint32_t size) {
    return reinterpret_cast<void*>(gp4::cdecl_<0x00446a40, int>(size));
}

// Constructor: stamps vptr 0x005f9e28 and allocates its grids.
// FUNCTION: GP4 0x005ae9c0
Unknown_005ae9c0* __fastcall FUN_005ae9c0(Unknown_005ae9c0* self, void* /*edx*/) {
    self->Vptr00 = GP4_ARRAY(const uint32_t, 0x005f9e28);
    self->Columns08 = 0x100;
    self->Lines0c = 0x20;
    self->Rows14 = 0x20;
    self->Bytes10 = 0x10;
    self->Unknown04 = 0;
    self->Rows20 = static_cast<Unknown_005ae9c0_Row*>(Alloc(0x200));
    if (self->Rows20 != 0) {
        for (int r = 0; r < self->Rows14; r++) {
            self->Rows20[r].Cells00 = static_cast<uint8_t*>(Alloc(self->Columns08 * 5));
            for (int i = 0; i < self->Columns08; i++) {
                self->Rows20[r].Cells00[i * 5 + 1] = 0x18;
                self->Rows20[r].Cells00[i * 5 + 2] = 0xff;
                self->Rows20[r].Cells00[i * 5 + 0] = 0x18;
                self->Rows20[r].Cells00[i * 5 + 3] = 0;
                self->Rows20[r].Cells00[i * 5 + 4] = 0;
            }
            self->Rows20[r].Lines04 = static_cast<uint8_t*>(Alloc(self->Lines0c << 2));
            for (int i = 0; i < self->Lines0c; i++) {
                self->Rows20[r].Lines04[i * 4 + 0] = 0x18;
                self->Rows20[r].Lines04[i * 4 + 2] = 0;
                self->Rows20[r].Lines04[i * 4 + 1] = 0xff;
                self->Rows20[r].Lines04[i * 4 + 3] = 0;
            }
            self->Rows20[r].Bytes08 = static_cast<uint8_t*>(Alloc(self->Bytes10));
            for (int i = 0; i < self->Bytes10; i++) {
                self->Rows20[r].Bytes08[i] = 0;
            }
        }
    }
    self->Current18 = self->Rows20;
    self->Flag1c = 0;
    self->Tables24 = static_cast<Unknown_005ae9c0_Tables*>(Alloc(0xc));
    if (self->Tables24 != 0) {
        self->Tables24->Lines04 = static_cast<uint32_t*>(Alloc(self->Lines0c << 2));
        for (int i = 0; i < self->Lines0c; i++) {
            self->Tables24->Lines04[i] = 0;
        }
        self->Tables24->Columns00 = static_cast<uint32_t*>(Alloc(self->Columns08 << 2));
        for (int i = 0; i < self->Columns08; i++) {
            self->Tables24->Columns00[i] = 0;
        }
        self->Tables24->Rows08 = static_cast<uint32_t*>(Alloc(self->Rows14 << 2));
        for (int i = 0; i < self->Rows14; i++) {
            self->Tables24->Rows08[i] = 0;
        }
    }
    self->ColumnPairs28 = static_cast<uint8_t*>(Alloc(self->Columns08 * 2));
    self->LinePairs2c = static_cast<uint8_t*>(Alloc(self->Lines0c * 2));
    for (int i = 0; i < self->Columns08; i++) {
        self->ColumnPairs28[i * 2] = 0;
        self->ColumnPairs28[i * 2 + 1] = 0;
        if (i < self->Lines0c) {
            self->LinePairs2c[i * 2] = 0;
            self->LinePairs2c[i * 2 + 1] = 0;
        }
    }
    return self;
}
GP4_IMPL(0x005ae9c0, FUN_005ae9c0, "thiscall(ptr[0x100]:bytes) -> i32; allocfail=1")
