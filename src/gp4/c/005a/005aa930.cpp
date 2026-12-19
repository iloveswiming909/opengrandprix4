#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Object_005aa930 {
    uint8_t Unknown00[0x1c];
    uint32_t* Sound1c;               // sound object with the real vtable 0x005f9eb8
    uint8_t Unknown20[0xc];
    float Pos2c;
    float Pos30;
    float Pos34;
    uint8_t Unknown38[0x1c];
    uint16_t Id54;
    uint8_t Flag56;
    uint8_t Unknown57[0x19];
    uint16_t Id70;
    uint8_t Unknown72[0x1a];
    int8_t Mode8c;
};
#pragma pack(pop)

#define DAT_005f0420 GP4_GLOBAL(const float, 0x005f0420)
#define DAT_005f0a40 GP4_GLOBAL(const float, 0x005f0a40)
#define DAT_005f0e8c GP4_GLOBAL(const float, 0x005f0e8c)
#define DAT_005f9bec GP4_GLOBAL(const float, 0x005f9bec)

static uint32_t f32bits(float f) { return *reinterpret_cast<uint32_t*>(&f); }

// Positions a sound voice: when the byte at +0x8c is -1 the three argument floats are stored at
// +0x2c/+0x30/+0x34; otherwise it asks the sound object at +0x1c (vtable methods +0x120, +0x124,
// +0x104, +0x10c fill the locals) for transform data, rebuilds the direction into a heading
// (atan-style chains with the scales at 0x005f0420/0x005f9bec/0x005f0a40/0x005f0e8c and the
// sin/cos/sqrt/atan2 helpers 0x005a79f0-0x005a7a30), and leaves the rotated point in the caller's
// argument slots. When the byte at +0x56 is 1 the point is forwarded to the sound object's slot
// +0x94 (id from +0x54 when +0x70 is 0xffff) or +0x44 (id from +0x70); otherwise eax = 0. Callers
// read edx, which is the argument dword (fast path) or whatever the last virtual call left.
// FUNCTION: GP4 0x005aa930
void __cdecl SoundVoice_SetPosition3D(gp4::Regs* r, float arg0, float arg1, float arg2) {
    using namespace gp4::x87;
    Object_005aa930* self = reinterpret_cast<Object_005aa930*>(r->ecx);
    uint32_t* sound = self->Sound1c;
    const uint32_t* vt = reinterpret_cast<const uint32_t*>(*sound);
    uint32_t o0, o1, o2;
    uint32_t edx_tail;
    uint32_t eax_sel;
    if (self->Mode8c == -1) {
        self->Pos2c = arg0;
        self->Pos30 = arg1;
        self->Pos34 = arg2;
        o0 = f32bits(arg0);
        o1 = f32bits(arg1);
        o2 = f32bits(arg2);
        edx_tail = o2;
        eax_sel = o0;
    } else {
        float v14, v18, v1c;                                    // outs of the +0x120 method
        float v8, v20, v38, v3c, v40, v44;                      // outs of the +0x124 method
        float v24, v28, v2c, v34, v48, v4c, v50, v54, vc;       // outs of +0x10c/+0x104
        gp4::Regs c = *r;
        c.ecx = reinterpret_cast<uint32_t>(sound);
        c.esi = reinterpret_cast<uint32_t>(self);
        c.edx = reinterpret_cast<uint32_t>(vt);
        c.eax = (r->eax & 0xffffff00u) | static_cast<uint8_t>(self->Mode8c);
        c.edi = reinterpret_cast<uint32_t>(&v14);
        {
            const uint32_t a[4] = {c.eax, reinterpret_cast<uint32_t>(&v14),
                                   reinterpret_cast<uint32_t>(&v18), reinterpret_cast<uint32_t>(&v1c)};
            gp4::call_regs_stdcall(vt[0x120 / 4], c, a);
        }
        uint32_t barg =
            (reinterpret_cast<uint32_t>(&v20) & 0xffffff00u) | static_cast<uint8_t>(self->Mode8c);
        c.ecx = reinterpret_cast<uint32_t>(sound);
        c.eax = reinterpret_cast<uint32_t>(vt);
        c.edx = barg;
        {
            const uint32_t a[7] = {barg, reinterpret_cast<uint32_t>(&v20),
                                   reinterpret_cast<uint32_t>(&v44), reinterpret_cast<uint32_t>(&v8),
                                   reinterpret_cast<uint32_t>(&v40), reinterpret_cast<uint32_t>(&v3c),
                                   reinterpret_cast<uint32_t>(&v38)};
            gp4::call_regs_stdcall(vt[0x124 / 4], c, a);
        }
        c.ecx = reinterpret_cast<uint32_t>(sound);
        c.eax = reinterpret_cast<uint32_t>(vt);
        c.edx = reinterpret_cast<uint32_t>(&v28);
        {
            const uint32_t a[3] = {reinterpret_cast<uint32_t>(&v28),
                                   reinterpret_cast<uint32_t>(&v34), reinterpret_cast<uint32_t>(&v2c)};
            gp4::call_regs_stdcall(vt[0x104 / 4], c, a);
        }
        c.ecx = reinterpret_cast<uint32_t>(sound);
        c.eax = reinterpret_cast<uint32_t>(vt);
        c.edx = reinterpret_cast<uint32_t>(&v24);
        {
            const uint32_t a[6] = {reinterpret_cast<uint32_t>(&v24), reinterpret_cast<uint32_t>(&v54),
                                   reinterpret_cast<uint32_t>(&vc), reinterpret_cast<uint32_t>(&v50),
                                   reinterpret_cast<uint32_t>(&v4c), reinterpret_cast<uint32_t>(&v48)};
            gp4::call_regs_stdcall(vt[0x10c / 4], c, a);
        }
        // The +0x10c callee (0x005a93c0) returns its arg4 out-pointer in edx. In the original
        // that pointer is a private frame slot: esp-at-entry - 0xc (the lea chain pushes
        // [esp+0x58] while esp = entry - 0x54). The harness anchors this reconstruction's r at
        // the original's entry esp (arg0..arg2 overlay its argument slots), so the value is
        // &r - 0xc. Reproduce it directly instead of leaking our own local's address (&v4c).
        edx_tail = reinterpret_cast<uint32_t>(&r) - 0xc;
        eax_sel = c.eax;

        const Ext d0 = ext_f32(v14) - ext_f32(arg0);
        const float d0f = narrow_f32(d0);
        const Ext d1 = ext_f32(v18) - ext_f32(arg1);
        const float d1f = narrow_f32(d1);
        const Ext d2 = ext_f32(v1c) - ext_f32(arg2);
        const float d2f = narrow_f32(d2);
        // fst keeps d2 on the stack, so its product uses the stored f32; d0's product reloads its f32.
        const Ext sum = d2 * ext_f32(d2f) + ext_f32(d0f) * ext_f32(d0f);
        const float len = static_cast<float>(gp4::cdecl_<0x005a7a30, double>(narrow_f32(sum)));

        float e = 0.0f;
        if ((fcom(ext_f32(v8), ext_f32(DAT_005f0420)) & 0x4400) != 0x4000) {
            const Ext q = ext_f32(v20) / ext_f32(v8);
            e = narrow_f32(ext(gp4::cdecl_<0x005a7a20, double>(narrow_f32(q))) *
                           ext_f32(DAT_005f9bec));
        }
        if ((fcom(ext_f32(v8), ext_f32(DAT_005f0420)) & 0x0500) == 0x0100) {
            e = narrow_f32(ext_f32(e) + ext_f32(DAT_005f0a40));
        }

        Ext a;
        if ((fcom(ext_f32(d2f), ext_f32(DAT_005f0420)) & 0x4400) != 0x4000) {
            const Ext q = ext_f32(d0f) / ext_f32(d2f);
            a = ext(gp4::cdecl_<0x005a7a20, double>(narrow_f32(q))) * ext_f32(DAT_005f9bec);
        } else {
            a = ext_f32(DAT_005f0420);
        }
        if ((fcom(ext_f32(d2f), ext_f32(DAT_005f0420)) & 0x0500) == 0x0100) {
            a = a + ext_f32(DAT_005f0a40);
        }
        a = a - ext_f32(e);
        const float af = narrow_f32(a);

        Ext b;
        if ((fcom(ext_f32(vc), ext_f32(DAT_005f0420)) & 0x4400) != 0x4000) {
            const Ext q = ext_f32(v24) / ext_f32(vc);
            b = ext(gp4::cdecl_<0x005a7a20, double>(narrow_f32(q))) * ext_f32(DAT_005f9bec);
            if ((fcom(ext_f32(vc), ext_f32(DAT_005f0420)) & 0x0500) == 0x0100) {
                b = b - ext_f32(DAT_005f0a40);
            }
        } else {
            b = ext_f32(DAT_005f0420);
        }
        b = b + ext_f32(af) + ext_f32(DAT_005f0a40);
        const float h = narrow_f32(b * ext_f32(DAT_005f0e8c));

        const double s = gp4::cdecl_<0x005a79f0, double>(h);
        const float o0f = narrow_f32(ext(s) * ext_f32(len) + ext_f32(v28));
        const double co = gp4::cdecl_<0x005a7a00, double>(h);
        const float o2f = narrow_f32(ext(co) * ext_f32(len) + ext_f32(v2c));
        const float o1f = narrow_f32(ext_f32(d1f) + ext_f32(v34));

        o0 = f32bits(o0f);
        o1 = f32bits(o1f);
        o2 = f32bits(o2f);
        arg0 = o0f;   // the original stores the point into the caller's argument slots
        arg1 = o1f;
        arg2 = o2f;
    }

    if (self->Flag56 != 1) {
        r->eax = 0;
        r->edx = edx_tail;
        return;
    }
    gp4::Regs t = *r;
    t.ecx = reinterpret_cast<uint32_t>(sound);
    t.esi = reinterpret_cast<uint32_t>(self);
    if (self->Id70 == 0xffff) {
        const uint32_t id = (o0 & 0xffff0000u) | self->Id54;
        t.eax = reinterpret_cast<uint32_t>(vt);
        t.edx = id;
        const uint32_t a[4] = {id, o0, o1, o2};
        gp4::call_regs_stdcall(vt[0x94 / 4], t, a);
    } else {
        const uint32_t sel = (eax_sel & 0xffff0000u) | self->Id70;
        t.edx = reinterpret_cast<uint32_t>(vt);
        t.eax = sel;
        t.esi = o0;
        const uint32_t a[4] = {sel, o0, o1, o2};
        gp4::call_regs_stdcall(vt[0x44 / 4], t, a);
    }
    r->eax = t.eax;
    r->ecx = t.ecx;
    r->edx = t.edx;
}
GP4_IMPL(0x005aa930, SoundVoice_SetPosition3D,
         "regs(ecx:ptr[0x100]:{0x1c:ptr[0x2a0]:{0:u32{=0x005f9eb8}, 0x130*24/4:f32, "
         "0x25c:ptr[0x80]:{0*32/4:nptr[16]:com=IDirectSoundBuffer}, "
         "0x260:ptr[0x80]:{0*32/4:nptr[16]:com=IDirectSound3DBuffer}}, 0x2c:f32, 0x30:f32, "
         "0x34:f32, 0x54:u16[0..31], 0x56:u8{=0,1}, 0x70:u16{=0,1,2,3,0xffff}, "
         "0x8c:i8{=-1,0,-2,-3}}, eax:u32, arg0:f32, arg1:f32, arg2:f32) -> (eax, edx); pop=12")
