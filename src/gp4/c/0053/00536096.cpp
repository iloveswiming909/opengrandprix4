#include <gp4/gp4.h>
#include <gp4/flags.h>

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00536096
// Save-machine writer for the current file record (pointer at [0x826d11], the name at +0).
// Record bytes select the layout: +0x53 == 0xff prepends the 0x20-byte header at 0x826d25
// (built by 0x52eb52), +0x54 == 0xff appends a 4-byte tail made of the two 0x536437 checksum
// halves (dx + 0x8065, bx + 0x8465 over header then payload), and +0x56 == 0xff (only under
// +0x53) first compresses the payload into a fresh pool block: 0x5389b9 allocates
// size + 0x20000, 0x536b0b packs and verifies into block + 0x20000, and on success the packed
// copy becomes the write source while the command byte to 0x52eb52 gains 0x80; the block is
// returned to the pool by 0x538a24 inside the pushfd/popfd tail while [0x829276] is 0xff.
// Then 0x53646a closes a still-open handle, 0x536823 dispatches on record byte 0x55 (CF ->
// error 0x11), the file is opened read-only (thunk 0x5a48b8 = CreateFileA, OPEN_EXISTING):
// if it exists its size (minus 4 for the tail / 0x20 for the header) must lie inside
// [[0x44],[0x48]], its attributes (thunk 0x5a4912) must be readable and not read-only, and the
// 0x829294 record pushed to 0x53c8c8 must return al == 0. The file is then (re)created
// (CREATE_ALWAYS) and header, payload and tail are written (thunk 0x5a491e = WriteFile);
// thunk 0x5a48ee = CloseHandle, thunk 0x5a48b2 = GetLastError. The error byte at 0x824566 is
// 0 on success, 8 bounds, 9/0xa attributes, 0xb telemetry, 0xc/0xd/0xe create failure by
// GetLastError() & 0xffff (0x13 / 0x15 / other), 0xf write failure, 0x11 dispatch refusal;
// CF reports the failure, eax/ecx/edx stay live for the callers.
static void Win32Call(gp4::Regs& c, uint32_t addr, const uint32_t* args, uint32_t n) {
    // push ebx / ecx / edx, push the arguments, call the thunk, pop edx / ecx / ebx.
    const uint32_t ebx = c.ebx;
    const uint32_t ecx = c.ecx;
    const uint32_t edx = c.edx;
    gp4::gp4_call_regs_stdcall(addr, &c, args, n);
    c.ebx = ebx;
    c.ecx = ecx;
    c.edx = edx;
}

