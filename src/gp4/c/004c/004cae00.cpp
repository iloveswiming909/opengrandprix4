#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/F1AudioDataTransfer.h>

typedef void (__fastcall *TransferVirtualVoid)(F1AudioDataTransfer* self, void* edx);
typedef int32_t (__fastcall *TransferVirtualInt)(F1AudioDataTransfer* self, void* edx);

static __declspec(noinline) int32_t __fastcall UpdateAudioBridgeBody(F1AudioDataTransfer* self) {
    uint8_t* base = reinterpret_cast<uint8_t*>(self);

    int32_t count = *reinterpret_cast<int32_t*>(base + 0x58);
    *reinterpret_cast<int32_t*>(base + 0x0c) = count;
    int32_t i = 0;
    if (count > 0) {
        uint8_t* out = base + 0xb8;
        do {
            gp4::stdcall_<0x004cb6c0, void>(i, out);
            count = *reinterpret_cast<int32_t*>(base + 0x0c);
            ++i;
            out += 0xc0;
        } while (i < count);
    }

    gp4::cdecl_<0x005ae990, void>();

    uint8_t* dest = base + 0x1138;
    int32_t offset = 0;
    do {
        gp4::Regs r = {};
        gp4::call_regs(0x0051adaf, r);
        const uint8_t* src = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(r.eax)) + offset;
        *reinterpret_cast<uint32_t*>(base + 0x10) = r.ebx;
        for (int k = 0; k < 0x2c; ++k) {
            dest[k] = src[k];
        }
        using namespace gp4::x87;
        *reinterpret_cast<float*>(dest + 0xc) =
            narrow_f32(ext_i32(*reinterpret_cast<const int32_t*>(src + 0xc)) * ext_f32(GP4_GLOBAL(float, 0x005f0a38)) * ext_f32(GP4_GLOBAL(float, 0x005f0d74)));
        *reinterpret_cast<float*>(dest + 0x10) =
            narrow_f32(ext_i32(*reinterpret_cast<const int32_t*>(src + 0x10)) * ext_f32(GP4_GLOBAL(float, 0x005f0a38)) * ext_f32(GP4_GLOBAL(float, 0x005f0d74)));
        *reinterpret_cast<float*>(dest + 0x14) =
            narrow_f32(ext_i32(*reinterpret_cast<const int32_t*>(src + 0x14)) * ext_f32(GP4_GLOBAL(float, 0x005f0a38)) * ext_f32(GP4_GLOBAL(float, 0x005f0d74)));
        offset += 0x2c;
        dest += 0x40;
    } while (offset < 0x2c0);

    gp4::cdecl_<0x005ae990, void>();
    *reinterpret_cast<uint32_t*>(base + 0x14) = 0;
    gp4::cdecl_<0x005ae990, void>();

    const uint32_t* vtable = reinterpret_cast<const uint32_t*>(self->vtable);
    reinterpret_cast<TransferVirtualVoid>(vtable[13])(self, nullptr);
    gp4::cdecl_<0x005ae990, void>();
    gp4::cdecl_<0x005ae990, void>();
    vtable = reinterpret_cast<const uint32_t*>(self->vtable);
    return reinterpret_cast<TransferVirtualInt>(vtable[3])(self, const_cast<uint32_t*>(vtable));
}

// Per-frame bridge update: rebuilds the standings snapshot (22 records of 0xc0 bytes at +0xb8 from the
// 0xa8-byte car-sound record table), copies the 16 sound-event records (0x2c bytes, stride 0x40 at
// +0x1138) with their three integer fields scaled by the two float constants into floats, then runs
// virtual slots 13 (0x34) and 3 (0x0c) of the object's F1AudioDataTransfer vtable. The 0x005ae990
// calls are the empty base-slot routine. 0x004cb100 copies its partly written merge buffer, whose
// unwritten tail is the caller stack fill at the original's [ebp-0x40] (entry esp - 0x6c): copy that
// residue into the slot the callee will read (current esp - 0x48).
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004cae00
int32_t __fastcall CF1AudioDataTransfer_UpdatePerFrame(F1AudioDataTransfer* self, void* /*edx*/) {
    uint8_t residue[0x16];
    {
        const uintptr_t frame = static_cast<uintptr_t>(gp4_frame_base());
        const uint8_t* src = reinterpret_cast<const uint8_t*>(frame - 0x68);
        for (int k = 0; k < 0x16; ++k) residue[k] = src[k];
        const uintptr_t esp = static_cast<uintptr_t>(gp4_current_esp());
        uint8_t* dst = reinterpret_cast<uint8_t*>(esp - 0x48);
        for (int k = 0; k < 0x16; ++k) dst[k] = residue[k];
    }

    gp4::cdecl_<0x005ae990, void>();
    gp4::thiscall_<0x004cb100, int32_t>(self);
    gp4::cdecl_<0x005ae990, void>();
    return UpdateAudioBridgeBody(self);
}
GP4_IMPL(0x004cae00, CF1AudioDataTransfer_UpdatePerFrame, "thiscall(ptr[0x17d8]:{0:u32{=0x005f0d78}, 8:u32{=0}, 0x17d4:u32{=0}}) -> i32; globals=layout=list_0066fe3c+sign_00868582; gfields={0x00679d30:u32{=0x66fef0,0x67030c,0x670728,0x670b44,0x670f60,0x67137c,0x671798,0x671bb4,0x671fd0,0x6723ec,0x672808,0x672c24,0x673040,0x67345c,0x673878,0x673c94,0x6740b0,0x6744cc,0x6748e8,0x674d04,0x675120,0x67553c},0x00853efc:u32{=0x66fef0,0x67030c,0x670728,0x670b44,0x670f60,0x67137c,0x671798,0x671bb4,0x671fd0,0x6723ec,0x672808,0x672c24,0x673040,0x67345c,0x673878,0x673c94,0x6740b0,0x6744cc,0x6748e8,0x674d04,0x675120,0x67553c},0x00853f00:u32{=0,0x66fef0,0x67030c,0x670728,0x670b44,0x670f60,0x67137c,0x671798,0x671bb4,0x671fd0,0x6723ec,0x672808,0x672c24,0x673040,0x67345c,0x673878,0x673c94,0x6740b0,0x6744cc,0x6748e8,0x674d04,0x675120,0x67553c},0x00853f8c:u32[0..15],0x00853f90:u32[0..15],0x00a53ad0:u32{=0,1},0x0066d0d9:u8{=0,1,2},0x0066ff0c*22/0x41c:ptr[0x20]:bytes,0x006700f2*22/0x41c:u8{0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21},0x0066ff7d*22/0x41c:u8,0x0066ff61*22/0x41c:u8,0x006700be*22/0x41c:u8,0x0066ff80*22/0x41c:i16,0x0066ffa0*22/0x41c:i16,0x0067015b*22/0x41c:u8,0x006f2f6c*16/4:ptr[0x20]:bytes,0x00b1d3fc:i32[0..22]}")
