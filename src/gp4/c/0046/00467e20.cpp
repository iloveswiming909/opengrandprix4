#include <gp4/gp4.h>
#include <gp4/d3d8.h>

struct DrawObj_00467e20;

struct DrawObjVtbl_00467e20 {
    uint8_t Unknown00[0x14];
    // thiscall slot: three stack arguments (ret 0xc)
    void (__fastcall* Slot14)(DrawObj_00467e20* self, void* /*edx*/, const void* items, int32_t count,
                              uint32_t arg3);
};

#pragma pack(push, 1)
struct DrawObj_00467e20 {
    DrawObjVtbl_00467e20* vtbl;
    uint8_t Unknown04[0x58];
    uint32_t Field5c;              // al compared
};

struct Matrix_00467e20 {
    uint32_t w[16];
};

struct Device_00467e20 {
    uint8_t Unknown00[8];
    IDirect3DDevice8* Device08;
    uint8_t Unknown0c[0x570 - 0xc];
    uint32_t Mask570;
    uint8_t Unknown574[0x1fd8 - 0x574];
    Matrix_00467e20 Base1fd8;
    Matrix_00467e20 World2018;
};

struct Row_00467e20 {              // stride 0x14
    uint32_t Flags00;
    uint32_t Mask04;
    uint8_t Unknown08[0xc];
};

struct Item24_00467e20 {           // stride 0x24
    DrawObj_00467e20* Obj00;
    uint8_t Unknown04[0x20];
};

struct Sub_00467e20 {
    uint8_t Unknown00[0x14];
    Item24_00467e20* Items14;
};

struct Rec_00467e20 {              // stride 0x34
    uint8_t Unknown00[8];
    Sub_00467e20* Sub08;
    uint32_t Index0c;
    uint8_t Unknown10[4];
    uint32_t Count14;
    uint32_t* List18;
    uint8_t Unknown1c[0x18];
};

struct Node_00467e20 {             // stride 0x94
    uint8_t Unknown00[0x4c];
    Matrix_00467e20 Matrix4c;      // +0x4c; dwords 12..14 are the position at +0x7c
    uint8_t Unknown8c[8];
};

struct Table_00467e20 {
    uint8_t Unknown00[0x1ac];
    Device_00467e20* Device1ac;
    uint32_t Count1b0;
    Rec_00467e20* Recs1b4;
    Row_00467e20* Rows1b8;
    uint8_t Unknown1bc[4];
    Node_00467e20* Nodes1c0;
    uint8_t Unknown1c4[0x20];
    uint32_t* Built1e4;            // bitmap, one bit per record
    uint8_t Unknown1e8[0x10];
    uint8_t Single1f8;
};

struct Entry_00467e20 {            // stride 0x40
    uint32_t w[9];
    uint32_t Index24;
    uint32_t w28[6];
};

struct Self_00467e20 {
    uint8_t Unknown00[4];
    Table_00467e20* Table04;
    uint8_t Unknown08[0x160];
    DrawObj_00467e20* Fallback168;
    uint8_t Unknown16c[4];
    uint32_t Count170;
    Entry_00467e20* Entries174;
};
#pragma pack(pop)

#define DAT_0063f324 GP4_GLOBAL(uint8_t, 0x0063f324)
#define DAT_009fb34c GP4_GLOBAL(uint8_t, 0x009fb34c)
#define DAT_009fb358 GP4_GLOBAL(Matrix_00467e20, 0x009fb358)
#define DAT_009fb3a0 GP4_GLOBAL(Matrix_00467e20, 0x009fb3a0)
#define DAT_009fb3e0 GP4_GLOBAL(uint8_t, 0x009fb3e0)
#define DAT_009fb3e4 GP4_GLOBAL(Device_00467e20*, 0x009fb3e4)
#define DAT_009fb560 GP4_ARRAY(uint32_t, 0x009fb560)

static Rec_00467e20* RecLookup_00467e20(Table_00467e20* t, uint32_t index) {
    return (index < t->Count1b0) ? t->Recs1b4 + index : (Rec_00467e20*)0;
}

static void RaiseMax_00467e20(DrawObj_00467e20* obj) {
    uint8_t v = (uint8_t)obj->Field5c;
    if (!(DAT_0063f324 > v))
        DAT_0063f324 = v;
}