void __cdecl File_WriteFromDescriptor(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    const uint32_t rec = GP4_GLOBAL(uint32_t, 0x00826d11);
    const uint32_t f53 = GP4_FIELD(uint8_t, rec, 0x53);
    const uint32_t f54 = GP4_FIELD(uint8_t, rec, 0x54);
    const uint32_t f55 = GP4_FIELD(uint8_t, rec, 0x55);

    GP4_GLOBAL(uint8_t, 0x00829277) = 0u;
    c.edi = rec;
    c.eax = GP4_FIELD(uint32_t, rec, 0x38);
    GP4_GLOBAL(uint32_t, 0x00829280) = c.eax;
    c.eax = GP4_FIELD(uint32_t, rec, 0x3c);
    GP4_GLOBAL(uint32_t, 0x00829284) = c.eax;

    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(f53, 0xffu));
    if (f53 == 0xffu) {
        bool packed = false;
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(GP4_FIELD(uint8_t, rec, 0x56), 0xffu));
        if (GP4_FIELD(uint8_t, rec, 0x56) == 0xffu) {
            c.eax = GP4_FIELD(uint32_t, rec, 0x3c);
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::add32(c.eax, 0x20000u));
            c.eax += 0x20000u;
            GP4_GLOBAL(uint32_t, 0x0082927c) = c.eax;
            gp4::call_regs(0x005389b9, c);                     // pool alloc
            if ((c.eflags & gp4::flags::CF) == 0u) {
                GP4_GLOBAL(uint32_t, 0x00829278) = c.eax;
                GP4_GLOBAL(uint8_t, 0x00829276) = 0xffu;
                c.ecx = GP4_FIELD(uint32_t, rec, 0x3c);
                c.esi = GP4_FIELD(uint32_t, rec, 0x38);
                c.edi = GP4_GLOBAL(uint32_t, 0x00829278);
                c.eflags = gp4::flags::merge(c.eflags, gp4::flags::add32(c.edi, 0x20000u));
                c.edi += 0x20000u;
                gp4::call_regs(0x00536b0b, c);                 // compress + verify
                c.edi = rec;
                if ((c.eflags & gp4::flags::CF) == 0u) {
                    packed = true;
                    GP4_GLOBAL(uint8_t, 0x00829277) = 0xffu;
                    GP4_GLOBAL(uint32_t, 0x00829284) = c.ecx;
                    c.eax = GP4_GLOBAL(uint32_t, 0x00829278);
                    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::add32(c.eax, 0x20000u));
                    c.eax += 0x20000u;
                    GP4_GLOBAL(uint32_t, 0x00829280) = c.eax;
                    c.eax = (c.eax & 0xffffff00u) | (GP4_FIELD(uint8_t, rec, 0x50) | 0x80u);
                    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic8(c.eax & 0xffu));
                    gp4::call_regs(0x0052eb52, c);
                }
            }
        }
        if (!packed) {
            c.edi = rec;
            c.eax = (c.eax & 0xffffff00u) | GP4_FIELD(uint8_t, rec, 0x50);
            gp4::call_regs(0x0052eb52, c);
        }
    }

    // 0x536132: optional checksum tail material.
    c.edi = rec;
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(f54, 0xffu));
    if (f54 == 0xffu) {
        c.ebx = 0;
        c.edx = 0;
        c.ebp = 0;
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic32(0u));   // xor reg, reg
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(f53, 0xffu));
        if (f53 == 0xffu) {
            c.esi = 0x00826d25u;
            c.ecx = 0x20u;
            gp4::call_regs(0x00536437, c);
        }
        c.esi = GP4_GLOBAL(uint32_t, 0x00829280);
        c.ecx = GP4_GLOBAL(uint32_t, 0x00829284);
        gp4::call_regs(0x00536437, c);
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::add16(c.edx, 0x8065u));
        c.edx = (c.edx & 0xffff0000u) | ((c.edx + 0x8065u) & 0xffffu);
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::add16(c.ebx, 0x8465u));
        c.ebx = (c.ebx & 0xffff0000u) | ((c.ebx + 0x8465u) & 0xffffu);
        GP4_GLOBAL(uint16_t, 0x00829272) = static_cast<uint16_t>(c.edx);
        GP4_GLOBAL(uint16_t, 0x00829274) = static_cast<uint16_t>(c.ebx);
    }

    gp4::call_regs(0x0053646a, c);                          // close any open handle
    c.esi = rec;
    c.eax = (c.eax & 0xffffff00u) | f55;
    gp4::call_regs(0x00536823, c);                          // mode dispatch

    uint32_t err = 0;
    if ((c.eflags & gp4::flags::CF) != 0u) {
        err = 0x11u;
    } else {
        c.edx = rec;
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::add32(c.edx, 0u));
        {
            const uint32_t a[7] = {c.edx, 0x80000000u, 0u, 0u, 3u, 0x80u, 0u};
            Win32Call(c, 0x005a48b8, a, 7);                 // CreateFileA read / OPEN_EXISTING
        }
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(c.eax, 0xffffffffu));
        if (c.eax != 0xffffffffu) {
            GP4_GLOBAL(uint32_t, 0x0081ea28) = c.eax;
            gp4::call_regs(0x0053644d, c);                  // GetFileSize -> [0x81ea30]
            {
                const uint32_t a[1] = {GP4_GLOBAL(uint32_t, 0x0081ea28)};
                Win32Call(c, 0x005a48ee, a, 1);             // CloseHandle
            }
            c.eax = GP4_GLOBAL(uint32_t, 0x0081ea30);
            c.edi = rec;
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(f54, 0xffu));
            if (f54 == 0xffu) {
                c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(c.eax, 4u));
                c.eax -= 4u;
            }
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(f53, 0xffu));
            if (f53 == 0xffu) {
                c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(c.eax, 0x20u));
                c.eax -= 0x20u;
            } else {
                c.eflags = gp4::flags::merge(c.eflags,
                    gp4::flags::sub32(c.eax, GP4_FIELD(uint32_t, rec, 0x44)));
                if (static_cast<int32_t>(c.eax) < static_cast<int32_t>(GP4_FIELD(uint32_t, rec, 0x44))) {
                    err = 8u;
                }
            }
            if (err == 0u) {
                c.eflags = gp4::flags::merge(c.eflags,
                    gp4::flags::sub32(c.eax, GP4_FIELD(uint32_t, rec, 0x48)));
                if (static_cast<int32_t>(c.eax) > static_cast<int32_t>(GP4_FIELD(uint32_t, rec, 0x48))) {
                    err = 8u;
                }
            }
            if (err == 0u) {
                c.edx = rec;
                c.eflags = gp4::flags::merge(c.eflags, gp4::flags::add32(c.edx, 0u));
                {
                    const uint32_t a[1] = {c.edx};
                    Win32Call(c, 0x005a4912, a, 1);         // file attributes of the name
                }
                c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(c.eax, 0xffffffffu));
                if (c.eax == 0xffffffffu) {
                    err = 9u;
                } else {
                    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic32(c.eax & 1u));
                    if ((c.eax & 1u) != 0u) {
                        err = 0xau;
                    }
                }
            }
            if (err == 0u) {
                c.eax = GP4_FIELD(uint32_t, rec, 0x34);
                c.esi = 0x00829294u;
                GP4_FIELD(uint32_t, c.esi, 0x0c) = c.eax;
                gp4::call_regs(0x0053c8c8, c);              // telemetry record
                c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(c.eax & 0xffu, 0u));
                if ((c.eax & 0xffu) != 0u) {
                    err = 0xbu;
                } else {
                    c.esi = rec;
                    c.eax = (c.eax & 0xffffff00u) | f55;
                    gp4::call_regs(0x00536823, c);
                }
            }
        }
        if (err == 0u) {
            // 0x53626b: (re)create for writing.
            c.edx = rec;
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::add32(c.edx, 0u));
            {
                const uint32_t a[7] = {c.edx, 0x40000000u, 0u, 0u, 2u, 0x80u, 0u};
                Win32Call(c, 0x005a48b8, a, 7);             // CreateFileA write / CREATE_ALWAYS
            }
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(c.eax, 0xffffffffu));
            if (c.eax == 0xffffffffu) {
                Win32Call(c, 0x005a48b2, 0, 0);             // GetLastError
                c.eax &= 0xffffu;
                c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic32(c.eax));
                c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(c.eax, 0x13u));
                if (c.eax == 0x13u) {
                    err = 0xcu;
                } else {
                    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(c.eax, 0x15u));
                    err = (c.eax == 0x15u) ? 0xdu : 0xeu;
                }
            } else {
                GP4_GLOBAL(uint32_t, 0x0081ea28) = c.eax;
                GP4_GLOBAL(uint8_t, 0x0081ea2c) = 0xffu;
                c.ebx = c.eax;
                c.edi = rec;
                c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(f53, 0xffu));
                if (f53 == 0xffu) {
                    const uint32_t a[5] = {GP4_GLOBAL(uint32_t, 0x0081ea28), 0x00826d25u,
                                           0x20u, 0x0081ea3cu, 0u};
                    Win32Call(c, 0x005a491e, a, 5);         // WriteFile header
                    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(c.eax, 1u));
                    if (c.eax != 1u) {
                        err = 0xfu;
                    }
                }
                if (err == 0u) {
                    const uint32_t a[5] = {GP4_GLOBAL(uint32_t, 0x0081ea28),
                                           GP4_GLOBAL(uint32_t, 0x00829280),
                                           GP4_GLOBAL(uint32_t, 0x00829284), 0x0081ea3cu, 0u};
                    Win32Call(c, 0x005a491e, a, 5);         // WriteFile payload
                    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(c.eax, 1u));
                    if (c.eax != 1u) {
                        err = 0xfu;
                    }
                }
                if (err == 0u) {
                    c.edi = rec;
                    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(f54, 0xffu));
                    if (f54 == 0xffu) {
                        const uint32_t a[5] = {GP4_GLOBAL(uint32_t, 0x0081ea28), 0x00829272u,
                                               4u, 0x0081ea3cu, 0u};
                        Win32Call(c, 0x005a491e, a, 5);     // WriteFile checksum tail
                        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(c.eax, 1u));
                        if (c.eax != 1u) {
                            err = 0xfu;
                        }
                    }
                }
                if (err == 0u) {
                    const uint32_t a[1] = {GP4_GLOBAL(uint32_t, 0x0081ea28)};
                    Win32Call(c, 0x005a48ee, a, 1);         // CloseHandle
                    GP4_GLOBAL(uint8_t, 0x0081ea2c) = 0u;
                    GP4_GLOBAL(uint8_t, 0x00824566) = 0u;
                    c.eflags &= ~gp4::flags::CF;            // clc
                }
            }
        }
    }

    if (err != 0u) {
        // 0x5363f4: error tail, telemetry record 0x829398.
        GP4_GLOBAL(uint8_t, 0x00824566) = static_cast<uint8_t>(err);
        const uint32_t n0 = GP4_GLOBAL(uint32_t, 0x0081ea40);
        GP4_GLOBAL(uint32_t, 0x0081ea40) = n0 + 1u;
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::inc32(n0, c.eflags));
        c.esi = 0x00829398u;
        c.eax = GP4_GLOBAL(uint8_t, 0x00824566);
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::add32(c.eax, 0x2e6u));
        c.eax += 0x2e6u;
        GP4_FIELD(uint32_t, c.esi, 0x10) = c.eax;
        gp4::call_regs(0x0053c8c8, c);
        GP4_GLOBAL(uint32_t, 0x0081ea40) = n0;
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::dec32(n0 + 1u, c.eflags));
        c.eflags |= gp4::flags::CF;                         // stc
    }

    // 0x53641a: pushfd, maybe hand the packing block back to the pool, popfd.
    const uint32_t savedFlags = c.eflags;
    if (GP4_GLOBAL(uint8_t, 0x00829276) == 0xffu) {
        c.eax = GP4_GLOBAL(uint32_t, 0x0082927c);
        gp4::call_regs(0x00538a24, c);
        GP4_GLOBAL(uint8_t, 0x00829276) = 0u;
    }
    c.eflags = savedFlags;
    *r = c;
}
GP4_IMPL(0x00536096, File_WriteFromDescriptor, "regs(eax:u32, ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ecx, edx, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=pool_005389b9+drv_005117d3+strs_0052ec6c+msg_0052eb52; gfields={0x00826d11:ptr[0x80]:{0*0x14/1:u8{0x41,0x42,0x43}, 0x34:u32[0..0x3ff], 0x38:ptr[0x100]:u8{=0,0,0,1,2}, 0x3c:u32[1..0x40], 0x44:i32[-0x100..0x100], 0x48:i32[-0x100..0x100], 0x50:u8[0..0x24], 0x53:u8{=0xff,0,1}, 0x54:u8{=0xff,0,1}, 0x55:u8{0,1,2,3,4,5,6,7,8,0xff}, 0x56:u8{=0xff,0,1}}, 0x0082fcb0:u32{=0xa06100,0xa06300,0xa27000,0xa27200,0xa28000}, 0x00826d25*8/4:u32, 0x00829298:u32{=0xffffffff,0,1}, 0x008292a0:u32[0..0x3ff], 0x008292a4:u32[0..0x3ff], 0x0082939c:u32{=0xffffffff,0,1}, 0x008293a4:u32[0..0x3ff], 0x008293a8:u32[0..0x3ff], 0x00a562e9:u8{=0}, 0x00835846*0x400/4:ptr[64]:layout=msgtxt_00536920, 0x00829704:u32{=0xfffffffe}}")
