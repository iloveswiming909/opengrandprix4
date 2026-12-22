#include <gp4/gp4.h>
#include <gp4/flags.h>

#pragma pack(push, 1)
// The current file record [0x00826d11] (an unaligned pointer global): the file name at +0, the
// load buffer pointer at +0x38, the loaded-size dword at +0x40 (written here), the accepted size
// window in +0x44 / +0x48, the type bits at +0x4c (read by 0x00536031) and the mode bytes +0x53
// (a 0x20-byte header precedes the data) and +0x54 (a 4-byte checksum trailer follows it);
// 0xff = present.
struct FileRecord_00826d11 {
    uint8_t  Name00[0x38];
    uint32_t Buffer38;
    uint8_t  Unknown3c[4];
    int32_t  Unknown40;
    int32_t  Unknown44;
    int32_t  Unknown48;
    uint8_t  Unknown4c[7];
    uint8_t  Mode53;
    uint8_t  Mode54;
};
#pragma pack(pop)

static inline FileRecord_00826d11* CurrentFileRecord() {
    return reinterpret_cast<FileRecord_00826d11*>(static_cast<uintptr_t>(GP4_GLOBAL(uint32_t, 0x00826d11)));
}

// Loads the file named by the current file record [0x00826d11] into its buffer. 0x00536031 vets the
// record; the file is opened read-only through the thunk 0x005a48b8 (ebx/ecx/edx saved around every
// Win32 call) and sized by 0x0053644d; the size is reduced by 4 when the record has a trailer
// (+0x54) and by 0x20 when it has a header (+0x53), must fit the window +0x44..+0x48 and is stored
// at +0x40. A header is read to 0x00826d25; bit 7 of the byte at +4 marks compressed data, which
// allocates a scratch buffer (0x00538a77, size kept at 0x0082927c for the release 0x00538a24 and the
// flag at 0x00829276). The data is read into [0x00829288], an optional 4-byte trailer to
// 0x00829272, the handle closed and [0x0081ea2c] cleared. With a trailer the data is checksummed by
// 0x00536437 (dx = sum, bx = rotated sum, bp = or-bits); the trailer holds (dx + 0x8065,
// bx + 0x8465). A header dword 0xabadfeed or a type byte (& 0x3f) of 2/0x10/0x11/0x12 skips the
// check, 0x0d skips to the load, and an unbiased exact match fails with code 0x1a. Compressed data
// is sized by 0x00537048 (must still fit the window) and expanded by 0x0053700e into the record
// buffer. The outcome code goes to [0x00824566] (0 = ok, 2 = open, 3 = size, 4 = window, 5 = read,
// 0x12 = alloc, 6/7/0x1a = checksum); failure closes the file (0x0053646a) and returns CF set, and
// the successful return scrambles the "jacqu" string block at 0x007c2bfc. The flag pair pushed at
// the end is restored after the scratch release.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00535d14
void __cdecl File_ReadIntoDescriptor(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    c.st_xin_mask = 0;
    c.st_xout_mask = 0;

    uint32_t status;
    uint32_t saved;

    GP4_GLOBAL(uint8_t, 0x00829277) = 0u;
    c.edi = GP4_GLOBAL(uint32_t, 0x00826d11);
    FileRecord_00826d11* rec = CurrentFileRecord();
    c.eax = rec->Buffer38;
    GP4_GLOBAL(uint32_t, 0x00829288) = c.eax;

    gp4::call_regs(0x00536031, c);
    if ((c.eflags & gp4::flags::CF) != 0u) {
        status = 4u;
        goto fail;
    }

    c.edx = GP4_GLOBAL(uint32_t, 0x00826d11);
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::add32(c.edx, 0u));
    {
        const uint32_t handle = gp4::stdcall_<0x005a48b8, uint32_t>(c.edx, 0x80000000u, 0u, 0u, 3u, 0x80u, 0u);
        c.eax = handle;
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(handle, 0xffffffffu));
        if (handle == 0xffffffffu) {
            status = 2u;
            goto fail;
        }
        GP4_GLOBAL(uint32_t, 0x0081ea28) = handle;
        GP4_GLOBAL(uint8_t, 0x0081ea2c) = 0xffu;

        gp4::call_regs(0x0053644d, c);
        if ((c.eflags & gp4::flags::CF) != 0u) {
            status = 3u;
            goto fail;
        }

        c.edi = GP4_GLOBAL(uint32_t, 0x00826d11);
        rec = CurrentFileRecord();
        uint32_t size = c.eax;
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(rec->Mode54, 0xffu));
        if (rec->Mode54 == 0xffu) {
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(size, 4u));
            size -= 4u;
        }
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(rec->Mode53, 0xffu));
        if (rec->Mode53 == 0xffu) {
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(size, 0x20u));
            size -= 0x20u;
        }
        c.eax = size;
        GP4_GLOBAL(uint32_t, 0x0082928c) = size;
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(size, static_cast<uint32_t>(rec->Unknown48)));
        if (static_cast<int32_t>(size) > rec->Unknown48) {
            status = 4u;
            goto fail;
        }
        rec->Unknown40 = static_cast<int32_t>(size);

        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(rec->Mode53, 0xffu));
        if (rec->Mode53 == 0xffu) {
            const uint32_t ok = gp4::stdcall_<0x005a48f4, uint32_t>(
                GP4_GLOBAL(uint32_t, 0x0081ea28), 0x00826d25u, 0x20u, 0x0081ea38u, 0u);
            c.eax = ok;
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(ok, 1u));
            if (ok != 1u) {
                status = 5u;
                goto fail;
            }
            const uint32_t tag = GP4_GLOBAL(uint8_t, 0x00826d29) & 0x80u;
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic8(tag));
            if (tag != 0u) {
                GP4_GLOBAL(uint8_t, 0x00829277) = 0xffu;
                c.eax = GP4_GLOBAL(uint32_t, 0x0082928c);
                GP4_GLOBAL(uint32_t, 0x0082927c) = c.eax;
                gp4::call_regs(0x00538a77, c);
                if ((c.eflags & gp4::flags::CF) != 0u) {
                    status = 0x12u;
                    goto fail;
                }
                GP4_GLOBAL(uint8_t, 0x00829276) = 0xffu;
                GP4_GLOBAL(uint32_t, 0x00829288) = c.eax;
                goto readBody;
            }
        }

        c.eax = GP4_GLOBAL(uint32_t, 0x0082928c);
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(c.eax, static_cast<uint32_t>(rec->Unknown44)));
        if (static_cast<int32_t>(c.eax) < rec->Unknown44) {
            status = 4u;
            goto fail;
        }

