#include <gp4/gp4.h>
#include <gp4/flags.h>

#define g_dwDatalogGraph_TraceColoursPtr GP4_GLOBAL(uint32_t, 0x008312d7)
#define g_nDatalogGraph_TraceSampleCount GP4_GLOBAL(uint32_t, 0x008312db)
#define g_dwDatalogGraph_TraceSamplesPtr GP4_GLOBAL(uint32_t, 0x008312e3)
#define g_abDatalogGraph_SelectedChannels_4 GP4_ARRAY(const uint8_t, 0x00831377)
#define g_anDatalogChan_Defs_21x5 GP4_ARRAY(uint8_t, 0x008310d8)
#define DAT_00abbc70 GP4_GLOBAL(uint32_t, 0x00abbc70)

// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x00542dfa
// Draws the four channel curves of one lap: eax = four colours, esi = lap data block (sample count,
// samples from +0x20). Each selected channel picks its trace reader by type and then gets
// FUN_004fe670 with three values of its definition (after gp4-decomp's note, deoka31).
void __cdecl DatalogGraph_DrawLapTraces_EAXcolours_ESIlap(gp4::Regs* r) {
    gp4::Regs c = *r;
    g_dwDatalogGraph_TraceColoursPtr = c.eax;
    c.eax = *reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(c.esi));
    g_nDatalogGraph_TraceSampleCount = c.eax;
    c.esi += 0x20u;
    g_dwDatalogGraph_TraceSamplesPtr = c.esi;

    for (uint32_t trace = 0u; trace < 4u; ++trace) {
        c.ecx = trace;
        c.esi = g_dwDatalogGraph_TraceColoursPtr;
        c.eax = reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(c.esi))[trace];
        gp4::stdcall_<0x004fe4e0, void>(c.eax);
        gp4::call_regs(0x00531af4, c);
        c.eax = (c.eax & 0xffffff00u) | 0xaau;
        gp4::call_regs(0x00531b06, c);

        uint32_t channel = g_abDatalogGraph_SelectedChannels_4[c.ecx];
        if (channel > 0x14u) {
            channel = 0x14u;
        }
        DAT_00abbc70 = channel;
        c.edi = channel;
        if (channel != 0u) {
            const uint8_t* def = g_anDatalogChan_Defs_21x5 + channel * 0x14u;
            c.edi = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(def));
            c.esi = g_dwDatalogGraph_TraceSamplesPtr;
            c.ecx = *reinterpret_cast<const uint32_t*>(def);
            uint32_t type = *reinterpret_cast<const uint32_t*>(def + 4);
            if (type >= 4u) {
                type = 3u;
            }
            c.eax = 0x00542e7cu + type * 4u;
            switch (type) {
            case 0:
                gp4::call_regs(0x00542ece, c);
                break;
            case 1:
                gp4::call_regs(0x00542fbe, c);
                break;
            case 2:
                gp4::call_regs(0x005430ae, c);
                break;
            default:
                gp4::call_regs(0x0054319e, c);
                break;
            }
        }
        c.ecx = trace;
        if (c.edi != 0u) {
            const int32_t* def = reinterpret_cast<const int32_t*>(static_cast<uintptr_t>(c.edi));
            gp4::stdcall_<0x004fe670, int>(static_cast<int>(g_nDatalogGraph_TraceSampleCount), 100,
                                           def[3], def[2], def[4]);
        }
    }

    r->eax = c.eax;
    r->ebx = c.ebx;
    r->ecx = 4u;
    r->edx = c.edx;
    r->esi = c.esi;
    r->edi = c.edi;
    r->ebp = c.ebp;
    r->eflags = gp4::flags::merge(r->eflags, gp4::flags::sub32(4u, 4u));
}
GP4_IMPL(0x00542dfa, DatalogGraph_DrawLapTraces_EAXcolours_ESIlap,
         "regs(eax:ptr[0x40]:bytes, esi:ptr[0x200]:{*bytes, 0:u32[0..12]}) -> (eax, cf, pf, af, zf, sf, of); globals=layout=strtab_00542da8; gfields={0x00836c46*189/4:ptr[0x10]:{0:u8{=0x41,0x31,0x2d}, 1:u8{=0x41,0x32,0x42}, 2:u8{=0x43,0}}, 0x008310c0:i32[0..70000], 0x008310c4:u32{=0,100,1000,0xffffff38}, 0x008310cc:i32[0..7340032], 0x008310d0:u32{=0,100,1000,0xffffff38}, 0x0083137b:i32[-100..100], 0x0083137f:i32[-100..100], 0x008312d6:u8{=0,1}, 0x00831377*4/1:u8[0..24],0x008310ec*20/20:u32[0..15], 0x008310f0*20/20:u32[0..5], 0x008310f4*20/20:i32[-100..100], 0x008310f8*20/20:i32[-1000..1000], 0x008310fc*20/20:i32[-8388608..8388608]}")
