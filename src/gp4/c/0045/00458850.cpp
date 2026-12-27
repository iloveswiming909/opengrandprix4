#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Flags_00458850 {             // 0x14-byte records, flag dword at +0
    uint32_t Flags00;
    uint8_t Unknown04[0x10];
};
struct Link_00458850 {              // 0x10-byte records, next index at +4
    uint32_t Unknown00;
    uint32_t Next04;
    uint8_t Unknown08[8];
};
struct Table_00458850 {
    Flags_00458850* Flags00;
    uint8_t Unknown04[0x0c];
    Link_00458850* Links10;
};
struct Entry_00458850 {             // 0x34-byte records
    uint8_t Unknown00[8];
    Table_00458850* Table08;
    uint32_t Index0c;
    uint8_t Unknown10[0x24];
};
struct Box_00458850 {               // 0x3c-byte records
    uint32_t Unknown00;
    float Radius04;
    float Center08[3];
    float Min14[3];
    float Max20[3];
    uint8_t Unknown2c[0x10];
};
struct Key_00458850 {               // 0x10-byte records, key dword at +0
    int32_t Key00;
    uint8_t Unknown04[0x0c];
};
struct Mesh_00458850 {
    uint8_t Unknown000[0x1b0];
    uint32_t Count1b0;
    Entry_00458850* Entries1b4;
    Flags_00458850* Items1b8;
    Box_00458850* Boxes1bc;
    uint8_t Unknown1c0[8];
    Key_00458850* Keys1c8;
    uint8_t Unknown1cc[0x2c];
    uint8_t Linked1f8;
    uint8_t Unknown1f9[3];
    int32_t Index1fc;
};
#pragma pack(pop)

typedef void(__stdcall* DebugString_00458850_t)(const char*);

