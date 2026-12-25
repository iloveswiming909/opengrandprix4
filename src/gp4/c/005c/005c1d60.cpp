#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_00b4763c GP4_GLOBAL(uint32_t, 0x00b4763c)
#define DAT_00b4764c GP4_GLOBAL(uint32_t, 0x00b4764c)
#define DAT_00b47654 GP4_GLOBAL(uint32_t, 0x00b47654)
#define DAT_00b35afc GP4_ARRAY(uint32_t, 0x00b35afc)
#define DAT_00b3d52c GP4_ARRAY(uint32_t, 0x00b3d52c)

union FloatBits_005c1d60 {
    uint32_t u;
    float f;
};

// FUNCTION: GP4 0x005c1d60
void __cdecl FUN_005c1d60(gp4::Regs* r) {
    const uint32_t self = r->ecx;
    uint32_t a = DAT_00b4763c;
    uint32_t c = self;
    uint32_t d = r->edx;
    uint32_t ebx = r->ebx & 0xffffff00u;
    uint32_t edi = *reinterpret_cast<uint32_t*>(self);

    if (a == 0) {
        r->eax = a;
        r->ecx = c;
        r->edx = d;
        return;
    }

    FloatBits_005c1d60 x;
    FloatBits_005c1d60 y;
    c = *reinterpret_cast<uint32_t*>(a + 0x4c);
    x.u = c;
    d = *reinterpret_cast<uint32_t*>(a + 0x50);
    y.u = d;
    a = *reinterpret_cast<uint32_t*>(self + 0x10);

    gp4::Regs call;
    if (a != 0) {
        uint32_t args[2] = {
            static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&x.f)),
            static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&y.f))
        };
        call = *r;
        call.eax = a;
        call.ebx = ebx;
        call.ecx = self;
        call.edx = d;
        call.esi = self;
        call.edi = edi;
        gp4::call_regs_stdcall<2>(0x005c2210, call, args);
        a = call.eax;
        c = call.ecx;
        d = call.edx;
    }

    *reinterpret_cast<uint32_t*>(self + 4) = 0;
    a = DAT_00b47654;
    if (a != 0 && *reinterpret_cast<uint32_t*>(self + 0x10) == 0) {
        const uint32_t control = DAT_00b3d52c[a];
        a = control;
        const float ydiff = gp4::x87::narrow_f32(
            gp4::x87::ext_f32(y.f) - gp4::x87::ext_f32(*reinterpret_cast<float*>(control + 0x7cc)));
        const float xdiff = gp4::x87::narrow_f32(
            gp4::x87::ext_f32(x.f) - gp4::x87::ext_f32(*reinterpret_cast<float*>(control + 0x7c8)));
        FloatBits_005c1d60 xb;
        FloatBits_005c1d60 yb;
        xb.f = xdiff;
        yb.f = ydiff;
        uint32_t args[3] = { control, xb.u, yb.u };
        call = *r;
        call.eax = a;
        call.ebx = ebx;
        call.ecx = self;
        call.edx = d;
        call.esi = self;
        call.edi = edi;
        gp4::call_regs_stdcall<3>(0x005c1f20, call, args);
        a = call.eax;
        c = call.ecx;
        d = call.edx;
        if ((a & 0xffu) == 0) {
            call = *r;
            call.eax = a;
            call.ebx = ebx;
            call.ecx = self;
            call.edx = d;
            call.esi = self;
            call.edi = edi;
            gp4::call_regs(0x005c2010, call);
            a = call.eax;
            c = call.ecx;
            d = call.edx;
        }
    } else {
        a = DAT_00b4764c;
        if (a != 0) {
            c = DAT_00b3d52c[a];
            d = *reinterpret_cast<uint32_t*>(self + 0x20);
            if (d == *reinterpret_cast<uint32_t*>(c + 0x2c)) {
                a = *reinterpret_cast<uint32_t*>(c + 0x30);
                if (a == 10 || a == 9 || a == 8 || a == 0xf || a == 0xb) {
                    const uint32_t xb = x.u;
                    const uint32_t yb = y.u;
                    d = xb;
                    const uint32_t vtable = *reinterpret_cast<uint32_t*>(c);
                    const uint32_t target = *reinterpret_cast<uint32_t*>(vtable + 0x48);
                    uint32_t args[2] = { xb, yb };
                    call = *r;
                    call.eax = vtable;
                    call.ebx = ebx;
                    call.ecx = c;
                    call.edx = d;
                    call.esi = self;
                    call.edi = edi;
                    gp4::call_regs_stdcall<2>(target, call, args);
                    a = call.eax;
                    c = call.ecx;
                    d = call.edx;
                }
            }
        } else {
            while (edi != 0 && (ebx & 0xffu) == 0) {
                uint32_t args[3] = { edi, x.u, y.u };
                call = *r;
                call.eax = y.u;
                call.ebx = ebx;
                call.ecx = self;
                call.edx = d;
                call.esi = self;
                call.edi = edi;
                gp4::call_regs_stdcall<3>(0x005c1f20, call, args);
                a = call.eax;
                c = call.ecx;
                d = call.edx;
                ebx = (ebx & 0xffffff00u) | (a & 0xffu);
                if ((ebx & 0xffu) == 0) {
                    edi = *reinterpret_cast<uint32_t*>(edi + 0x10);
                }
            }
            if (edi == 0) {
                c = *reinterpret_cast<uint32_t*>(self + 0x1c);
                if (c != 0 && *reinterpret_cast<uint32_t*>(c + 0x30) == 3) {
                    call = *r;
                    call.eax = a;
                    call.ebx = ebx;
                    call.ecx = c;
                    call.edx = d;
                    call.esi = self;
                    call.edi = edi;
                    gp4::call_regs(0x005bfba0, call);
                    a = call.eax;
                    c = call.ecx;
                    d = call.edx;
                }
                call = *r;
                call.eax = a;
                call.ebx = ebx;
                call.ecx = self;
                call.edx = d;
                call.esi = self;
                call.edi = edi;
                gp4::call_regs(0x005c2010, call);
                a = call.eax;
                c = call.ecx;
                d = call.edx;
            }
            a = *reinterpret_cast<uint32_t*>(self + 4);
            if (a == 0) {
                *reinterpret_cast<uint32_t*>(self + 4) = edi;
            }
        }
    }

    a = *reinterpret_cast<uint32_t*>(self + 0x1c);
    if (a == 0) {
        c = DAT_00b4763c;
        if (c != 0) {
            uint32_t args[1] = { 1 };
            call = *r;
            call.eax = a;
            call.ebx = ebx;
            call.ecx = c;
            call.edx = d;
            call.esi = self;
            call.edi = edi;
            gp4::call_regs_stdcall<1>(0x005c25a0, call, args);
            a = call.eax;
            c = call.ecx;
            d = call.edx;
        }
    } else {
        if (*reinterpret_cast<uint32_t*>(a + 0x30) == 4) {
            a = *reinterpret_cast<uint32_t*>(a + 0xfc);
            if (a != 0) {
                c = DAT_00b35afc[a];
                call = *r;
                call.eax = a;
                call.ebx = ebx;
                call.ecx = c;
                call.edx = d;
                call.esi = self;
                call.edi = edi;
                gp4::call_regs(0x005c1d60, call);
                a = call.eax;
                c = call.ecx;
                d = call.edx;
            }
        }
        const uint32_t node = *reinterpret_cast<uint32_t*>(self + 0x1c);
        a = *reinterpret_cast<uint32_t*>(node + 0x30);
        if (a != 4 && a != 0xb) {
            c = DAT_00b4763c;
            if (c != 0) {
                a = *reinterpret_cast<uint32_t*>(node + 0xd8);
                uint32_t args[1] = { a != 0 ? 3u : 1u };
                call = *r;
                call.eax = a;
                call.ebx = ebx;
                call.ecx = c;
                call.edx = d;
                call.esi = self;
                call.edi = edi;
                gp4::call_regs_stdcall<1>(0x005c25a0, call, args);
                a = call.eax;
                c = call.ecx;
                d = call.edx;
            }
        }
    }

    r->eax = a;
    r->ecx = c;
    r->edx = d;
}

