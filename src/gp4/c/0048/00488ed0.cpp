#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Unknown_00488ed0_Rec {
    uint8_t pad000[0x174];
    uint8_t b174;
    uint8_t pad175[3];
    void* f178;
    int32_t f17c;
    int32_t f180;
    float f184;
    float f188;
    float f18c;
    uint8_t b190;
    uint8_t pad191[0x2a0 - 0x191];
};
struct Unknown_00488ed0_Self {
    uint8_t pad000[0x18];
    void* queue18;
    uint8_t pad01c[0xd4 - 0x1c];
    uint8_t block_d4[0x10];
    uint8_t e4[0x1a];
    uint8_t pad0fe[2];
    int32_t f100;
    uint8_t pad104[0x364 - 0x104];
    float f364;
    float f368;
    float f36c;
    uint8_t pad370[0x4a04 - 0x370];
    uint8_t b4a04;
    uint8_t pad4a05[0x4a30 - 0x4a05];
    void* src4a30;
    uint8_t pad4a34[0x4a3c - 0x4a34];
    uint8_t block4a3c[0x10];
    uint8_t b4a4c;
};
struct Unknown_00488ed0_Renderer {
    uint8_t pad00[8];
    IDirect3DDevice8* Device;
    uint8_t pad0c[0x20d8 - 0x0c];
    uint8_t LightCached20d8;
    uint8_t pad20d9[7];
    D3DLIGHT8 Light20e0;
};
struct Unknown_00488ed0_QueueEnt { int32_t id; int32_t f180; uint8_t flag; uint8_t pad9[3]; };
#pragma pack(pop)

#define DAT_005f065c GP4_GLOBAL(float, 0x005f065c)
#define DAT_00644280 GP4_GLOBAL(int32_t, 0x00644280)
#define DAT_00644284 GP4_GLOBAL(int32_t, 0x00644284)
#define DAT_00644374 GP4_ARRAY(uint8_t, 0x00644374)
#define DAT_006444d0 GP4_ARRAY(uint32_t, 0x006444d0)
#define DAT_00644ba8 GP4_GLOBAL(int32_t, 0x00644ba8)
#define DAT_00644bac GP4_GLOBAL(int32_t, 0x00644bac)
#define DAT_009fb084 GP4_ARRAY(uint8_t, 0x009fb084)
#define DAT_00a4c998 GP4_GLOBAL(D3DLIGHT8, 0x00a4c998)
#define DAT_00a4c99c GP4_GLOBAL(uint32_t, 0x00a4c99c)
#define DAT_00a4c9a0 GP4_GLOBAL(uint32_t, 0x00a4c9a0)
#define DAT_00a4c9a4 GP4_GLOBAL(uint32_t, 0x00a4c9a4)
#define DAT_00a4c9d8 GP4_GLOBAL(uint32_t, 0x00a4c9d8)
#define DAT_00a4c9dc GP4_GLOBAL(uint32_t, 0x00a4c9dc)
#define DAT_00a4c9e0 GP4_GLOBAL(uint32_t, 0x00a4c9e0)
#define DAT_00a4ca00 GP4_GLOBAL(uint32_t, 0x00a4ca00)
#define DAT_00a4ca04 GP4_GLOBAL(uint32_t, 0x00a4ca04)
#define DAT_00a4ca08 GP4_GLOBAL(uint32_t, 0x00a4ca08)
#define DAT_00a4caec GP4_GLOBAL(uint32_t, 0x00a4caec)
#define DAT_00a4caf0 GP4_GLOBAL(uint32_t, 0x00a4caf0)
#define DAT_00a4d4c4 GP4_GLOBAL(uint32_t, 0x00a4d4c4)
#define DAT_00a4d518 GP4_GLOBAL(uint32_t, 0x00a4d518)
#define DAT_00a4d684 GP4_GLOBAL(void*, 0x00a4d684)
#define DAT_00a4d68c GP4_GLOBAL(void*, 0x00a4d68c)
#define DAT_00a4d690 GP4_GLOBAL(int32_t, 0x00a4d690)
#define g_ObjQueue GP4_ARRAY(Unknown_00488ed0_QueueEnt, 0x00a4d298)
#define g_pD3DEngine GP4_GLOBAL(Unknown_00488ed0_Renderer*, 0x00a4dc28)