// FUNCTION: GP4 0x00467e20
void __fastcall FUN_00467e20(Self_00467e20* self, void* /*edx*/, int32_t arg) {
    if (self->Count170 == 0)
        return;
    uint32_t mask = self->Table04->Device1ac->Mask570;
    gp4::cdecl_<0x0045ec10, int>(self);

    Matrix_00467e20 world = DAT_009fb3a0;
    if (DAT_009fb3e0 != 0)
        gp4::stdcall_<0x0055c3ee, int>(&world, &DAT_009fb358, &world);
    {
        Device_00467e20* dev = self->Table04->Device1ac;
        dev->World2018 = world;
        dev->Device08->SetTransform(0x100, reinterpret_cast<D3DMATRIX*>(&world));
    }

    if (arg == -1) {
        uint32_t count = self->Table04->Count1b0;
        for (uint32_t i = 0; i < count; i++) {
            Row_00467e20* row = &self->Table04->Rows1b8[i];
            if ((row->Flags00 & 0x18) == 8 && (row->Mask04 & mask) != 0)
                DAT_009fb560[i] = 1;
            else
                DAT_009fb560[i] = 0;
        }
    }

    if (DAT_009fb34c < DAT_0063f324) {
        do {
            Table_00467e20* table = self->Table04;
            if (table->Single1f8 != 0 && arg == -1) {
                int32_t start = -1;
                Entry_00467e20* run = 0;
                Entry_00467e20* entry = self->Entries174;
                for (uint32_t i = 0; i < self->Count170; i++, entry++) {
                    uint32_t index = entry->Index24;
                    if (DAT_009fb560[index] == 0) {
                        if (run != 0) {
                            gp4::thiscall_<0x00467b50, int>(self, run, (int32_t)(i - start));
                            start = -1;
                            run = 0;
                        }
                    } else if ((self->Table04->Rows1b8[index].Flags00 & 0x144) != 0) {
                        if (run != 0) {
                            gp4::thiscall_<0x00467b50, int>(self, run, (int32_t)(i - start));
                            run = 0;
                        }
                        uint32_t n = entry->Index24;
                        if ((self->Table04->Built1e4[n >> 5] & (1u << (n & 0x1f))) == 0) {
                            gp4::thiscall_<0x0044bd00, int>(DAT_009fb3e4, self->Table04, n);
                            uint32_t n2 = entry->Index24;
                            self->Table04->Built1e4[n2 >> 5] |= 1u << (n2 & 0x1f);
                        }
                    } else if (run == 0) {
                        start = (int32_t)i;
                        run = entry;
                    }
                }
                if (run != 0)
                    gp4::thiscall_<0x00467b50, int>(self, run, (int32_t)(self->Count170 - start));
            } else {
                uint32_t last = 0xffffffffu;
                if (arg == -1) {
                    Matrix_00467e20 base = DAT_009fb3e4->Base1fd8;
                    Entry_00467e20* entry = self->Entries174;
                    for (uint32_t i = 0; i < self->Count170; i++, entry++) {
                        uint32_t index = entry->Index24;
                        if (DAT_009fb560[index] == 0)
                            continue;
                        Table_00467e20* t = self->Table04;
                        uint32_t flags = t->Rows1b8[index].Flags00;
                        if ((flags & 0x44) != 0) {
                            if ((t->Built1e4[index >> 5] & (1u << (index & 0x1f))) == 0) {
                                gp4::thiscall_<0x0044bd00, int>(DAT_009fb3e4, t, index);
                                uint32_t n2 = entry->Index24;
                                self->Table04->Built1e4[n2 >> 5] |= 1u << (n2 & 0x1f);
                            }
                            continue;
                        }
                        if (index != last) {
                            Node_00467e20* node = &t->Nodes1c0[index];
                            last = index;
                            if ((flags & 0x100) != 0) {
                                uint32_t x = node->Matrix4c.w[12];
                                uint32_t y = node->Matrix4c.w[13];
                                uint32_t z = node->Matrix4c.w[14];
                                base.w[12] = x;
                                base.w[14] = z;
                                base.w[13] = y;
                                Matrix_00467e20 moved = base;
                                if (DAT_009fb3e0 != 0)
                                    gp4::stdcall_<0x0055c3ee, int>(&moved, &DAT_009fb358, &moved);
                                Device_00467e20* dev = DAT_009fb3e4;
                                dev->World2018 = moved;
                                dev->Device08->SetTransform(0x100,
                                                            reinterpret_cast<D3DMATRIX*>(&moved));
                            } else {
                                Matrix_00467e20 local = node->Matrix4c;
                                if (DAT_009fb3e0 != 0)
                                    gp4::stdcall_<0x0055c3ee, int>(&local, &DAT_009fb358, &local);
                                Device_00467e20* dev = DAT_009fb3e4;
                                dev->World2018 = local;
                                dev->Device08->SetTransform(0x100,
                                                            reinterpret_cast<D3DMATRIX*>(&local));
                            }
                            gp4::thiscall_<0x0044d290, int>(DAT_009fb3e4, 0x8f, (flags & 2) ? 1 : 0);
                        }
                        Rec_00467e20* rec = RecLookup_00467e20(self->Table04, entry->Index24);
                        uint32_t ri = rec->Index0c;
                        Sub_00467e20* sub = rec->Sub08;
                        DrawObj_00467e20* obj = sub->Items14[ri].Obj00;
                        if (obj == 0)
                            obj = self->Fallback168;
                        obj->vtbl->Slot14(obj, 0, entry, 1,
                                          ((uint32_t)(uintptr_t)sub & 0xffffff00u) | DAT_009fb34c);
                        RaiseMax_00467e20(obj);
                    }
                } else if ((table->Rows1b8[arg].Mask04 & mask) != 0) {
                    Rec_00467e20* rec = RecLookup_00467e20(table, (uint32_t)arg);
                    uint32_t n = rec->Count14;
                    uint32_t* list = rec->List18;
                    Rec_00467e20* rec2 = RecLookup_00467e20(table, (uint32_t)arg);
                    uint32_t ri = rec2->Index0c;
                    Item24_00467e20* items = rec2->Sub08->Items14;
                    DrawObj_00467e20* obj = items[ri].Obj00;
                    if (obj == 0)
                        obj = self->Fallback168;
                    uint32_t upper = (uint32_t)(uintptr_t)items;
                    for (uint32_t k = 0; k < n; k++) {
                        obj->vtbl->Slot14(obj, 0, self->Entries174 + list[k], 1,
                                          (upper & 0xffffff00u) | DAT_009fb34c);
                        RaiseMax_00467e20(obj);
                        upper = n;
                    }
                }
            }
            DAT_009fb34c++;
        } while (DAT_009fb34c < DAT_0063f324);
    }
    gp4::cdecl_<0x0045ed80, void>();
}
GP4_IMPL(0x00467e20, FUN_00467e20, "thiscall(ptr[0x178]:{4:ptr[0x298]:{0x1ac:ptr[0x24c0]:{*bytes, 8:ptr[16]:com=IDirect3DDevice8, 0x270:u32{=0,1}, 0x4c3:u8, 0x570:u32{=1,2,3}, 0x603:u8{0xff,0xff,0,1}, 0xe74:u8{=0,1,2}, 0x24a8:u32{=0,1}, 0x24ac:u32{=16}, 0x24b0:ptr[0x400]:bytes, 0x24b4:ptr[0x40]:bytes}, 0x1b0:u32{=4}, 0x1b4:ptr[0xd8]:{0x4:u32{=0}, 0x8:ptr[0x18]:{0:ptr[0x50]:{0*4/0x14:u32{=0,32},0x10*4/0x14:f32{=1.0,2.0}}, 4:ptr[0xf0]:{*bytes, 0x38*4/0x3c:u8{=1}}, 0x14:ptr[0x90]:{0x0:nptr[0x60]:{0:ptr[0x18]:{0x14:u32{=0x005a8350}}, 0x5c:u32[0..3]},0x24:nptr[0x60]:{0:ptr[0x18]:{0x14:u32{=0x005a8350}}, 0x5c:u32[0..3]},0x48:nptr[0x60]:{0:ptr[0x18]:{0x14:u32{=0x005a8350}}, 0x5c:u32[0..3]},0x6c:nptr[0x60]:{0:ptr[0x18]:{0x14:u32{=0x005a8350}}, 0x5c:u32[0..3]}}}, 0xc:u32{=0,1,2,3}, 0x14:u32{=0,1,3}, 0x18:ptr[0x10]:{0*4/4:u32{=0,1,2,3}}, 0x38:u32{=0}, 0x3c:ptr[0x18]:{0:ptr[0x50]:{0*4/0x14:u32{=0,32},0x10*4/0x14:f32{=1.0,2.0}}, 4:ptr[0xf0]:{*bytes, 0x38*4/0x3c:u8{=1}}, 0x14:ptr[0x90]:{0x0:nptr[0x60]:{0:ptr[0x18]:{0x14:u32{=0x005a8350}}, 0x5c:u32[0..3]},0x24:nptr[0x60]:{0:ptr[0x18]:{0x14:u32{=0x005a8350}}, 0x5c:u32[0..3]},0x48:nptr[0x60]:{0:ptr[0x18]:{0x14:u32{=0x005a8350}}, 0x5c:u32[0..3]},0x6c:nptr[0x60]:{0:ptr[0x18]:{0x14:u32{=0x005a8350}}, 0x5c:u32[0..3]}}}, 0x40:u32{=0,1,2,3}, 0x48:u32{=0,1,3}, 0x4c:ptr[0x10]:{0*4/4:u32{=0,1,2,3}}, 0x6c:u32{=0}, 0x70:ptr[0x18]:{0:ptr[0x50]:{0*4/0x14:u32{=0,32},0x10*4/0x14:f32{=1.0,2.0}}, 4:ptr[0xf0]:{*bytes, 0x38*4/0x3c:u8{=1}}, 0x14:ptr[0x90]:{0x0:nptr[0x60]:{0:ptr[0x18]:{0x14:u32{=0x005a8350}}, 0x5c:u32[0..3]},0x24:nptr[0x60]:{0:ptr[0x18]:{0x14:u32{=0x005a8350}}, 0x5c:u32[0..3]},0x48:nptr[0x60]:{0:ptr[0x18]:{0x14:u32{=0x005a8350}}, 0x5c:u32[0..3]},0x6c:nptr[0x60]:{0:ptr[0x18]:{0x14:u32{=0x005a8350}}, 0x5c:u32[0..3]}}}, 0x74:u32{=0,1,2,3}, 0x7c:u32{=0,1,3}, 0x80:ptr[0x10]:{0*4/4:u32{=0,1,2,3}}, 0xa0:u32{=0}, 0xa4:ptr[0x18]:{0:ptr[0x50]:{0*4/0x14:u32{=0,32},0x10*4/0x14:f32{=1.0,2.0}}, 4:ptr[0xf0]:{*bytes, 0x38*4/0x3c:u8{=1}}, 0x14:ptr[0x90]:{0x0:nptr[0x60]:{0:ptr[0x18]:{0x14:u32{=0x005a8350}}, 0x5c:u32[0..3]},0x24:nptr[0x60]:{0:ptr[0x18]:{0x14:u32{=0x005a8350}}, 0x5c:u32[0..3]},0x48:nptr[0x60]:{0:ptr[0x18]:{0x14:u32{=0x005a8350}}, 0x5c:u32[0..3]},0x6c:nptr[0x60]:{0:ptr[0x18]:{0x14:u32{=0x005a8350}}, 0x5c:u32[0..3]}}}, 0xa8:u32{=0,1,2,3}, 0xb0:u32{=0,1,3}, 0xb4:ptr[0x10]:{0*4/4:u32{=0,1,2,3}}}, 0x1b8:ptr[0x58]:{0*4/0x14:u32{=0,8,0x44,0x48,4,0x108,0x10a,2,10,0x14c,0x108,8,10}, 4*4/0x14:u32{=0,1,3}}, 0x1c0:ptr[0x254]:bytes, 0x1e4:ptr[8]:{0:u32{=0,1,5,0xa,0xf}}, 0x1f8:u8{=0,1}, 0x1fc:u32{=0,1,2,3}, 0x294:u8{=0}}, 0x14:u32{=0,1,4,8}, 0x24:u32{=32}, 0x28:ptr[0x90]:{0x80:f32{=1.0,2.0},0x84:f32{=1.0,2.0},0x88:f32{=1.0,2.0}}, 0x130:u32{=0}, 0x13c:ptr[16]:com=IDirect3DVertexBuffer8, 0x140:ptr[16]:com=IDirect3DIndexBuffer8, 0x168:ptr[0x60]:{0:ptr[0x18]:{0x14:u32{=0x005a8350}}, 0x5c:u32[0..3]}, 0x170:u32{=0,1,2,3,4}, 0x174:ptr[0x100]:{0x0:u32{0,7}, 0x20:u32{0x1111,0x2222}, 0x24:u32{=0,1,2,3}, 0x40:u32{0,7}, 0x60:u32{0x1111,0x2222}, 0x64:u32{=0,1,2,3}, 0x80:u32{0,7}, 0xa0:u32{0x1111,0x2222}, 0xa4:u32{=0,1,2,3}, 0xc0:u32{0,7}, 0xe0:u32{0x1111,0x2222}, 0xe4:u32{=0,1,2,3}}}, i32{=-1,-1,0,1,2,3}) -> void; gfields={0x009fb3a0*16/4:f32{=1.0,2.0}, 0x009fb358*16/4:f32{=1.0,2.0}}")