#define GADGET_FIELDS_005C1D60 \
    "0:u32{=0x5fa138}, " \
    "0x2c:u32{=0,1}, " \
    "0x30:u32{=4,4,4,0,8,9,10,11,15}, " \
    "0x38:u32{=1,1,1,0}, " \
    "0x4c:u32{=5,5,5,6,6,6,0,1,10,11}, " \
    "0x50:u32{=0,0,0,1}, " \
    "0x84:f32{=0}, 0x88:f32{=0}, 0x8c:f32{=4}, 0x90:f32{=4}, " \
    "0xd8:u32{=0,1,1}, 0xfc:u32{=0,1,1}, " \
    "0x14c:nptr[0x40]:bytes, " \
    "0x170:nptr[0x30]:{0:u32{=1,2,3}, 4:f32{=0,1,2}, 8:f32{=0,1,2}, 0xc:f32{=3,4,5}, 0x10:f32{=3,4,5}, 0x20:nptr[0x30]:{0:u32{=1,2,3}, 4:f32{=0,1,2}, 8:f32{=0,1,2}, 0xc:f32{=3,4,5}, 0x10:f32{=3,4,5}, 0x20:u32{=0}}}, " \
    "0x174:nptr[0x20]:{0:u32{=1,2,3}, 0xc:u8{=0,1}, 0x14:ptr[0x20]:{0xc:u32{=0}}, 0x18:nptr[0x20]:{0:u32{=1,2,3}, 0xc:u8{=0,1}, 0x14:ptr[0x20]:{0xc:u32{=0}}, 0x18:u32{=0}}}, " \
    "0x7c8:f32{=0}, 0x7cc:f32{=0}"

GP4_IMPL(0x005c1d60, FUN_005c1d60,
    "regs(ecx:ptr[0x100]:{"
        "0:nptr[0x800]:{" GADGET_FIELDS_005C1D60 ", 0x10:nptr[0x800]:{" GADGET_FIELDS_005C1D60 "}}, "
        "0x10:u32{=0,1}, "
        "0x1c:nptr[0x800]:{" GADGET_FIELDS_005C1D60 "}, "
        "0x20:u32{=0,0,1}"
    "}, edx:u32) -> (eax, edx);"
    " gfields={"
        "0x009ed5b4:u32{=0,0,0,1}, "
        "0x00b4763c:nptr[0x100]:{0x4c:f32{=1,1,1,5}, 0x50:f32{=1,1,1,5}}, "
        "0x00b47654:u32{=0,0,1,2,3}, 0x00b4764c:u32{=0,0,1,2,3}, "
        "0x00b3d52c*4/4:ptr[0x800]:{" GADGET_FIELDS_005C1D60 "}, "
        "0x00b35afc*2/4:ptr[0x100]:layout=holder_005c2010"
    "}")
