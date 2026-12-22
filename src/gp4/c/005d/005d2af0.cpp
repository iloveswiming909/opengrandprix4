#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Unknown_005d2af0 {
    uint32_t Field00;            // 0x000
    uint8_t Unknown04[0x24];
    int32_t Field28;             // 0x028
    uint8_t Unknown2c[0x48];
    uint32_t Field74;            // 0x074
    uint32_t Field78;            // 0x078
    uint32_t Field7c;            // 0x07c
    uint8_t Unknown80[4];
    float Field84;               // 0x084 rect
    float Field88;
    float Field8c;
    float Field90;
    uint8_t Unknown94[0xd0];
    uint8_t Sprite164[0x40];     // 0x164 embedded sprite-list object (0x005cd720 / 0x005cd2c0)
    uint8_t Unknown1a4[4];
    uint32_t LabelVtable1a8;     // 0x1a8 embedded Class_005fa138 label, 0x5e0 bytes (vtable 0x005fa138)
    uint8_t Label1ac[0x5dc];
    int32_t Field788;            // 0x788 selected index
    int32_t Field78c;            // 0x78c current index
    float Field790;              // 0x790
    int32_t Table794;            // 0x794
    uint8_t* Items798;           // 0x798 array of 0x5e4-byte elements (array-new header at -4)
    uint32_t Unknown79c;
    int32_t Count7a0;            // 0x7a0
    float Field7a4;              // 0x7a4 row step
    uint8_t Flag7a8;             // 0x7a8
    uint8_t Flag7a9;             // 0x7a9
    uint8_t Unknown7aa[6];
    float Field7b0;              // 0x7b0
    float Field7b4;              // 0x7b4
    float Field7b8;              // 0x7b8
    float Field7bc;              // 0x7bc
    float Field7c0;              // 0x7c0 scale
    int32_t Field7c4;            // 0x7c4 table index
    uint8_t Unknown7c8[4];
    float Field7cc;              // 0x7cc
    uint8_t Unknown7d0[0x20];
    uint32_t Field7f0;           // 0x7f0
    uint8_t Unknown7f4[4];
    uint32_t Field7f8;           // 0x7f8
    uint8_t Unknown7fc[0x18];
    int32_t Field814;            // 0x814 style key
    uint8_t Flag818;             // 0x818
    uint8_t Unknown819[7];
};
#pragma pack(pop)
static_assert(offsetof(Unknown_005d2af0, LabelVtable1a8) == 0x1a8, "label offset");
static_assert(offsetof(Unknown_005d2af0, Field788) == 0x788, "788");
static_assert(offsetof(Unknown_005d2af0, Field814) == 0x814, "814");
static_assert(sizeof(Unknown_005d2af0) == 0x820, "size");

#define g_005fa0c4 GP4_GLOBAL(float, 0x005fa0c4)
#define g_005fa0d0 GP4_GLOBAL(float, 0x005fa0d0)
#define g_005fa1b8 GP4_GLOBAL(float, 0x005fa1b8)
#define g_009ed5b8 GP4_GLOBAL(int32_t, 0x009ed5b8)
#define g_00b471c4 GP4_GLOBAL(int32_t, 0x00b471c4)

static uint32_t f32bits(float f) { return *reinterpret_cast<uint32_t*>(&f); }