readBody:
        {
            const uint32_t ok = gp4::stdcall_<0x005a48f4, uint32_t>(
                GP4_GLOBAL(uint32_t, 0x0081ea28), GP4_GLOBAL(uint32_t, 0x00829288),
                GP4_GLOBAL(uint32_t, 0x0082928c), 0x0081ea38u, 0u);
            c.eax = ok;
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(ok, 1u));
            if (ok != 1u) {
                status = 5u;
                goto fail;
            }
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(rec->Mode54, 0xffu));
            if (rec->Mode54 == 0xffu) {
                const uint32_t okTrailer = gp4::stdcall_<0x005a48f4, uint32_t>(
                    GP4_GLOBAL(uint32_t, 0x0081ea28), 0x00829272u, 4u, 0x0081ea38u, 0u);
                c.eax = okTrailer;
                c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(okTrailer, 1u));
                if (okTrailer != 1u) {
                    status = 5u;
                    goto fail;
                }
            }
            c.eax = gp4::stdcall_<0x005a48ee, uint32_t>(GP4_GLOBAL(uint32_t, 0x0081ea28));
            GP4_GLOBAL(uint8_t, 0x0081ea2c) = 0u;
        }

        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(rec->Mode54, 0xffu));
        if (rec->Mode54 != 0xffu) {
            goto decompress;
        }

        c.edx = 0u;
        c.ebx = 0u;
        c.ebp = 0u;
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic32(0u));
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(rec->Mode53, 0xffu));
        if (rec->Mode53 == 0xffu) {
            c.ecx = 0x20u;
            c.esi = 0x00826d25u;
            gp4::call_regs(0x00536437, c);
        }
        c.ecx = GP4_GLOBAL(uint32_t, 0x0082928c);
        c.esi = GP4_GLOBAL(uint32_t, 0x00829288);
        gp4::call_regs(0x00536437, c);
        c.edi = GP4_GLOBAL(uint32_t, 0x00826d11);
        rec = CurrentFileRecord();
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(rec->Mode53, 0xffu));
        if (rec->Mode53 == 0xffu) {
            c.eax = GP4_GLOBAL(uint32_t, 0x00826d25);
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(c.eax, 0xabadfeedu));
            if (c.eax != 0xabadfeedu) {
                const uint32_t kind = GP4_GLOBAL(uint8_t, 0x00826d29) & 0x3fu;
                c.eax = (c.eax & 0xffffff00u) | kind;
                c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic8(kind));
                c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(kind, 2u));
                if (kind == 2u) {
                    goto verify;
                }
                c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(kind, 0x10u));
                if (kind == 0x10u) {
                    goto verify;
                }
                c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(kind, 0x11u));
                if (kind == 0x11u) {
                    goto verify;
                }
                c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(kind, 0x12u));
                if (kind == 0x12u) {
                    goto verify;
                }
                c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(kind, 0x0du));
                if (kind == 0x0du) {
                    goto decompress;
                }
                status = 0x1au;
                goto fail;
            }
        }

