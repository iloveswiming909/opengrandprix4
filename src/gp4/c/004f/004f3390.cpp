#include <gp4/gp4.h>
#include <gp4/x87.h>

using gp4::x87::Ext;
using gp4::x87::ext_f32;
using gp4::x87::narrow_f32;

#pragma pack(push, 1)
struct Pos_004f3390 { float x, y, z; };
struct Rec_004f3390 {            // 0xa0
    uint8_t Unknown00[0x74];
    float X;                     // 0x74
    float Y;                     // 0x78
    float Z;                     // 0x7c
    uint8_t Unknown80[0x20];
};
struct Detail_004f3390 {         // 0x20
    int32_t NearCount;           // 0x00
    int32_t MaxCount;            // 0x04
    int32_t FullCount;           // 0x08
    float NearDistSq;            // 0x0c
    float CullDistSq;            // 0x10
    uint8_t Unknown14[4];
    float PartDistSq;            // 0x18
    float PartDrawDistSq;        // 0x1c
};
struct Self_004f3390 {
    uint8_t Unknown00[0x14];
    int32_t* PartCounts;         // 0x14
    int32_t* PartStarts;         // 0x18
    uint8_t Unknown1c[0x10];
    int32_t* PartStates;         // 0x2c
    int32_t ObjectCount;         // 0x30
    int32_t SortedCount;         // 0x34
    uint8_t Unknown38[0xc];
    int32_t Stride44;            // 0x44
    uint8_t Unknown48[0x1fc - 0x48];
    uint8_t* Enabled;            // 0x1fc
    uint8_t* Visible;            // 0x200
    uint8_t* Near204;            // 0x204
    uint8_t* Reduced208;         // 0x208
    uint8_t* PartEnabled;        // 0x20c
    uint8_t* Unknown210;
    uint8_t* PartVisible;        // 0x214
    Rec_004f3390* Records;       // 0x218
    uint8_t Unknown21c[0x580 - 0x21c];
    Detail_004f3390 Details[5];  // 0x580
    int32_t* Order;              // 0x620
    float* Dist;                 // 0x624
};
#pragma pack(pop)

#define g_bView_Mode GP4_GLOBAL(uint8_t, 0x0066d7a4)
#define g_nTrackCam_CurrentIndex GP4_GLOBAL(uint32_t, 0x00679bd8)
#define g_nTrackCam_Count GP4_GLOBAL(uint32_t, 0x006f3ad8)
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)
#define DAT_005f06ac GP4_GLOBAL(float, 0x005f06ac)
#define DAT_00a9ec20 GP4_GLOBAL(float, 0x00a9ec20)
#define DAT_00a9ec24 GP4_GLOBAL(float, 0x00a9ec24)
#define DAT_00a9ec28 GP4_GLOBAL(float, 0x00a9ec28)
#define DAT_00aa0820 GP4_GLOBAL(uint8_t*, 0x00aa0820)

