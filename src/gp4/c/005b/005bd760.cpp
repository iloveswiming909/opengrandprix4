#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/Class_005fa138.h>

#define g_00b47630 GP4_GLOBAL(int32_t, 0x00b47630)
#define g_00b47664 GP4_GLOBAL(uint32_t, 0x00b47664)
#define g_00b47668 GP4_GLOBAL(uint32_t, 0x00b47668)
#define g_00b4766c GP4_GLOBAL(float, 0x00b4766c)

static uint32_t f32bits(float f) { return *reinterpret_cast<uint32_t*>(&f); }

// Vtable-slot routine of Class_005fa138 (a 17-argument thiscall, ret 0x44): stores its arguments
// into the gadget's fields (+0x2c, +0x28, +0x54..+0x70, +0x180, +0x188, +0x144, +0x17c, +0x178,
// +0x1a0=0), runs virtual slot 12 (0x005be880) on itself, resolves the text node (0x005b8f60 on
// the list 0x00b36ac0, or 0x005b8ec0 when arg13 supplies a position pair), looks up the two style
// keys on 0x00b36ab8 (arg6 at +0x188 and the global 0x00b47630) and re-lays the gadget out with
// 0x005be970. Optionally calls 0x005be2f0 on the linked gadget at +0x5c8 and, gated on the byte at
// +0x15c and the flag at +0x5d4, builds the two 0x40-byte sprites at +0x150/+0x154 (allocator
// 0x00446a40, constructor 0x005cd290, setup 0x005cd2c0 with the scale from 0x005be2c0).
// Returns the 0x005be970 result in eax; ecx holds the SEH chain head saved by the prologue
// (gp4::seh_head()) and edx the last callee's leftover (0x005be970's i64 high dword, 0x005be2f0's
// or the second 0x005cd2c0's depending on the path).
// FUNCTION: GP4 0x005bd760
void __cdecl FUN_005bd760(gp4::Regs* r,
    int32_t a0, int32_t a1, int32_t a2, int32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7,
    int32_t a8, int32_t a9, int32_t a10, int32_t a11, int32_t a12, int32_t a13, int32_t a14,
    int32_t a15, int32_t a16)
{
    const uint32_t seh = gp4::seh_head();
    Class_005fa138* self = reinterpret_cast<Class_005fa138*>(r->ecx);
    GP4_FIELD(int32_t, self, 0x2c) = a0;
    self->field_54[5] = static_cast<uint32_t>(a3);          // +0x68
    self->field_54[4] = static_cast<uint32_t>(a2);          // +0x64
    self->field_54[6] = static_cast<uint32_t>(a4);          // +0x6c
    self->field_54[0] = static_cast<uint32_t>(a9);          // +0x54
    self->field_54[7] = static_cast<uint32_t>(a5);          // +0x70
    self->field_54[1] = static_cast<uint32_t>(a10);         // +0x58
    self->field_180 = static_cast<uint32_t>(a7);
    self->field_54[3] = static_cast<uint32_t>(a11);         // +0x60
    self->field_188 = static_cast<uint32_t>(a6);
    self->field_1a0 = 0;
    self->field_28 = a1;
    // call [vtable + 0x30]: slot 12 (0x005be880) of vtable 0x005fa138.
    {
        const uint32_t* vt = reinterpret_cast<const uint32_t*>(self->vtable);
        gp4::Regs c0 = *r;
        c0.ecx = reinterpret_cast<uint32_t>(self);
        gp4::call_regs(vt[0x30 / 4], c0);
    }
    self->field_17c = a12;
    GP4_FIELD(int32_t, self, 0x144) = a13;
    self->field_178 = a8;
    if (self->field_5cc == 0) {
        self->field_140 = 0;
    }
    int32_t text;
    if (a13 == 0) {
        text = gp4::thiscall_<0x005b8f60, int32_t>((void*)0x00b36ac0, a8);
    } else {
        text = gp4::thiscall_<0x005b8ec0, int32_t>((void*)0x00b36ac0,
            reinterpret_cast<void*>(static_cast<uintptr_t>(a13)), a15,
            reinterpret_cast<void*>(static_cast<uintptr_t>(a16)));
    }
    if (a14 != 0) {
        text = a14;
    }
    const int32_t first = gp4::thiscall_<0x005b9520, int32_t>((void*)0x00b36ab8,
        static_cast<int32_t>(self->field_188));
    const int32_t second = gp4::thiscall_<0x005b9520, int32_t>((void*)0x00b36ab8, g_00b47630);
    gp4::Regs c = *r;
    c.ecx = reinterpret_cast<uint32_t>(self);
    {
        const uint32_t a[13] = {
            static_cast<uint32_t>(a1), static_cast<uint32_t>(a2), static_cast<uint32_t>(a3),
            static_cast<uint32_t>(a4), static_cast<uint32_t>(a5), static_cast<uint32_t>(first),
            static_cast<uint32_t>(a7), static_cast<uint32_t>(text), static_cast<uint32_t>(a9),
            static_cast<uint32_t>(a10), static_cast<uint32_t>(a12),
            static_cast<uint32_t>(self->field_140), static_cast<uint32_t>(second)};
        gp4::call_regs_stdcall(0x005be970, c, a);
    }
    const int32_t layout = static_cast<int32_t>(c.eax);
    uint32_t edxOut = c.edx;
    if (self->field_5c8 != 0) {
        gp4::Regs c2 = *r;
        c2.ecx = reinterpret_cast<uint32_t>(self->field_5c8);
        const uint32_t a[2] = {static_cast<uint32_t>(layout),
            static_cast<uint32_t>(self->field_5c4)};
        gp4::call_regs_stdcall(0x005be2f0, c2, a);
        edxOut = c2.edx;
    }
    if (self->field_15c != 0 && self->field_5d4 != 0) {
        void* mem = gp4::cdecl_<0x00446a40, void*>(0x40);
        void* sprite = 0;
        if (mem != 0) {
            sprite = gp4::thiscall_<0x005cd290, void*>(mem);
        }
        self->field_150 = sprite;
        const float scale = gp4::thiscall_<0x005be2c0, float>(self);
        {
            gp4::Regs c3 = *r;
            c3.ecx = reinterpret_cast<uint32_t>(sprite);
            const uint32_t a[10] = {0u, self->field_54[4], self->field_54[5], 0x3b449ba6u,
                f32bits(scale), 0xaaffffffu, 0u, 0u, 1u, 1u};
            gp4::call_regs_stdcall(0x005cd2c0, c3, a);
        }
        mem = gp4::cdecl_<0x00446a40, void*>(0x40);
        sprite = 0;
        if (mem != 0) {
            sprite = gp4::thiscall_<0x005cd290, void*>(mem);
        }
        self->field_154 = sprite;
        const float x = g_00b4766c + self->field_84;
        {
            gp4::Regs c4 = *r;
            c4.ecx = reinterpret_cast<uint32_t>(sprite);
            const uint32_t a[10] = {0u, f32bits(x), f32bits(self->field_88),
                f32bits(self->field_8c), f32bits(self->field_90), self->field_54[3], g_00b47664,
                g_00b47668, 1u, 1u};
            gp4::call_regs_stdcall(0x005cd2c0, c4, a);
            edxOut = c4.edx;
        }
    }
    r->eax = static_cast<uint32_t>(layout);
    r->ecx = seh;
    r->edx = edxOut;
}
#define S_ "ptr[0x5e0]:{*bytes, 0:u32{=0x005fa138}, 0x9a:u8{=0,1}, 0x48:u32{=0,2,10}, 0x4c:u32{=0,2,10}, 0xa0:u32{=0}, 0xa4:u32{=0}, 0xc8:u32{=0}, 0x84:f32{=0,10.5,-3.0,100.0}, 0x88:f32{=0,7.25,50.0}, 0x8c:f32{=1.0,20.0}, 0x90:f32{=1.0,30.0}, 0xf4:nptr[16]:com=IDirect3DVertexBuffer8, 0xfc:u32{=0}, 0x138:ptr[0x21490]:{0x21480:f32{=1.0,2.0}}, 0x140:u32{=0,1,2,0x10000,0x10001}, 0x15c:u8{=0,1}, 0x164:f32, 0x184:f32{=1.0,0.5}, 0x18c:i32{=1}, 0x190:i32[0..3], 0x194:i32[0..3], 0x198:u8{=0,1}, 0x1bc:f32, 0x5c8:nptr[0x100]:bytes, 0x5cc:u32{=0,0,1}, 0x5d4:u32{=0,1}}"
GP4_IMPL(0x005bd760, FUN_005bd760, "regs(ecx:" S_ ", arg0:i32{=0}, arg1:i32[0..3], arg2:f32{=0,10.5}, arg3:f32{=0,7.25}, arg4:f32{=1.0,20.0}, arg5:f32{=1.0,30.0}, arg6:i32{=1,2}, arg7:f32{=0.25,1.0,4.0}, arg8:i32[0..3], arg9:i32{=0,1}, arg10:i32, arg11:i32, arg12:i32{=9}, arg13:nptr[8]:f32[-1000..1000], arg14:nptr[32]:layout=fonttext_00b2ec28, arg15:i32, arg16:nptr[0x14]:{*bytes, 0:u8{=0,0x61}, 0x10:u32{=0}}) -> (eax, ecx, edx); pop=68; globals=layout=fontmgr_00b2ec28+fontstyles_00b36ab8+d3ddev_00b2e808; comfail=off; gfields={0x00b47664:u32{=0}, 0x00b47668:u32{=0,7}, 0x00b4766c:f32{=0,2.5}, 0x00b47630:i32{=1,2}, 0x00b36b0c*4/4:u32{=0}, 0x009ed5d0:ptr[16]:u8{=0}, 0x009ed5b8:i32{=480,600}}")