// Rebuilds the label list on a 0x820-byte gadget: resolves the style's font through 0x005b9520 +
// FontManager::GetFont (0x005b9740), derives the row step at +0x7a4 from 0x005cc430 and the metrics
// at +0x7b0..+0x7cc, frees the old 0x5e4-element array at +0x798 (element dtor 0x005d27b0, array
// helpers 0x005dbbb0/0x00446a60), fetches the string table with 0x005bcd00(+0x7c4), then re-lays the
// embedded Class_005fa138 label at +0x1a8 via 0x005bd760, re-allocates the element array (eh vector
// ctor 0x005dbb2e with ctor 0x005c8c60/dtor 0x005c8c80) and fills each element through 0x005d2750.
// Finally updates the sprite list at +0x164 (0x005cd720 when +0x7a8, then 0x005cd2c0) and focuses
// element +0x78c via 0x005c8d10. SEH prologue/epilogue; callers read no registers.
// FUNCTION: GP4 0x005d2af0
void __fastcall GadgetText_UpdateLabel(Unknown_005d2af0* self, void* /*edx*/) {
    self->Flag7a9 = self->Flag818;
    int32_t name = gp4::thiscall_<0x005b9520, int32_t>((void*)0x00b36ab8, self->Field814);
    int32_t font = gp4::thiscall_<0x005b9740, int32_t>((void*)0x00b2ec28, name, 0x3f800000);
    GP4_FIELD(int32_t, self, 0x1a4) = font;
    float fh = gp4::thiscall_<0x005cc430, float>(reinterpret_cast<void*>(font));
    const gp4::x87::Ext p = gp4::x87::ext_f32(fh) * gp4::x87::ext_f32(self->Field7c0);
    self->Field7a4 = gp4::x87::narrow_f32(p);                                   // fst  [esi+0x7a4]
    self->Field7a4 = gp4::x87::narrow_f32(                                      // fstp [esi+0x7a4]
        gp4::x87::ext_i32(g_009ed5b8) * gp4::x87::ext_f32(g_005fa1b8) * p);
    gp4::stdcall_<0x0050a060, void>(font);
    GP4_FIELD(int32_t, self, 0x1a4) = 0;
    if (self->Items798 != 0) {
        int32_t off = 0;
        for (int32_t i = 0; i < self->Count7a0; i++) {
            gp4::Regs c = {};
            c.ecx = reinterpret_cast<uint32_t>(self->Items798) + off;
            gp4::call_regs(0x005d27b0, c);
            off += 0x5e4;
        }
        uint8_t* arr = self->Items798;
        if (arr != 0) {
            uint8_t* base = arr - 4;
            gp4::stdcall_<0x005dbbb0, void>(arr, 0x5e4,
                *reinterpret_cast<int32_t*>(base), reinterpret_cast<void*>(0x005c8c80));
            gp4::cdecl_<0x00446a60, void>(base);
        }
    }
    self->Items798 = 0;
    self->Field790 = 0;
    self->Count7a0 = 0;
    self->Table794 = 0;
    self->Table794 = gp4::thiscall_<0x005bcd00, int32_t>(
        reinterpret_cast<void*>(static_cast<uintptr_t>(g_00b471c4)), self->Field7c4);
    // Virtual slot 7 (0x005be0e0) of the embedded label at +0x1a8.
    {
        const uint32_t* vt = reinterpret_cast<const uint32_t*>(self->LabelVtable1a8);
        gp4::Regs c = {};
        c.ecx = reinterpret_cast<uint32_t>(&self->LabelVtable1a8);
        gp4::call_regs(vt[0x1c / 4], c);
    }
    int32_t tbl = self->Table794;
    if (tbl != 0 && *reinterpret_cast<int32_t*>(tbl + 0x18) != 0) {
        self->Field788 = *reinterpret_cast<int32_t*>(tbl + 0x24);
        int32_t count = (*reinterpret_cast<int32_t*>(tbl + 0x20)
                         - *reinterpret_cast<int32_t*>(tbl + 0x1c)) + 1;
        self->Count7a0 = count;
        const gp4::x87::Ext f790e =
            gp4::x87::ext_i32(count) * gp4::x87::ext_f32(self->Field7a4)
            + gp4::x87::ext_f32(self->Field7bc) + gp4::x87::ext_f32(self->Field7bc);
        self->Field790 = gp4::x87::narrow_f32(f790e);                           // fst  [esi+0x790]
        if (self->Flag818 == 0) {
            // fcomp [0x5fa0d0]; test ah,0x41; jne -> set when st0 strictly greater
            if ((gp4::x87::fcom(gp4::x87::ext_f32(self->Field7cc)
                        + gp4::x87::ext_f32(self->Field90) + gp4::x87::ext_f32(self->Field88) + f790e,
                        gp4::x87::ext_f32(g_005fa0d0)) & 0x4100u) == 0u) {
                self->Flag7a9 = 1;
            }
        } else {
            // fcomp [0x5fa0c4]; test ah,1; je -> clear when st0 strictly less (C0)
            if ((gp4::x87::fcom(gp4::x87::ext_f32(self->Field7cc)
                        + gp4::x87::ext_f32(self->Field88) - gp4::x87::ext_f32(self->Field790),
                        gp4::x87::ext_f32(g_005fa0c4)) & 0x0100u) != 0u) {
                self->Flag7a9 = 0;
            }
        }
        void* raw = gp4::cdecl_<0x00446a40, void*>(count * 0x5e4 + 4);
        uint8_t* arr = 0;
        if (raw != 0) {
            *reinterpret_cast<int32_t*>(raw) = count;
            arr = reinterpret_cast<uint8_t*>(raw) + 4;
            const uint32_t va[5] = {reinterpret_cast<uint32_t>(arr), 0x5e4u,
                static_cast<uint32_t>(count), 0x005c8c60u, 0x005c8c80u};
            gp4::Regs vc = {};
            gp4::call_regs_stdcall(0x005dbb2e, vc, va);
        }
        float y = gp4::x87::narrow_f32(
            (self->Flag7a9 != 0
                ? gp4::x87::ext_f32(self->Field88) - gp4::x87::ext_f32(self->Field790)
                : gp4::x87::ext_f32(self->Field90) + gp4::x87::ext_f32(self->Field88))
            + gp4::x87::ext_f32(self->Field7bc));
        self->Items798 = arr;
        const float xa = gp4::x87::narrow_f32(
            gp4::x87::ext_f32(self->Field84) + gp4::x87::ext_f32(self->Field7b8));
        const float xr = gp4::x87::narrow_f32(
            gp4::x87::ext_f32(self->Field8c)
            - (gp4::x87::ext_f32(self->Field7b8) + gp4::x87::ext_f32(self->Field7b8)));
        const int32_t* items = *reinterpret_cast<int32_t**>(tbl + 0x28);
        const int32_t first = *reinterpret_cast<int32_t*>(tbl + 0x1c);
        if (self->Count7a0 > 0) {
            const float step = self->Field7a4;
            int32_t off = 0;
            for (int32_t i = 0; i < self->Count7a0; i++) {
                gp4::Regs c = {};
                c.ecx = reinterpret_cast<uint32_t>(self->Items798) + off;
                const uint32_t a[9] = {
                    static_cast<uint32_t>(first + i), static_cast<uint32_t>(items[i]),
                    f32bits(xa), f32bits(y), f32bits(xr), f32bits(step),
                    self->Field78, static_cast<uint32_t>(self->Field814),
                    f32bits(self->Field7c0)};
                gp4::call_regs_stdcall(0x005d2750, c, a);
                y = gp4::x87::narrow_f32(gp4::x87::ext_f32(step) + gp4::x87::ext_f32(y));
                off += 0x5e4;
            }
        }
        // Clamp the selected index into the table range (stored back at +0x788).
        int32_t sel = self->Field788;
        if (sel < *reinterpret_cast<int32_t*>(tbl + 0x1c)) {
            sel = *reinterpret_cast<int32_t*>(tbl + 0x1c);
        } else if (sel > *reinterpret_cast<int32_t*>(tbl + 0x20)) {
            sel = *reinterpret_cast<int32_t*>(tbl + 0x20);
        }
        self->Field788 = sel;
        // 0x005bd760(ecx = label @+0x1a8, 17 stack args).
        const uint32_t a[17] = {
            0u, 0u, f32bits(xa),
            f32bits(gp4::x87::narrow_f32(gp4::x87::ext_f32(self->Field88)
                                         + gp4::x87::ext_f32(self->Field7bc))),
            f32bits(gp4::x87::narrow_f32(gp4::x87::ext_f32(self->Field8c)
                - gp4::x87::ext_f32(self->Field7b0)
                - (gp4::x87::ext_f32(self->Field7b8) + gp4::x87::ext_f32(self->Field7b8)))),
            f32bits(gp4::x87::narrow_f32(gp4::x87::ext_f32(self->Field90)
                - (gp4::x87::ext_f32(self->Field7bc) + gp4::x87::ext_f32(self->Field7bc)))),
            static_cast<uint32_t>(self->Field814), f32bits(self->Field7c0),
            static_cast<uint32_t>(items[sel]), self->Field7c, self->Field7c, self->Field7c,
            0x21u, 0u, 0u, 2u, 0u};
        gp4::Regs c = {};
        c.ecx = reinterpret_cast<uint32_t>(&self->LabelVtable1a8);
        gp4::call_regs_stdcall(0x005bd760, c, a);
    } else {
        const uint32_t a[17] = {
            0u, 0u,
            f32bits(gp4::x87::narrow_f32(gp4::x87::ext_f32(self->Field84)
                                         + gp4::x87::ext_f32(self->Field7b8))),
            f32bits(gp4::x87::narrow_f32(gp4::x87::ext_f32(self->Field88)
                                         + gp4::x87::ext_f32(self->Field7bc))),
            f32bits(gp4::x87::narrow_f32(gp4::x87::ext_f32(self->Field8c)
                - gp4::x87::ext_f32(self->Field7b0)
                - (gp4::x87::ext_f32(self->Field7b8) + gp4::x87::ext_f32(self->Field7b8)))),
            f32bits(gp4::x87::narrow_f32(gp4::x87::ext_f32(self->Field90)
                - (gp4::x87::ext_f32(self->Field7bc) + gp4::x87::ext_f32(self->Field7bc)))),
            static_cast<uint32_t>(self->Field814), f32bits(self->Field7c0),
            0u, self->Field7c, self->Field7c, self->Field7c, 0x21u, 0u, 0u, 2u, 0u};
        gp4::Regs c = {};
        c.ecx = reinterpret_cast<uint32_t>(&self->LabelVtable1a8);
        gp4::call_regs_stdcall(0x005bd760, c, a);
    }
    if (self->Flag7a8 != 0) {
        gp4::thiscall_<0x005cd720, int32_t>(&self->Sprite164);
    }
    const float mid = self->Flag7a9 != 0
        ? gp4::x87::narrow_f32(gp4::x87::ext_f32(self->Field88)
                               - gp4::x87::ext_f32(self->Field790))
        : gp4::x87::narrow_f32(gp4::x87::ext_f32(self->Field90)
                               + gp4::x87::ext_f32(self->Field88));
    {
        const uint32_t a[10] = {
            static_cast<uint32_t>(self->Field28), f32bits(self->Field84), f32bits(mid),
            f32bits(self->Field8c), f32bits(self->Field790), self->Field74, self->Field7f0,
            self->Field7f8, 1u, 1u};
        gp4::Regs c = {};
        c.ecx = reinterpret_cast<uint32_t>(&self->Sprite164);
        gp4::call_regs_stdcall(0x005cd2c0, c, a);
    }
    self->Flag7a8 = 1;
    if (self->Field78c >= self->Count7a0) {
        self->Field78c = self->Count7a0 - 1;
    }
    if (self->Field78c != -1) {
        uint8_t* elem = self->Items798 + self->Field78c * 0x5e4;
        gp4::thiscall_<0x005c8d10, int32_t>(elem, self->Field7c);
    }
}
GP4_IMPL(0x005d2af0, GadgetText_UpdateLabel, "thiscall(ptr[0x820]:{*bytes, 0x28:i32[0..3], 0x74:u32{=0,1}, 0x78:u32{=0,1,7}, 0x7c:i32{=0,1,3}, 0x84:f32{=0,10.5,-3.0,100.0}, 0x88:f32{=0,7.25,50.0}, 0x8c:f32{=1.0,20.0}, 0x90:f32{=1.0,30.0}, 0x164*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0x178:u32{=0,1,2}, 0x180:nptr[0x40]:bytes, 0x1a8:u32{=0x005fa138}, 0x29c:u32{=0}, 0x2a4:u32{=0}, 0x2e0:u32[0..3], 0x2e8:u32{=0,1,2,0x10000,0x10001}, 0x2f8:nptr[0x40]:{0*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0x14:i32[0..3], 0x1c:u32{=0}}, 0x2fc:nptr[0x40]:{0*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0x14:i32[0..3], 0x1c:u32{=0}}, 0x304:u8{=0,1}, 0x318:nptr[0x40]:{0x20:nptr[0x40]:{0x20:u32{=0}}}, 0x340:u8{=0,1}, 0x770:u32{=0}, 0x774:u32{=0}, 0x77c:u32{=0}, 0x78c:i32{=-1,0,0x7fffffff}, 0x798:nptr[0xbf4]+4:{0:u32{=2}, 4:u32{=0x005fa138}, 0xd4:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x13c:u32{=0}, 0x15c:nptr[0x1d90]:{0x18:nptr[0x40]:bytes, 0x24:ptr[0x40]:{0x1c:u32{=0x005cb680}}, 0x604:ptr[0x40]:{0x1c:u32{=0x005cb680}}, 0xbe4:ptr[0x40]:{0x1c:u32{=0x005cb680}}, 0x11c4:ptr[0x40]:{0x1c:u32{=0x005cb680}}, 0x17a4:ptr[0x40]:{0x1c:u32{=0x005cb680}}}, 0x160:u8{=0}, 0x174:u32{=0}, 0x178:nptr[0x40]:{0x10:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x14:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x18:nptr[0x40]:{0x10:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x14:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x18:u32{=0}}}, 0x5d0:u32{=0}, 0x5e8:u32{=0x005fa138}, 0x6b8:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x720:u32{=0}, 0x740:nptr[0x1d90]:{0x18:nptr[0x40]:bytes, 0x24:ptr[0x40]:{0x1c:u32{=0x005cb680}}, 0x604:ptr[0x40]:{0x1c:u32{=0x005cb680}}, 0xbe4:ptr[0x40]:{0x1c:u32{=0x005cb680}}, 0x11c4:ptr[0x40]:{0x1c:u32{=0x005cb680}}, 0x17a4:ptr[0x40]:{0x1c:u32{=0x005cb680}}}, 0x744:u8{=0}, 0x758:u32{=0}, 0x75c:nptr[0x40]:{0x10:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x14:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x18:nptr[0x40]:{0x10:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x14:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x18:u32{=0}}}, 0xbb4:u32{=0}}, 0x7a0:i32{=0,2}, 0x7a4:f32{=0,1.0,4.0}, 0x7a8:u8{=0,1}, 0x7a9:u8{=0,1}, 0x7b0:f32{=0,2.0,5.0}, 0x7b8:f32{=0,1.0,4.0}, 0x7bc:f32{=0,0.5,8.0}, 0x7c0:f32{=0.25,1.0,4.0}, 0x7c4:i32{=0,1,2,3}, 0x7cc:f32{=0,-40.0,4.0,20.0}, 0x7f0:i32{=0}, 0x7f8:i32{=0,1,2}, 0x18c:u32{=0}, 0x814:i32{=1,2}, 0x818:u8{=0,1}}) -> void; globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808; comfail=off; gfields={0x00b471c4:ptr[0x20]:{0x10*4/4:nptr[0x40]:{0x18:u32{=0,1}, 0x1c:i32{=0}, 0x20:i32{=-1,0,1,2}, 0x24:i32{=-1,0,3}, 0x28:ptr[0x40]:{0*4/4:u32{=0}}}}, 0x009ed5b8:i32{=480,600}, 0x00b2e5b4:u32{=0}, 0x00b2e7c0:ptr[0x1700]+0x80:bytes, 0x009ed5bc:i32{=480,600}}")
