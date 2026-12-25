#include <gp4/gp4.h>
#include <gp4/flags.h>

static __declspec(noinline) uint32_t OtherTrack() {
    return GP4_GLOBAL(uint32_t, 0x0081d1dc);
}

static __declspec(noinline) uint32_t CurrentTrack() {
    return GP4_GLOBAL(uint32_t, 0x007ad894);
}

// Copies the stored setup of the current driver into the edit buffer at 0x0081d1f0: the other track's setup
// (index 0x0081d1dc, type 0x0081d1e0) when the byte 0x0081d1e8 is 0xff, else the current track's (type byte
// 0x0081d1d4). 0x33 bytes when viewing another track from last-minute changes, else 0x38. The record walker
// runs before and after, then the colour ramp is rebuilt (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x0052a12d
void __cdecl CarSetup_CopyStoredSetupToEditBuf(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;
    gp4::call_regs(0x0052ab04, c);

    gp4::Regs d = c;
    d.eax = GP4_GLOBAL(uint32_t, 0x007c2f28);
    if (GP4_GLOBAL(uint8_t, 0x0081d1e8) == 0xffu) {
        d.ebx = OtherTrack();
        d.ecx = GP4_GLOBAL(uint32_t, 0x0081d1e0);
    } else {
        d.ebx = CurrentTrack();
        d.ecx = GP4_GLOBAL(uint8_t, 0x0081d1d4);
    }
    gp4::call_regs(0x0052a279, d);

    const uint8_t* source = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(d.eax));
    uint8_t* target = GP4_ARRAY(uint8_t, 0x0081d1f0);
    uint32_t count = 0x38u;
    if (GP4_GLOBAL(uint8_t, 0x0081d1e8) != 0 && GP4_GLOBAL(uint8_t, 0x0081d1ea) != 0) {
        count = 0x33u;
    }
    for (uint32_t i = 0u; i != count; ++i) {
        target[i] = source[i];
    }

    gp4::call_regs(0x0052ab04, c);
    gp4::call_regs(0x0052a202, c);
    gp4::cdecl_<0x00503460, void>();
    r->eax = c.eax;
    r->ecx = c.ecx;
    r->edx = c.edx;
}
GP4_IMPL(0x0052a12d, CarSetup_CopyStoredSetupToEditBuf,
         "regs(eax:u32, ecx:u32, edx:u32) -> (eax, ecx, edx); globals=fuzz:i32+layout=trk_007ad894+ramp_0081d1f2+ent_0052a0ec; gfields={0x007c2f28:u32{=0,1,2,21}, 0x007ad894:u32{=0,1,16}, 0x0081d1dc:u32{=0,2,16}, 0x0081d1e0:u32{=0,1,2}, 0x0081d1d4:u8{=0,1,2}, 0x0081d1e8:u8{=0,1,0xff}, 0x0081d1ea:u8{=0,1}}")
