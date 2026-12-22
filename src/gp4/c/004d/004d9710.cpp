#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_004d9710 {
    uint8_t Unknown00[4];
    uint8_t* OrderSource;    // +0x04: object whose byte at +0x183 picks the slot order
    uint8_t Unknown08[0x40];
    uint8_t* Records;        // +0x48: 22 records of 0xa0 bytes, parallel to arrCars
};

struct Record_004d9710 {
    uint8_t Unknown00[0x1c];
    uint8_t Active;          // +0x1c: non-zero -> refresh this record
    uint8_t Done;            // +0x1d: cleared after the refresh
    uint8_t Unknown1e[2];
    float Slots[18];         // +0x20..+0x67: six vec3s
    uint8_t Unknown68[0x38];
};
#pragma pack(pop)

#define arrCars GP4_ARRAY(void*, 0x00a51fd8)
#define g_bCrewSys_TeamPitCrewMode GP4_GLOBAL(uint8_t, 0x00aa1b54)

// For every active record, pulls six vec3s out of FUN_0048e060 (selectors 0x12, 0x16, 0x18,
// 0x14, 0xc, 8; each call leaves the result triple at buf+0x30) and stores them into the
// record's slots at +0x20..+0x67. OrderSource[+0x183] != 0 fills the first four slots in
// descending order (0x44, 0x38, 0x2c, 0x20), otherwise ascending (0x20, 0x2c, 0x38, 0x44);
// the last two (+0x50, +0x5c) are the same either way.
// Globals named from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp): g_bCrewSys_TeamPitCrewMode.
// FUNCTION: GP4 0x004d9710
void __fastcall CarGfx_RefreshSlotVectors(Unknown_004d9710* self, void* /*edx*/) {
    if (g_bCrewSys_TeamPitCrewMode == 0) {
        return;
    }
    void** slot = arrCars;
    Record_004d9710* rec = (Record_004d9710*)self->Records;
    if (self->OrderSource[0x183] != 0) {
        do {
            if (rec->Active != 0) {
                float buf[16];
                gp4::thiscall_<0x0048e060, int>(*slot, 0x12, buf);
                rec->Slots[9] = buf[12]; rec->Slots[10] = buf[13]; rec->Slots[11] = buf[14];
                gp4::thiscall_<0x0048e060, int>(*slot, 0x16, buf);
                rec->Slots[6] = buf[12]; rec->Slots[7] = buf[13]; rec->Slots[8] = buf[14];
                gp4::thiscall_<0x0048e060, int>(*slot, 0x18, buf);
                rec->Slots[3] = buf[12]; rec->Slots[4] = buf[13]; rec->Slots[5] = buf[14];
                gp4::thiscall_<0x0048e060, int>(*slot, 0x14, buf);
                rec->Slots[0] = buf[12]; rec->Slots[1] = buf[13]; rec->Slots[2] = buf[14];
                gp4::thiscall_<0x0048e060, int>(*slot, 0x0c, buf);
                rec->Slots[12] = buf[12]; rec->Slots[13] = buf[13]; rec->Slots[14] = buf[14];
                gp4::thiscall_<0x0048e060, int>(*slot, 8, buf);
                rec->Slots[15] = buf[12]; rec->Slots[16] = buf[13]; rec->Slots[17] = buf[14];
                rec->Done = 0;
            }
            slot++;
            rec++;
        } while ((uintptr_t)slot < 0xa52030);
        return;
    }
    do {
        if (rec->Active != 0) {
            float buf[16];
            gp4::thiscall_<0x0048e060, int>(*slot, 0x12, buf);
            rec->Slots[0] = buf[12]; rec->Slots[1] = buf[13]; rec->Slots[2] = buf[14];
            gp4::thiscall_<0x0048e060, int>(*slot, 0x16, buf);
            rec->Slots[3] = buf[12]; rec->Slots[4] = buf[13]; rec->Slots[5] = buf[14];
            gp4::thiscall_<0x0048e060, int>(*slot, 0x18, buf);
            rec->Slots[6] = buf[12]; rec->Slots[7] = buf[13]; rec->Slots[8] = buf[14];
            gp4::thiscall_<0x0048e060, int>(*slot, 0x14, buf);
            rec->Slots[9] = buf[12]; rec->Slots[10] = buf[13]; rec->Slots[11] = buf[14];
            gp4::thiscall_<0x0048e060, int>(*slot, 0x0c, buf);
            rec->Slots[12] = buf[12]; rec->Slots[13] = buf[13]; rec->Slots[14] = buf[14];
            gp4::thiscall_<0x0048e060, int>(*slot, 8, buf);
            rec->Slots[15] = buf[12]; rec->Slots[16] = buf[13]; rec->Slots[17] = buf[14];
            rec->Done = 0;
        }
        slot++;
        rec++;
    } while ((uintptr_t)slot < 0xa52030);
}
GP4_IMPL(0x004d9710, CarGfx_RefreshSlotVectors, "thiscall(ptr[0x100]:{0x4:ptr[0x190]:bytes, 0x48:ptr[0xd90]:bytes}) -> void; gfields={0x00aa1b54:u8{=0,1}, 0x00a51fd8*22/4:ptr[0x4a00]:f32}")