typedef int (__thiscall *Vt10Fn)(void* self, int a, int b, int c);
static int CallVt10(void* obj, int a, int b, int c) {
    return (*reinterpret_cast<Vt10Fn**>(obj))[4](obj, a, b, c);
}
static Unknown_00488ed0_Rec* RecAt(Unknown_00488ed0_Self* s, int i) {
    return reinterpret_cast<Unknown_00488ed0_Rec*>(reinterpret_cast<uint8_t*>(s) + i * 0x2a0);
}
static void CacheLight488ed0() {
    DAT_00a4c99c = DAT_00a4d4c4;
    DAT_00a4c9a0 = DAT_00a4caf0;
    DAT_00a4c9a4 = DAT_00a4caec;
    DAT_00a4c9d8 = DAT_00a4ca00;
    DAT_00a4c9dc = DAT_00a4ca04;
    DAT_00a4c9e0 = DAT_00a4ca08;
    gp4::thiscall_<0x0044d290, int>(g_pD3DEngine, 0x8b, DAT_00a4d518);
    Unknown_00488ed0_Renderer* r = g_pD3DEngine;
    if (r->Device->SetLight(0, &DAT_00a4c998) >= 0) {
        r->LightCached20d8 = 1;
        uint32_t* d = reinterpret_cast<uint32_t*>(&r->Light20e0);
        const uint32_t* s = reinterpret_cast<const uint32_t*>(&DAT_00a4c998);
        for (int k = 0x1a; k != 0; --k) *d++ = *s++;
    }
    DAT_00644ba8 = 0x19;
}