// FUNCTION: GP4 0x004f3390
void __fastcall FUN_004f3390(Self_004f3390* self, void* /*edx*/, int detail)
{
    int count = 0;
    float cullScale = 1.0f;
    Ext partScale = ext_f32(DAT_005f0428);
    if (g_bView_Mode == 0x80) {
        uint32_t cam = g_nTrackCam_CurrentIndex;
        if (cam < 2 || cam >= g_nTrackCam_Count - 2)
            cullScale = 2.0f;
        partScale = ext_f32(DAT_005f06ac);
    }

    if (self->SortedCount > 0) {
        int n = 0;
        int i = 0;
        do {
            if (self->Enabled[i] != 0) {
                uint8_t* visible = self->Visible + i;
                if (*visible != 0) {
                    const Pos_004f3390* pos = (const Pos_004f3390*)(DAT_00aa0820 + i * 0xc);
                    Ext dz = ext_f32(pos->z) - ext_f32(DAT_00a9ec28);
                    Ext dx = ext_f32(pos->x) - ext_f32(DAT_00a9ec20);
                    Ext distSq = dx * dx + dz * dz;
                    int near = gp4::x87::fcom(distSq, ext_f32(cullScale) * ext_f32(self->Details[detail].CullDistSq));
                    if ((near & 0x100) && !(near & 0x400)) {
                        n++;
                        self->Dist[n - 1] = narrow_f32(distSq);
                        self->Order[n - 1] = i;
                    } else {
                        *visible = 0;
                        for (int j = 0; j < self->Stride44; j++)
                            self->PartVisible[self->Stride44 * i + j] = 0;
                    }
                }
            }
            i++;
        } while (i < self->SortedCount);
        count = n;
    }

    bool swapped;
    do {
        swapped = false;
        for (int c = 0; c < count - 1; c++) {
            float* dist = self->Dist;
            if (dist[c + 1] < dist[c]) {
                uint32_t low = ((uint32_t*)dist)[c];
                float high = dist[c + 1];
                ((uint32_t*)dist)[c + 1] = low;
                self->Dist[c] = high;
                int32_t a = self->Order[c];
                int32_t b = self->Order[c + 1];
                self->Order[c + 1] = a;
                swapped = true;
                self->Order[c] = b;
            }
        }
    } while (swapped);

    Detail_004f3390* d = &self->Details[detail];
    if (d->MaxCount < count) {
        int k = d->MaxCount;
        do {
            self->Visible[self->Order[k]] = 0;
            k++;
        } while (k < count);
        count = d->MaxCount;
    }

    for (int m = 0; m < count; m++) {
        uint8_t* nearFlags = self->Near204;
        if (m < d->NearCount) {
            int32_t object = self->Order[m];
            if (gp4::x87::fcom(ext_f32(self->Dist[m]), ext_f32(d->NearDistSq)) & 0x4100)
                nearFlags[object] = 1;
            else
                nearFlags[object] = 0;
        } else {
            nearFlags[self->Order[m]] = 0;
        }
        uint8_t* reduced = self->Reduced208;
        if (m < d->FullCount)
            reduced[self->Order[m]] = 0;
        else
            reduced[self->Order[m]] = 1;
    }

    int obj = self->SortedCount;
    int part = self->PartStarts[obj];
    if (obj < self->ObjectCount) {
        do {
            self->Near204[obj] = 0;
            self->Reduced208[obj] = 0;
            uint8_t enabled = self->Enabled[obj];
            int parts = self->PartCounts[obj];
            if (enabled != 0) {
                int p = 0;
                if (parts > 0) {
                    do {
                        const Rec_004f3390* rec = &self->Records[part];
                        Ext dy = ext_f32(rec->Y) - ext_f32(DAT_00a9ec24);
                        Ext dz = ext_f32(rec->Z) - ext_f32(DAT_00a9ec28);
                        Ext dx = ext_f32(rec->X) - ext_f32(DAT_00a9ec20);
                        Ext distSq = (dy * dy + dx * dx) + dz * dz;
                        int status = gp4::x87::fcom(distSq, partScale * ext_f32(d->PartDrawDistSq));
                        if ((status & 0x100) && !(status & 0x400)) {
                            self->PartVisible[part] = 1;
                            int s2 = gp4::x87::fcom(distSq, ext_f32(d->PartDistSq));
                            if ((s2 & 0x100) && !(s2 & 0x400))
                                self->Near204[obj] = 1;
                        } else {
                            self->PartVisible[part] = 0;
                        }
                        part++;
                        p++;
                    } while (p < self->PartCounts[obj]);
                }
            } else {
                part += parts;
            }
            obj++;
        } while (obj < self->ObjectCount);
    }

    int index = 0;
    for (int o = 0; o < self->ObjectCount; o++) {
        if (self->Enabled[o] != 0 && self->Visible[o] != 0) {
            int p = 0;
            if (self->PartCounts[o] > 0) {
                do {
                    if (self->PartEnabled[index] != 0 && self->PartVisible[index] != 0) {
                        int32_t state = self->PartStates[index];
                        if (state == 0) {
                            if (self->Reduced208[o] != 0) {
                                gp4::thiscall_<0x004f2200, void>(self, index);
                                self->PartStates[index] = 1;
                            } else {
                                gp4::thiscall_<0x004f1790, void>(self, index);
                                self->PartStates[index] = 2;
                            }
                        } else if (state == 1 && self->Reduced208[o] == 0) {
                            gp4::thiscall_<0x004f1790, void>(self, index);
                            self->PartStates[index] = 2;
                        }
                    }
                    index++;
                    p++;
                } while (p < self->PartCounts[o]);
            }
        } else {
            index += self->PartCounts[o];
        }
    }
}
GP4_IMPL(0x004f3390, FUN_004f3390,
    "thiscall(ptr[0x628]:{0x14:ptr[0x10]:{0*4/4:u32{=0,1,2}},0x18:ptr[0x10]:{0*4/4:u32{=0}}, 0x2c:ptr[0x10]:{0*4/4:u32{=0,1,2}}, 0x30:u32{=0,1,2}, 0x34:u32{=0,1,2,3}, 0x44:u32{=0,1,2}, 0x188:ptr[0x30]:{4:u32{=1,3,4}, 0x28:ptr[0x40]:{0*4/0x10:u32{=0,1}, 4*4/0x10:u32{=0}, 0xc*4/0x10:f32}}, 0x1fc:ptr[0x10]:u8{0,1,1,1}, 0x200:ptr[0x10]:u8{0,1,1,1}, 0x204:ptr[0x10]:bytes, 0x208:ptr[0x10]:bytes, 0x20c:ptr[0x10]:u8{0,1,1,1}, 0x210:ptr[0x100]:bytes, 0x214:ptr[0x10]:u8{0,1,1,1}, 0x218:ptr[0x280]:{0*4/0xa0:ptr[0x10]:{0*4/4:ptr[0x60]:f32}, 4*4/0xa0:ptr[0x10]:{0*4/4:ptr[0x60]:f32}, 8*4/0xa0:f32, 0xc*4/0xa0:f32, 0x10*4/0xa0:f32, 0x14*4/0xa0:u32{=0,1,2}, 0x18*4/0xa0:u32{=0,1,2}, 0x1c*4/0xa0:u32{=0,1,2}, 0x20*4/0xa0:u32{=0,1,2}, 0x24*4/0xa0:u32{=1,2,3,4,5,6}, 0x68*4/0xa0:f32, 0x6c*4/0xa0:f32, 0x70*4/0xa0:f32, 0x74*4/0xa0:f32{=0.0,1.0,2.0,-3.0}, 0x78*4/0xa0:f32{=0.0,1.0,2.0,-3.0}, 0x7c*4/0xa0:f32{=0.0,1.0,2.0,-3.0}, 0x80*4/0xa0:f32, 0x84*4/0xa0:f32, 0x88*4/0xa0:f32, 0x8c*4/0xa0:f32, 0x90*4/0xa0:ptr[0x80]:f32, 0x94*4/0xa0:ptr[0x80]:f32, 0x98*4/0xa0:u8{=0,1}},0x580*4/0x20:u32{=0,1,2,3}, 0x584*4/0x20:u32{=0,1,2,3}, 0x588*4/0x20:u32{=0,1,2,3}, 0x58c*4/0x20:f32{=1.0,5.0,20.0}, 0x590*4/0x20:f32{=1.0,5.0,100.0}, 0x598*4/0x20:f32{=1.0,5.0,20.0}, 0x59c*4/0x20:f32{=1.0,5.0,100.0}, 0x620:ptr[0x10]:bytes, 0x624:ptr[0x10]:bytes}, i32{=0,1,2,3}) -> void; gfields={0x0066d7a4:u8{=0,0x80}, 0x00679bd8:u32[0..8], 0x006f3ad8:u32[2..8], 0x00a9ec20:f32{=0.0,1.0}, 0x00a9ec24:f32{=0.0,1.0}, 0x00a9ec28:f32{=0.0,1.0}, 0x00aa0820:ptr[0x30]:f32{=0.0,1.0,2.0,-1.0,3.0}}")