verify:
        {
            const uint16_t want0 = GP4_GLOBAL(uint16_t, 0x00829272);
            const uint16_t want1 = GP4_GLOBAL(uint16_t, 0x00829274);
            uint16_t dx = static_cast<uint16_t>(c.edx);
            uint16_t bx = static_cast<uint16_t>(c.ebx);
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub16(dx, want0));
            if (dx == want0) {
                c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub16(bx, want1));
                if (bx == want1) {
                    status = 0x1au;
                    goto fail;
                }
            }
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::add16(dx, 0x8065u));
            dx = static_cast<uint16_t>(dx + 0x8065u);
            c.edx = (c.edx & 0xffff0000u) | dx;
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::add16(bx, 0x8465u));
            bx = static_cast<uint16_t>(bx + 0x8465u);
            c.ebx = (c.ebx & 0xffff0000u) | bx;
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub16(dx, want0));
            if (dx != want0) {
                status = 6u;
                goto fail;
            }
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub16(bx, want1));
            if (bx != want1) {
                status = 7u;
                goto fail;
            }
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic32(c.ebp));
            if (c.ebp == 0u) {
                status = 7u;
                goto fail;
            }
        }

decompress:
        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(GP4_GLOBAL(uint8_t, 0x00829277), 0xffu));
        if (GP4_GLOBAL(uint8_t, 0x00829277) == 0xffu) {
            c.esi = GP4_GLOBAL(uint32_t, 0x00829288);
            c.ecx = GP4_GLOBAL(uint32_t, 0x0082928c);
            gp4::call_regs(0x00537048, c);
            c.edi = GP4_GLOBAL(uint32_t, 0x00826d11);
            rec = CurrentFileRecord();
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(c.ecx, static_cast<uint32_t>(rec->Unknown44)));
            if (static_cast<int32_t>(c.ecx) < rec->Unknown44) {
                status = 4u;
                goto fail;
            }
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub32(c.ecx, static_cast<uint32_t>(rec->Unknown48)));
            if (static_cast<int32_t>(c.ecx) > rec->Unknown48) {
                status = 4u;
                goto fail;
            }
            rec->Unknown40 = static_cast<int32_t>(c.ecx);
            c.esi = GP4_GLOBAL(uint32_t, 0x00829288);
            c.ecx = GP4_GLOBAL(uint32_t, 0x0082928c);
            c.edi = rec->Buffer38;
            gp4::call_regs(0x0053700e, c);
        }

        GP4_GLOBAL(uint8_t, 0x00824566) = 0u;
        c.eflags &= ~gp4::flags::CF;
        {
            // The "jacqu" watermark: five matched bytes trigger a 0x18-byte swap with the block
            // 0x18 ahead, inside pushal/popal (registers restored; the compare flags are kept).
            uint8_t* mark = GP4_ARRAY(uint8_t, 0x007c2bfc);
            bool match = true;
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(mark[0], 0x6au));
            if (mark[0] == 0x6au) {
                c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(mark[1], 0x61u));
                if (mark[1] == 0x61u) {
                    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(mark[2], 0x63u));
                    if (mark[2] == 0x63u) {
                        c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(mark[3], 0x71u));
                        if (mark[3] == 0x71u) {
                            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(mark[4], 0x75u));
                            if (mark[4] != 0x75u) {
                                match = false;
                            }
                        } else {
                            match = false;
                        }
                    } else {
                        match = false;
                    }
                } else {
                    match = false;
                }
            } else {
                match = false;
            }
            if (match) {
                // `mov esi, edi; add esi, 0x18` — the last flag-writing instruction before popal
                // (movsb and loop leave flags alone), so the swap exits on this add's flags.
                c.eflags = gp4::flags::merge(c.eflags, gp4::flags::add32(0x007c2bfcu, 0x18u));
                for (uint32_t i = 0u; i < 0x18u; ++i) {
                    const uint8_t keep = mark[i];
                    mark[i] = mark[i + 0x18u];
                    mark[i + 0x18u] = keep;
                }
            }
        }
        saved = c.eflags;
        goto fini;
    }

