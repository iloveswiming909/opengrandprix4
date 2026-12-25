#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)
#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)
#define DAT_005f06b0 GP4_GLOBAL(float, 0x005f06b0)
#define DAT_005f06f0 GP4_GLOBAL(float, 0x005f06f0)

#pragma pack(push, 1)
struct Unknown_00465250_State {
    void**  Vtable;
    uint8_t Unknown004[0x23c - 4];
    uint8_t Enabled23c;
    uint8_t Unknown23d[0x254 - 0x23d];
    uint8_t Mask254[8];
    float   Weight25c[8];
};
struct Unknown_00465250_Record {
    float    Values[6];
    uint32_t Value18;
    uint32_t Value1c;
};
struct Unknown_00465250_Pairs {
    float U[8];
    float V[8];
};
struct Unknown_00465250 {
    uint8_t                  Unknown000[4];
    Unknown_00465250_State*  State4;
    uint32_t                 Value8;
    uint8_t                  Unknown00c[0x1c - 0xc];
    uint32_t                 PairCount1c;
    uint8_t                  Unknown020[0x130 - 0x20];
    void*                    Mesh130;
    uint8_t                  Unknown134[0x178 - 0x134];
    uint32_t                 Count178;
    Unknown_00465250_Record* Records17c;
    uint8_t                  Unknown180[0x1c4 - 0x180];
    void*                    Reader1c4;
    uint8_t                  UseMesh1c8;
};
#pragma pack(pop)

typedef int (__stdcall* LockVertexBuffer_t)(void*, uint32_t, uint32_t*);
typedef int (__stdcall* UnlockVertexBuffer_t)(void*);
typedef void (__fastcall* BuildVertex_t)(Unknown_00465250_State*, void*, uint32_t, uint32_t, uint32_t,
                                         Unknown_00465250_Record*, Unknown_00465250_Pairs*);

static float ReadFloat(Unknown_00465250* self) {
    return gp4::thiscall_<0x0045a3f0, float>(self->Reader1c4);
}

