#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa7d4.h>

// Slot 19 of vtable 0x005fa7d4: toggles the drop-down list. Open (+0xe0 == 1): commit the chosen item
// (+0x78c) to the label at +0x1a8 and notify, then close. Closed: open it and lay the items out again.
// FUNCTION: GP4 0x005d35c0
int32_t __fastcall FUN_005d35c0(Class_005fa7d4* self, void* /*edx*/, int32_t /*unused*/) {
    using namespace gp4::x87;
    int32_t& sel = GP4_FIELD(int32_t, self, 0x788);
    if (GP4_FIELD(uint8_t, self, 0xe0) == 1) {
        GP4_FIELD(uint8_t, self, 0xe0) = 0;
        const int32_t chosen = GP4_FIELD(int32_t, self, 0x78c);
        if (chosen != -1) {
            void* label = &self->member_1a8;
            sel = chosen;
            (*reinterpret_cast<void(__fastcall***)(void*)>(label))[0x1c / 4](label);
            const uint32_t c7c = self->field_74[2];
            uint8_t* tbl = GP4_FIELD(uint8_t*, self, 0x794);
            const float h = narrow_f32(ext_f32(self->field_90)
                - (ext_f32(GP4_FIELD(float, self, 0x7bc)) + ext_f32(GP4_FIELD(float, self, 0x7bc))));
            const float w = narrow_f32(ext_f32(self->field_8c) - ext_f32(GP4_FIELD(float, self, 0x7b0))
                - (ext_f32(GP4_FIELD(float, self, 0x7b8)) + ext_f32(GP4_FIELD(float, self, 0x7b8))));
            const float y = narrow_f32(ext_f32(self->field_88) + ext_f32(GP4_FIELD(float, self, 0x7bc)));
            const float x = narrow_f32(ext_f32(self->field_84) + ext_f32(GP4_FIELD(float, self, 0x7b8)));
            gp4::thiscall_<0x005bd760, int32_t>(label, 0, 0, x, y, w, h, GP4_GLOBAL(int32_t, 0x00b47630),
                GP4_FIELD(uint32_t, self, 0x7c0), (*reinterpret_cast<int32_t**>(tbl + 0x28))[sel],
                c7c, c7c, c7c, 0x21, 0, 0, 2, 0);
            (*reinterpret_cast<void(__fastcall***)(void*, void*, int32_t, int32_t)>(label))[0x38 / 4](
                label, nullptr, GP4_GLOBAL(int32_t, 0x00b47630), 0);
            GP4_ARRAY(uint8_t, 0x00b304d4)[self->field_7c4] = 1;
            GP4_ARRAY(int32_t, 0x00b2f494)[self->field_7c4] = self->field_28;
            gp4::thiscall_<0x005bb230, int32_t>((void*)0x00b36aa0,
                *reinterpret_cast<int32_t*>(GP4_FIELD(uint8_t*, self, 0x794) + 8));
            void* list = GP4_FIELD(void*, self, 0x794);
            (*reinterpret_cast<void(__fastcall***)(void*, void*, int32_t, int32_t, int32_t)>(list))[0x18 / 4](
                list, nullptr, sel, 1, 1);
            gp4::thiscall_<0x005bb130, void>((void*)0x00b348f8, self->field_7c4, 0);
            gp4::thiscall_<0x005b7bf0, int32_t>((void*)0x00b2ea18, 8, self->field_28, &sel, 0, 0);
        }
        GP4_GLOBAL(int32_t, 0x00b47654) = 0;
        void* child = self->field_d0[0];
        if (child != 0) {
            gp4::thiscall_<0x005d1fa0, void>(child, 0, 1);
        }
        // 0x005c1d60 on the gadget's screen (+0x2c)
        gp4::thiscall_<0x005c1d60, int32_t>(
            GP4_ARRAY(void*, 0x00b35afc)[GP4_FIELD(int32_t, self, 0x2c)]);
        return 1;
    }
    gp4::thiscall_<0x005b7bf0, int32_t>((void*)0x00b2ea18, 0xf, self->field_28, 0, 0, 0);
    const int32_t index = sel;
    GP4_FIELD(int32_t, self, 0x78c) = index;
    gp4::thiscall_<0x005c8d10, int32_t>(GP4_FIELD(uint8_t*, self, 0x798) + index * 0x5e4, self->field_74[2]);
    gp4::thiscall_<0x005d27c0, int32_t>(
        GP4_FIELD(uint8_t*, self, 0x798) + GP4_FIELD(int32_t, self, 0x78c) * 0x5e4,
        GP4_GLOBAL(int32_t, 0x00b47630));
    GP4_GLOBAL(int32_t, 0x00b47654) = self->field_28;
    GP4_FIELD(uint8_t, self, 0xe0) = 1;
    gp4::thiscall_<0x005d2af0, void>(self);  // GadgetText_UpdateLabel
    {
        const float top = narrow_f32(
            (GP4_FIELD(uint8_t, self, 0x7a9) != 0
                 ? ext_f32(self->field_88) - ext_f32(GP4_FIELD(float, self, 0x790))
                 : ext_f32(self->field_90) + ext_f32(self->field_88))
            + ext_f32(GP4_FIELD(float, self, 0x7cc)));
        const float left = narrow_f32(ext_f32(GP4_FIELD(float, self, 0x7c8)) + ext_f32(self->field_84));
        gp4::thiscall_<0x005cd400, int32_t>(&self->member_164, left, top);
    }
    float y = narrow_f32(
        (GP4_FIELD(uint8_t, self, 0x7a9) != 0
             ? ext_f32(self->field_88) - ext_f32(GP4_FIELD(float, self, 0x790))
                   + ext_f32(GP4_FIELD(float, self, 0x7bc))
             : ext_f32(self->field_90) + ext_f32(GP4_FIELD(float, self, 0x7bc)) + ext_f32(self->field_88))
        + ext_f32(GP4_FIELD(float, self, 0x7cc)));
    const int32_t count = GP4_FIELD(int32_t, self, 0x7a0);
    const float step = narrow_f32(
        (ext_f32(GP4_FIELD(float, self, 0x790))
         - (ext_f32(GP4_FIELD(float, self, 0x7bc)) + ext_f32(GP4_FIELD(float, self, 0x7bc))))
        / ext_i32(count));
    if (count > 0) {
        int32_t i = 0;
        do {
            const float x = narrow_f32(ext_f32(GP4_FIELD(float, self, 0x7b8))
                + ext_f32(GP4_FIELD(float, self, 0x7c8)) + ext_f32(self->field_84));
            gp4::thiscall_<0x005d27d0, void>(GP4_FIELD(uint8_t*, self, 0x798) + i * 0x5e4, x, y);
            y = narrow_f32(ext_f32(step) + ext_f32(y));
            i++;
        } while (i < GP4_FIELD(int32_t, self, 0x7a0));
    }
    return 1;
}
GP4_IMPL(0x005d35c0, FUN_005d35c0, "thiscall(ptr[0x820]:{*bytes, 0x28:i32[0..3], 0x2c:u32{=0,1}, 0x74:u32{=0,1}, 0x78:u32{=0,1,7}, 0x7c:i32{=0,1,3}, 0x84:f32{=0,10.5,-3.0,100.0}, 0x88:f32{=0,7.25,50.0}, 0x8c:f32{=1.0,20.0}, 0x90:f32{=1.0,30.0}, 0xd0:nptr[0x40]:{0xc:nptr[0x100]:{0x8:u32{=0}, 0x10:u32{=0x10,0x11,0x12,0x13,0x16}, 0x1c:u32{=0,1}, 0x79:u8{=0,1}}}, 0xe0:u8{=0,1}, 0x164*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0x178:u32{=0,1,2}, 0x180:nptr[0x40]:bytes, 0x1a8:u32{=0x005fa138}, 0x29c:u32{=0}, 0x2a4:u32{=0}, 0x2e0:u32[0..3], 0x2e8:u32{=0,1,2,0x10000,0x10001}, 0x2f8:nptr[0x40]:{0*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0x14:i32[0..3], 0x1c:u32{=0}}, 0x2fc:nptr[0x40]:{0*4/4:nptr[16]:com=IDirect3DVertexBuffer8, 0x14:i32[0..3], 0x1c:u32{=0}}, 0x304:u8{=0,1}, 0x318:nptr[0x40]:{0x20:nptr[0x40]:{0x20:u32{=0}}}, 0x340:u8{=0,1}, 0x770:u32{=0}, 0x774:u32{=0}, 0x77c:u32{=0}, 0x788:i32{=0,1}, 0x78c:i32{=-1,0,1}, 0x794:ptr[0x40]:{0:ptr[0x40]:{0x18:u32{=0x005a8350}}, 8:i32[1..0x38], 0x28:ptr[0x40]:{0*4/4:u32{=0}}}, 0x798:ptr[0xbf4]+4:{0:u32{=2}, 4:u32{=0x005fa138}, 0xd4:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x13c:u32{=0}, 0x15c:nptr[0x1d90]:{0x18:nptr[0x40]:bytes, 0x24:ptr[0x40]:{0x1c:u32{=0x005cb680}}, 0x604:ptr[0x40]:{0x1c:u32{=0x005cb680}}, 0xbe4:ptr[0x40]:{0x1c:u32{=0x005cb680}}, 0x11c4:ptr[0x40]:{0x1c:u32{=0x005cb680}}, 0x17a4:ptr[0x40]:{0x1c:u32{=0x005cb680}}}, 0x160:u8{=0}, 0x174:u32{=0}, 0x178:nptr[0x40]:{0x10:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x14:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x18:nptr[0x40]:{0x10:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x14:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x18:u32{=0}}}, 0x5d0:u32{=0}, 0x5e8:u32{=0x005fa138}, 0x6b8:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x720:u32{=0}, 0x740:nptr[0x1d90]:{0x18:nptr[0x40]:bytes, 0x24:ptr[0x40]:{0x1c:u32{=0x005cb680}}, 0x604:ptr[0x40]:{0x1c:u32{=0x005cb680}}, 0xbe4:ptr[0x40]:{0x1c:u32{=0x005cb680}}, 0x11c4:ptr[0x40]:{0x1c:u32{=0x005cb680}}, 0x17a4:ptr[0x40]:{0x1c:u32{=0x005cb680}}}, 0x744:u8{=0}, 0x758:u32{=0}, 0x75c:nptr[0x40]:{0x10:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x14:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x18:nptr[0x40]:{0x10:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x14:nptr[0x20]:{0xc:nptr[0x180]+4:{0:u32[0..3]}}, 0x18:u32{=0}}}, 0xbb4:u32{=0}}, 0x7a0:i32{=0,2}, 0x7a4:f32{=0,1.0,4.0}, 0x7a8:u8{=0,1}, 0x7a9:u8{=0,1}, 0x7b0:f32{=0,2.0,5.0}, 0x7b8:f32{=0,1.0,4.0}, 0x7bc:f32{=0,0.5,8.0}, 0x7c0:f32{=0.25,1.0,4.0}, 0x7c4:i32{=0,1,2,3}, 0x7c8:f32{=0,3.0,-5.5}, 0x7cc:f32{=0,-40.0,4.0,20.0}, 0x7f0:i32{=0}, 0x7f8:i32{=0,1,2}, 0x18c:u32{=0}, 0x814:i32{=1,2}, 0x818:u8{=0,1}}, i32) -> i32; globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808; comfail=off; gfields={0x00b4763c:u32{=0}, 0x00b35afc*2/4:ptr[0x40]:bytes, 0x00b47630:i32{=1,2}, 0x00b36b0c*4/4:u32{=0}, 0x009ed5d0:ptr[16]:u8{=0}, 0x00b47664:u32{=0}, 0x00b47668:u32{=0,7}, 0x00b4766c:f32{=0,2.5}, 0x00b471c4:ptr[0x20]:{0x10*4/4:nptr[0x40]:{0x18:u32{=0,1}, 0x1c:i32{=0}, 0x20:i32{=-1,0,1,2}, 0x24:i32{=-1,0,3}, 0x28:ptr[0x40]:{0*4/4:u32{=0}}}}, 0x009ed5b8:i32{=480,600}, 0x00b2e5b4:u32{=0}, 0x00b2e7c0:ptr[0x1700]+0x80:bytes, 0x009ed5bc:i32{=480,600}}")