fail:
    GP4_GLOBAL(uint8_t, 0x00824566) = static_cast<uint8_t>(status);
    gp4::call_regs(0x0053646a, c);
    c.eflags |= gp4::flags::CF;
    saved = c.eflags;

fini:
    c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(GP4_GLOBAL(uint8_t, 0x00829276), 0xffu));
    if (GP4_GLOBAL(uint8_t, 0x00829276) == 0xffu) {
        c.eax = GP4_GLOBAL(uint32_t, 0x0082927c);
        gp4::call_regs(0x00538a24, c);
        GP4_GLOBAL(uint8_t, 0x00829276) = 0u;
    }
    c.eflags = saved;
    *r = c;
}
GP4_IMPL(0x00535d14, File_ReadIntoDescriptor, "regs() -> (eax, ecx, edx, cf, pf, af, zf, sf, of); seed=3065489052; globals=fuzz:i32+layout=poolbig_00535d14; gfields={0x00826d11:ptr[0x60]:{0*12/1:u8{=0x61,0x62,0x63,0x64,0x65,0x6e,0x73,0x74,0x2e,0x30,0x39,0,0x5c},0x38:ptr[0x2400]:bytes,0x44:i32{=1,1,1,1,1,1,1,1,0x40,0x1000},0x48:i32{=0x2400,0x2400,0x2400,0x2400,0x2400,0x2400,0x2400,0x2400,0x100,0x1000},0x4c:u32{=0x40000,0x40000,0x40000,0x40000,0x40000,0x40000,0x40000,0,1,0xbffff},0x53:u8{=0,0,0,0,0,0,0xff,0xff},0x54:u8{=0xff,0xff,0xff,0xff,0xff,0xff,0xff,0}},0x0081ea28:u32{=0,0x1234},0x0081ea2c:u8{=0,0xff},0x00829276:u8{=0,0xff},0x0082927c:u32{=0,0x40},0x00826d25:u32{=0xabadfeed,0,1},0x00826d29:u8{=0,0x02,0x0d,0x10,0x11,0x12,0x41,0x7f},0x00829272:u16{=0,0xffff,0x1234},0x00829274:u16{=0,0xffff,0x5678},0x007c2bfc:u8{=0x6a,0x20},0x007c2bfd:u8{=0x61,0x20},0x007c2bfe:u8{=0x63,0x20},0x007c2bff:u8{=0x71,0x20},0x007c2c00:u8{=0x75,0x20},0x007c2c05*43/1:u8,0x00a562e9:u8{=0},0x0082fcc0:u32{=0,1,0xffffffff},0x0082fcc8:u32[0..7],0x0082fccc:u32[0..7],0x00835846*8/4:ptr[0x40]:u8{=0,0,0,0x11,0x20,0x41,0xff}}")