// FUNCTION: GP4 0x00488ed0
void __cdecl FUN_00488ed0(gp4::Regs* r) {
    Unknown_00488ed0_Self* self = reinterpret_cast<Unknown_00488ed0_Self*>(r->ecx);
    const int param_2 = GP4_REGS_ARG(0, int);
    int32_t* param_3 = GP4_REGS_ARG(1, int32_t*);
    if (self->b4a04 == 0) {
        r->eax &= 0xffffff00;
        return;
    }
    uint8_t local_40[64];
    if (param_3 != 0) {
        int32_t iVar7 = *param_3;
        while (iVar7 != 0x19) {
            gp4::cdecl_<0x00488c60, void>(self->src4a30, iVar7);
            void* iVar13;
            int iVar5;
            uint8_t* puVar4;
            if (iVar7 == 0x14 || iVar7 == 0x12) {
                iVar5 = -1;
                iVar13 = DAT_00a4d684;
                puVar4 = 0;
            } else {
                Unknown_00488ed0_Rec* rec = RecAt(self, iVar7);
                iVar5 = rec->f180;
                iVar13 = rec->f178;
                if (iVar5 == -1) {
                    puVar4 = 0;
                } else {
                    gp4::stdcall_<0x0055cd4b, void>(local_40, rec->f184, rec->f188, rec->f18c);
                    puVar4 = local_40;
                }
            }
            gp4::thiscall_<0x00487860, int>(self, iVar13, 0, 0x3f800000, iVar7, param_2, puVar4, 0);
            void** slot4 = reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(iVar13) + 4);
            CallVt10(*slot4, iVar5, 0, 0);
            if (iVar7 == 1) {
                CallVt10(*slot4, DAT_00644280, 0, 0);
                CallVt10(*slot4, DAT_00644284, 0, 0);
            }
            ++param_3;
            iVar7 = *param_3;
        }
        if (DAT_00644ba8 != 0x19) CacheLight488ed0();
    } else {
        bool bVar16 = (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(self) + 0x2d4)) == 0;
        uint8_t flags[25];
        for (int k = 0; k < 25; ++k) flags[k] = 0;
        uint8_t f11 = 0;
        uint8_t f12 = 0;
        uint32_t save1c = 0;
        uint8_t saved13 = DAT_00644374[DAT_006444d0[0]];
        bool bVar15 = self->e4[0] >= saved13;
        uint8_t count = 0;
        for (int esi = 0; esi < 0x19; ++esi) {
            if (esi == 1) continue;
            Unknown_00488ed0_Rec* rec = RecAt(self, esi);
            int32_t id = rec->f17c;
            uint8_t* recb = reinterpret_cast<uint8_t*>(rec);
            if (id == 0x19) {
                if (recb[0x2d4] != 0 && recb[0x2d5] == 0 && rec->b174 != 0)
                    flags[esi] = 1;
            } else if (recb[0x2d5] == 0 && recb[0x2d4] != 0 && rec->b174 != 0) {
                if (bVar16 || rec->b190 != 0) {
                    flags[id] = 1;
                    g_ObjQueue[count].id = id;
                    g_ObjQueue[count].f180 = rec->f180;
                    g_ObjQueue[count].flag = 1;
                    ++count;
                } else if (!bVar15) {
                    g_ObjQueue[count].id = id;
                    g_ObjQueue[count].f180 = rec->f180;
                    g_ObjQueue[count].flag = 0;
                    ++count;
                    flags[esi] = 1;
                }
            } else {
                f11 = 1;
                g_ObjQueue[count].id = id;
                g_ObjQueue[count].f180 = rec->f180;
                g_ObjQueue[count].flag = 0;
                ++count;
            }
        }
        if (bVar15 && f11) {
            f12 = self->e4[0];
            save1c = self->f100;
            self->e4[0] = saved13 - 1;
            self->f100 = 0;
        }
        if (count != 0) {
            for (int k = count; k != 0; --k) {
                int32_t f180 = g_ObjQueue[k - 1].f180;
                int32_t qid = g_ObjQueue[k - 1].id;
                uint8_t qflg = g_ObjQueue[k - 1].flag;
                uint8_t idx = self->e4[qid];
                void* obj = reinterpret_cast<void**>(RecAt(self, qid)->f178)[idx + 1];
                gp4::thiscall_<0x00457660, void>(obj, qflg, f180);
            }
        }
        {
            void* obj0 = reinterpret_cast<void**>(RecAt(self, 0)->f178)[self->e4[0] + 1];
            gp4::thiscall_<0x00457660, void>(obj0, bVar16 ? 0 : 1, 0);
        }
        for (int esi = 0; esi < 0x19; ++esi) {
            if (flags[esi] == 0) continue;
            gp4::cdecl_<0x00488c60, void>(self->src4a30, esi);
            void* ebx = 0;
            if (DAT_00a4d68c != 0) {
                if (esi == 0 || RecAt(self, esi)->b174 != 0) {
                    if (bVar16) {
                        float q = gp4::x87::narrow_f32(gp4::x87::ext_f32(self->f368) + gp4::x87::ext_f32(DAT_005f065c));
                        if (gp4::cdecl_<0x00453330, int>(self->f364, q, self->f36c, (void*)0) != -1)
                            ebx = DAT_009fb084;
                    } else {
                        if (self->b4a4c == 0) gp4::thiscall_<0x0048afa0, int>(self);
                        ebx = self->block4a3c;
                    }
                }
            }
            Unknown_00488ed0_Rec* rec = RecAt(self, esi);
            if (!bVar16) {
                int32_t id2 = rec->f17c;
                if (id2 != 0x19 && DAT_006444d0[esi] == DAT_006444d0[id2]) {
                    uint8_t idx2 = self->e4[id2];
                    gp4::stdcall_<0x0055cd4b, void>(local_40, rec->f184, rec->f188, rec->f18c);
                    gp4::thiscall_<0x00487860, int>(self, 0, 0, 0, esi, param_2, local_40, 0);
                    void* obj = reinterpret_cast<void**>(rec->f178)[idx2 + 1];
                    if (DAT_00a4d68c != 0)
                        gp4::thiscall_<0x004b13b0, int>(DAT_00a4d68c, obj, DAT_00a4d690, DAT_00644bac, rec->f180, 0, 0, ebx);
                    else
                        CallVt10(obj, rec->f180, 0, 0);
                    continue;
                }
            }
            gp4::thiscall_<0x00487860, int>(self, 0, 0, 0, esi, param_2, 0, bVar16 ? 1 : 0);
            void* obj = reinterpret_cast<void**>(rec->f178)[self->e4[esi] + 1];
            if (DAT_00a4d68c != 0) {
                gp4::thiscall_<0x004b13b0, int>(DAT_00a4d68c, obj, DAT_00a4d690, DAT_00644bac, -1, 0, 0, ebx);
                if (esi == 0 && ebx != 0) {
                    const uint32_t* s = reinterpret_cast<const uint32_t*>(ebx);
                    for (int k = 0; k < 4; ++k) reinterpret_cast<uint32_t*>(self->block_d4)[k] = s[k];
                }
            } else {
                CallVt10(obj, -1, 0, 0);
            }
        }
        if (DAT_00644ba8 != 0x19) CacheLight488ed0();
        if (bVar15 && f11) {
            self->e4[0] = f12;
            self->f100 = save1c;
        }
    }
    r->eax = gp4::thiscall_<0x0044d290, int>(self->queue18, 0x8e, 0);
}
GP4_IMPL(0x00488ed0, FUN_00488ed0, "regs(ecx:ptr[0x4b60]:{0x18:ptr[0xe80]:{8:ptr[16]:com=IDirect3DDevice8,0x34*8/4:i32{=0,1,2},0x434*8/1:u8,0x574*8/1:u8{0xff,0xff,0,1,2},0xe74:u8},0xe4*0x1a/1:u8{=0},0xe4:u8{0,1},0x100*25/4:f32[-2..2],0x174*25/0x2a0:u8{0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},0x178*25/0x2a0:ptr[0x100]:{4*1/4:ptr[0x200]:{0:ptr[0x40]:{0x10:u32{=0x005a8350}},0x1b0:i32{=1,2},0x1b4:ptr[0x68]:{8*2/0x34:ptr[0x20]:{0:ptr[0x40]:bytes,4:ptr[0x200]:bytes,8:ptr[0x260]:{0x8c*4/0x94:ptr[0x48]:f32,0x90*4/0x94:u8{=0,1}},0x14:ptr[0x80]:bytes,0x18:ptr[0x230]:bytes},0xc*2/0x34:i32[0..3]},0x1bc:ptr[0x100]:bytes,0x1c0:ptr[0x130]:bytes,0x1c4:ptr[0x40]:{0*6/4:i32{=-1}},0x1ec:u32[0..3],0x1f0:ptr[0x600]:{0x14c*3/0x1cc:u32{=0}},0x1f8:u8{=0,1},0x1fc:i32[0..1]},0x2c*3/4:i32{=-1},0x40*3/4:i32{=-1},0x54*8/4:i32{=-1},0xbc*4/1:u8{4,5}},0x178:ptr[0x100]:{4*2/4:ptr[0x200]:{0:ptr[0x40]:{0x10:u32{=0x005a8350}},0x1b0:i32{=1,2},0x1b4:ptr[0x68]:{8*2/0x34:ptr[0x20]:{0:ptr[0x40]:bytes,4:ptr[0x200]:bytes,8:ptr[0x260]:{0x8c*4/0x94:ptr[0x48]:f32,0x90*4/0x94:u8{=0,1}},0x14:ptr[0x80]:bytes,0x18:ptr[0x230]:bytes},0xc*2/0x34:i32[0..3]},0x1bc:ptr[0x100]:bytes,0x1c0:ptr[0x130]:bytes,0x1c4:ptr[0x40]:{0*6/4:i32{=-1}},0x1ec:u32[0..3],0x1f0:ptr[0x600]:{0x14c*3/0x1cc:u32{=0}},0x1f8:u8{=0,1},0x1fc:i32[0..1]},0x2c*3/4:i32{=-1},0x40*3/4:i32{=-1},0x54*8/4:i32{=-1},0xbc*4/1:u8{4,5}},0x17c*25/0x2a0:i32{=1,2,3,5,0x12,0x14,0x19},0x180*25/0x2a0:i32{=-1,-2,0,1,2},0x184*25/0x2a0:f32[-3..3],0x188*25/0x2a0:f32[-3..3],0x18c*25/0x2a0:f32[-3..3],0x190*25/0x2a0:u8{1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},0x2d4*25/0x2a0:u8{0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},0x2d5*25/0x2a0:u8{1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},0x2d4:u8{0,1},0x2d5:u8{0,0,0,1},0x344:f32{=0.0,0.01},0x348:f32{=1.0,0.99,0.5},0x34c:f32{=0.0,-0.01},0x364:f32[-41000..41000],0x368:f32[-3..3],0x36c:f32[-41000..41000],0x370:f32{=1.0},0x3f4*25/0x2a0:f32[0..2],0x4a04:u8{=0,1,1,1},0x4a30:ptr[0x40]:{0x24:f32,0x28:f32,0x2c:f32,0x30:u32{=0,0x404040,0x7f},0x34:u32{=0,0x00ff8040,0x123456}},0x4a34:u8{=0xff,0},0x4a4c:u8{0,1},0x4b5c:u8{0,1}},eax:u32,arg0:nptr[0x40]:{0*16/4:f32[-2..2]},arg1:nptr[0x40]:{0*7/4:i32{=1,2,3,5,0x12,0x14,0x19},0x1c:i32{=0x19}}) -> (eax); pop=8; gfields={0x00644ba8:i32{=0,0x19},0x006444d0*25/4:u32{=0,1},0x00644374*4/1:u8{=1},0x00a4d684:ptr[0x100]:{4*1/4:ptr[0x200]:{0:ptr[0x40]:{0x10:u32{=0x005a8350}},0x1b0:i32{=1,2},0x1b4:ptr[0x68]:{8*2/0x34:ptr[0x20]:{0:ptr[0x40]:bytes,4:ptr[0x200]:bytes,8:ptr[0x260]:{0x8c*4/0x94:ptr[0x48]:f32,0x90*4/0x94:u8{=0,1}},0x14:ptr[0x80]:bytes,0x18:ptr[0x230]:bytes},0xc*2/0x34:i32[0..3]},0x1bc:ptr[0x100]:bytes,0x1c0:ptr[0x130]:bytes,0x1c4:ptr[0x40]:{0*6/4:i32{=-1}},0x1ec:u32[0..3],0x1f0:ptr[0x600]:{0x14c*3/0x1cc:u32{=0}},0x1f8:u8{=0,1},0x1fc:i32[0..1]},0x2c*3/4:i32{=-1},0x40*3/4:i32{=-1},0x54*8/4:i32{=-1},0xbc*4/1:u8{4,5}},0x00a4d68c:nptr[0x100]:{4:ptr[0xe80]:{8:ptr[16]:com=IDirect3DDevice8,0x34*8/4:i32{=0,1,2},0x434*8/1:u8,0x574*8/1:u8{0xff,0xff,0,1,2},0xe74:u8}},0x00a4d518:u32{=0,1,2},0x00a4d5e8:u8{=0,1},0x00a4fcc8:ptr[0xd90]:f32[-100..100],0x00a4d5ec:ptr[0x200]:{0x1b0:u32{=2},0x1b4:ptr[0x70]:{0x8:ptr[0x20]:{0x14:ptr[0x100]:bytes},0xc:u32[0..3],0x3c:ptr[0x20]:{0x14:ptr[0x100]:bytes},0x40:u32[0..3]}},0x00644280:u32{=0,1},0x00644284:u32{=0,1},0x009fb3f8*32/4:ptr[0x100]:bytes,0x00a4dc28:ptr[0x2148]:{8:ptr[16]:com=IDirect3DDevice8}}")