// FUNCTION: GP4 0x00458850
void __fastcall FUN_00458850(Mesh_00458850* self, void* /*edx*/, int frustum, int pvsA, int pvsB,
                             int onlyFlagged) {
    if (self->Entries1b4 == 0) return;

    uint32_t i = 0;
    if (self->Count1b0 > 0) {
        do {
            int32_t key = self->Keys1c8[i].Key00;
            Flags_00458850* item = &self->Items1b8[i];
            if (key == -1) {
                item->Flags00 = item->Flags00 & 0xffffffefu;
            } else {
                item->Flags00 = item->Flags00 | 0x10u;
            }
            i++;
        } while (i < self->Count1b0);
    }

    if (pvsB != 0 || pvsA != 0) {
        GP4_IAT(DebugString_00458850_t, 0x005f0290)(GP4_ARRAY(const char, 0x0063eef8));
        gp4::thiscall_<0x00458740, int>(self, frustum, pvsA, pvsB, onlyFlagged);
        return;
    }

    if (self->Linked1f8 != 0) {
        Entry_00458850* head = &self->Entries1b4[self->Index1fc];
        if ((head->Table08->Flags00[head->Index0c].Flags00 & 1) != 0) {
            for (uint32_t k = 0; k < self->Count1b0; k++) {
                if (self->Keys1c8[k].Key00 != -1) continue;
                if (static_cast<uint8_t>(onlyFlagged) != 0 && (self->Items1b8[k].Flags00 & 8) == 0) continue;
                Box_00458850* box = &self->Boxes1bc[k];
                float lo[3];
                float hi[3];
                lo[0] = box->Center08[0] + box->Min14[0];
                lo[1] = box->Center08[1] + box->Min14[1];
                lo[2] = box->Center08[2] + box->Min14[2];
                float loCopy[3] = { lo[0], lo[1], lo[2] };
                hi[0] = box->Center08[0] + box->Max20[0];
                hi[1] = box->Center08[1] + box->Max20[1];
                hi[2] = box->Center08[2] + box->Max20[2];
                float hiCopy[3] = { hi[0], hi[1], hi[2] };
                if (gp4::cdecl_<0x00446620, int>(frustum, &box->Radius04, box->Center08, loCopy, hiCopy, 0) == 0) {
                    if (static_cast<int32_t>(k) >= 0 && static_cast<int32_t>(k) < static_cast<int32_t>(self->Count1b0)) {
                        uint32_t j = k;
                        do {
                            Entry_00458850* e = &self->Entries1b4[j];
                            e->Table08->Flags00[e->Index0c].Flags00 |= 0x10u;
                            e = &self->Entries1b4[j];
                            j = e->Table08->Links10[e->Index0c].Next04;
                        } while (j != 0xffffffffu);
                    } else {
                        for (int32_t n = 0; n < static_cast<int32_t>(self->Count1b0); n++) {
                            gp4::thiscall_<0x0044c480, void>(&self->Entries1b4[n], 0x10, 1);
                        }
                    }
                } else {
                    if (static_cast<int32_t>(k) >= 0 && static_cast<int32_t>(k) < static_cast<int32_t>(self->Count1b0)) {
                        uint32_t j = k;
                        do {
                            Entry_00458850* e = &self->Entries1b4[j];
                            e->Table08->Flags00[e->Index0c].Flags00 &= 0xffffffefu;
                            e = &self->Entries1b4[j];
                            j = e->Table08->Links10[e->Index0c].Next04;
                        } while (j != 0xffffffffu);
                    } else {
                        for (int32_t n = 0; n < static_cast<int32_t>(self->Count1b0); n++) {
                            gp4::thiscall_<0x0044c480, void>(&self->Entries1b4[n], 0x10, 0);
                        }
                    }
                    Box_00458850* b = &self->Boxes1bc[k];
                    gp4::thiscall_<0x00458d50, void>(self, frustum, k, b->Center08,
                                                     *reinterpret_cast<uint32_t*>(&b->Radius04));
                }
            }
            return;
        }
    }

    for (uint32_t k = 0; k < self->Count1b0; k++) {
        if (self->Keys1c8[k].Key00 != -1) continue;
        if (static_cast<uint8_t>(onlyFlagged) != 0 && (self->Items1b8[k].Flags00 & 8) == 0) continue;
        float center[3];
        uint32_t radius;
        gp4::thiscall_<0x0045b260, int>(&self->Entries1b4[k], center, &radius);
        if (gp4::cdecl_<0x00446620, int>(frustum, &radius, center, 0, 0, 0) == 0) {
            if (static_cast<int32_t>(k) >= 0 && static_cast<int32_t>(k) < static_cast<int32_t>(self->Count1b0)) {
                uint32_t j = k;
                do {
                    Entry_00458850* e = &self->Entries1b4[j];
                    e->Table08->Flags00[e->Index0c].Flags00 |= 0x10u;
                    e = &self->Entries1b4[j];
                    j = e->Table08->Links10[e->Index0c].Next04;
                } while (j != 0xffffffffu);
            } else {
                for (int32_t n = 0; n < static_cast<int32_t>(self->Count1b0); n++) {
                    gp4::thiscall_<0x0044c480, void>(&self->Entries1b4[n], 0x10, 1);
                }
            }
        } else {
            if (static_cast<int32_t>(k) >= 0 && static_cast<int32_t>(k) < static_cast<int32_t>(self->Count1b0)) {
                uint32_t j = k;
                do {
                    gp4::thiscall_<0x0044c480, void>(&self->Entries1b4[j], 0x10, 0);
                    Entry_00458850* e = &self->Entries1b4[j];
                    j = e->Table08->Links10[e->Index0c].Next04;
                } while (j != 0xffffffffu);
            } else {
                for (int32_t n = 0; n < static_cast<int32_t>(self->Count1b0); n++) {
                    gp4::thiscall_<0x0044c480, void>(&self->Entries1b4[n], 0x10, 0);
                }
            }
            gp4::thiscall_<0x00458d50, void>(self, frustum, k, center, radius);
        }
    }
}
GP4_IMPL(0x00458850, FUN_00458850,
         "thiscall(ptr[0x2a0]:{0x1b0:u32{=0,1,2,3},0x1b4:nptr[0xa8]:{0x08:ptr[0x20]:{0:ptr[0x40]:{0*3/0x14:u32{=0,1,8,9,0x11,0x19},0x10*3/0x14:f32{=0.25,1.0,2.0}},4:ptr[0xc0]:{0x00*3/0x3c:f32{=0.25,1.0,5.0},0x2c*3/0x3c:f32{=-1.0,0.0,1.0},0x30*3/0x3c:f32{=-1.0,0.0,1.0},0x34*3/0x3c:f32{=-1.0,0.0,1.0},0x38*3/0x3c:u8{=1}},0x10:ptr[0x40]:{4*3/0x10:i32{=-1,1,2}}},0x3c:ptr[0x20]:{0:ptr[0x40]:{0*3/0x14:u32{=0,1,8,9,0x11,0x19},0x10*3/0x14:f32{=0.25,1.0,2.0}},4:ptr[0xc0]:{0x00*3/0x3c:f32{=0.25,1.0,5.0},0x2c*3/0x3c:f32{=-1.0,0.0,1.0},0x30*3/0x3c:f32{=-1.0,0.0,1.0},0x34*3/0x3c:f32{=-1.0,0.0,1.0},0x38*3/0x3c:u8{=1}},0x10:ptr[0x40]:{4*3/0x10:i32{=-1,2}}},0x70:ptr[0x20]:{0:ptr[0x40]:{0*3/0x14:u32{=0,1,8,9,0x11,0x19},0x10*3/0x14:f32{=0.25,1.0,2.0}},4:ptr[0xc0]:{0x00*3/0x3c:f32{=0.25,1.0,5.0},0x2c*3/0x3c:f32{=-1.0,0.0,1.0},0x30*3/0x3c:f32{=-1.0,0.0,1.0},0x34*3/0x3c:f32{=-1.0,0.0,1.0},0x38*3/0x3c:u8{=1}},0x10:ptr[0x40]:{4*3/0x10:i32{=-1}}},0x0c*3/0x34:i32{=0,1,2}},0x1b8:ptr[0x50]:{0*4/0x14:u32{=0,8,0x10,0x18}},0x1bc:ptr[0xf0]:{0x00*60/4:f32{=-1.0,0.0,0.5,1.0,2.0,10.0}},0x1c8:ptr[0x50]:{0x00*4/0x10:i32{=-1,-1,0,1},0x04:i32{=-1,1,2},0x14:i32{=-1,2},0x24:i32{=-1},0x34:i32{=-1},0x08*4/0x10:f32{=-100.0,0.0,1.0,100.0},0x0c*4/0x10:f32},0x1f8:u8{=0,1},0x1fc:i32{=0,1,2},0x280:f32{=0.0,0.001,0.5,1.0,10.0,100.0},0x284:f32{=0.0,0.001,0.5,1.0,100.0},0x28c:f32{=-1.0,0.0,0.5,1.0,100.0},0x290:f32{=0.0,1.0,10.0,100.0}}, ptr[0xc0]:{0x00*20/4:f32{=-1.0,0.0,1.0},0x0c*5/16:f32{=-10.0,0.5,1.0,2.0,10.0},0x60*10/4:u32{=0,1,2,3,4,5,6,7},0x90:f32{=0.0,0.5,1.0,10.0},0xac*3/4:f32{=-100.0,0.0,1.0,100.0}}, i32{=0,0,0,1}, i32{=0,0,0,1}, i32{=0,1,0x100}) -> void")