// FUNCTION: GP4 0x00465250
uint8_t __fastcall FUN_00465250(Unknown_00465250* self, void* /*edx*/) {
    using gp4::x87::Ext;
    if (self->UseMesh1c8 != 0) {
        uint32_t data;
        void* mesh = self->Mesh130;
        if (mesh != 0 &&
            reinterpret_cast<LockVertexBuffer_t>((*reinterpret_cast<void***>(mesh))[0x38 / 4])(mesh, 0, &data) >= 0) {
            Unknown_00465250_Record record;
            gp4::thiscall_<0x00459730, uint32_t>(&record);
            Unknown_00465250_Pairs pairs;
            gp4::thiscall_<0x00459750, uint32_t>(&pairs);
            for (uint32_t i = 0; i < self->Count178; i++) {
                record.Values[0] = ReadFloat(self);
                record.Values[1] = ReadFloat(self);
                record.Values[2] = ReadFloat(self);
                record.Values[3] = ReadFloat(self);
                record.Values[4] = ReadFloat(self);
                record.Values[5] = ReadFloat(self);
                for (uint32_t j = 0; j < self->PairCount1c; j++) {
                    pairs.U[j] = ReadFloat(self);
                    float v = ReadFloat(self);
                    pairs.V[j] = v;
                    Unknown_00465250_State* s = self->State4;
                    if (s->Mask254[j] != 0) {
                        float x = record.Values[3];
                        Ext z = gp4::x87::ext_f32(record.Values[5]) * gp4::x87::ext_f32(DAT_005f06b0);
                        float w = s->Weight25c[j];
                        if (w < DAT_005f0428) {
                            Ext a = gp4::x87::ext_f32(pairs.U[j]) - gp4::x87::ext_f32(DAT_005f0424);
                            a = a + a;
                            Ext bx = gp4::x87::ext_f32(v) - gp4::x87::ext_f32(DAT_005f0424);
                            float b = gp4::x87::narrow_f32(bx + bx);
                            float scale;
                            if (record.Values[4] < DAT_005f0420) {
                                scale = DAT_005f06b0;
                            } else {
                                scale = DAT_005f0428;
                            }
                            Ext ew = gp4::x87::ext_f32(w);
                            Ext u = gp4::x87::ext_f32(DAT_005f0428) - ew;
                            float uf = gp4::x87::narrow_f32(u);
                            x = gp4::x87::narrow_f32(u * a + ew * gp4::x87::ext_f32(record.Values[3]));
                            Ext eb = gp4::x87::ext_f32(b);
                            float y = gp4::x87::narrow_f32(
                                (gp4::x87::ext_f32(DAT_005f0428) - (eb * eb + a * a)) * gp4::x87::ext_f32(scale) *
                                    gp4::x87::ext_f32(uf) +
                                ew * gp4::x87::ext_f32(record.Values[4]));
                            z = gp4::x87::ext_f32(uf) * eb + ew * z;
                            Ext ey = gp4::x87::ext_f32(y);
                            Ext ex = gp4::x87::ext_f32(x);
                            Ext total = ey * ey + z * z + ex * ex;
                            if (gp4::x87::fcom(total, gp4::x87::ext_f32(DAT_005f06f0)) & 0x4100) {
                                if ((gp4::x87::fcom(total, gp4::x87::ext_f32(DAT_005f06f0)) & 0x4100) != 0x4100) {
                                    z = gp4::x87::ext_f32(DAT_005f0420);
                                    x = 0.0f;
                                } else {
                                    Ext q = gp4::x87::ext_f32(DAT_005f0428) / gp4::x87::fsqrt(total);
                                    x = gp4::x87::narrow_f32(gp4::x87::ext_f32(x) * q);
                                    z = q * z;
                                }
                            } else {
                                Ext q = gp4::x87::ext_f32(DAT_005f0428) / gp4::x87::fsqrt(total);
                                x = gp4::x87::narrow_f32(gp4::x87::ext_f32(x) * q);
                                z = q * z;
                            }
                        }
                        pairs.U[j] = gp4::x87::narrow_f32(
                            (gp4::x87::ext_f32(x) + gp4::x87::ext_f32(DAT_005f0428)) *
                            gp4::x87::ext_f32(DAT_005f0424));
                        pairs.V[j] = gp4::x87::narrow_f32((z + gp4::x87::ext_f32(DAT_005f0428)) *
                                                          gp4::x87::ext_f32(DAT_005f0424));
                    }
                }
                record.Value18 = gp4::thiscall_<0x0045a230, uint32_t>(self->Reader1c4);
                record.Value1c = gp4::thiscall_<0x0045a230, uint32_t>(self->Reader1c4);
                gp4::thiscall_<0x0045a2c0, void>(self->Reader1c4);
                Unknown_00465250_State* state = self->State4;
                reinterpret_cast<BuildVertex_t>(state->Vtable[0])(state, 0, self->Value8, i, self->Count178,
                                                                  &record, &pairs);
                if (self->State4->Enabled23c != 0) {
                    gp4::thiscall_<0x004650e0, int>(self, &record);
                }
                if (self->Mesh130 != 0) {
                    data = gp4::thiscall_<0x00464ee0, uint32_t>(self, &record, &pairs, data);
                }
            }
            void* locked = self->Mesh130;
            if (locked != 0) {
                reinterpret_cast<UnlockVertexBuffer_t>((*reinterpret_cast<void***>(locked))[0x3c / 4])(locked);
            }
        }
    } else {
        for (uint32_t i = 0; i < self->Count178; i++) {
            Unknown_00465250_Record* record = &self->Records17c[i];
            record->Values[0] = ReadFloat(self);
            record->Values[1] = ReadFloat(self);
            record->Values[2] = ReadFloat(self);
            record->Values[3] = ReadFloat(self);
            record->Values[4] = ReadFloat(self);
            record->Values[5] = ReadFloat(self);
            gp4::thiscall_<0x0045a2c0, void>(self->Reader1c4);
            if (self->State4->Enabled23c != 0) {
                gp4::thiscall_<0x004650e0, int>(self, record);
            }
        }
    }
    gp4::thiscall_<0x0045a330, void>(self->Reader1c4);
    gp4::thiscall_<0x0045a2c0, void>(self->Reader1c4);
    if (self->UseMesh1c8 == 0) {
        for (uint32_t i = 0; i < self->Count178; i++) {
            self->Records17c[i].Value18 = 0xffffffff;
            self->Records17c[i].Value1c = 0xffffffff;
        }
    }
    return 1;
}
GP4_IMPL(0x00465250, FUN_00465250, "thiscall(ptr[0x200]:{*bytes, 4:ptr[0x280]:{0:ptr[0x10]:{0:u32{=0x00448f80}}, 0x23c:u8{=0,1}, 0x254*8/1:u8{=0,1,1}, 0x25c*8/4:f32{=0.0,0.25,0.5,1.0,2.0}}, 0xc:u32{=0}, 0x10:u32{=0}, 0x1c:u32[0..8], 0x130:nptr[0x10]:{0:ptr[0x40]:{0x38:u32{=0x005a8350}, 0x3c:u32{=0x005a82b0}}}, 0x178:u32[0..3], 0x17c:ptr[0x80]:bytes, 0x1c4:ptr[0x20]:{8:ptr[0x800]:u8{=0x2c,0x3b,0x31,0x2e,0x0a,0x0d,0x0a,0x0d}, 0x10:u8{=0,0,1}}, 0x1c8:u8{=0,1}}) -> u8")
