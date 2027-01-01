#include <gp4/gp4.h>

#pragma pack(push, 1)
struct DatalogChannelDef {
    uint32_t Column00;
    uint32_t SampleType04;  // 0 u8, 1 s8, 2 u16, 3 and up s16
    int32_t Unknown08[3];
};
#pragma pack(pop)

#define g_dwDatalogGraph_TraceColoursPtr GP4_GLOBAL(uint32_t**, 0x008312d7)
#define g_nDatalogGraph_TraceSampleCount GP4_GLOBAL(uint32_t, 0x008312db)
#define g_dwDatalogGraph_TraceSamplesPtr GP4_GLOBAL(uint8_t*, 0x008312e3)
#define g_abDatalogGraph_SelectedChannels_4 GP4_ARRAY(uint8_t, 0x00831377)
#define g_anDatalogChan_Defs_21x5 GP4_ARRAY(DatalogChannelDef, 0x008310d8)

// Prints one lap's traces for the four selected datalog channels: eax points to four pen handles'
// addresses, esi to the lap (sample count, samples from +0x20). Channel 0 means none; numbers
// above 20 are read as 20.
// FUNCTION: GP4 0x005443a1
void __cdecl PerfPrint_DrawLapTraces_EAXpens_ESIlap(gp4::Regs* r) {
    g_dwDatalogGraph_TraceColoursPtr = (uint32_t**)r->eax;
    g_nDatalogGraph_TraceSampleCount = *(const uint32_t*)r->esi;
    g_dwDatalogGraph_TraceSamplesPtr = (uint8_t*)(r->esi + 0x20);

    gp4::Regs s = *r;  // callers read what the last trace leaves in ebx, esi, edi and ebp
    for (int trace = 0; trace < 4; trace++) {
        s.esi = (uint32_t)g_dwDatalogGraph_TraceColoursPtr;
        gp4::stdcall_<0x00546654, void>(*g_dwDatalogGraph_TraceColoursPtr[trace]);

        uint32_t channel = g_abDatalogGraph_SelectedChannels_4[trace];
        if (channel > 20) channel = 20;
        s.edi = channel;
        if (channel == 0) continue;

        const DatalogChannelDef* def = &g_anDatalogChan_Defs_21x5[channel];
        s.esi = (uint32_t)g_dwDatalogGraph_TraceSamplesPtr;
        s.edi = (uint32_t)def;
        s.ecx = def->Column00;
        switch (def->SampleType04) {
        case 0: gp4::call_regs(0x00544446, s); break;
        case 1: gp4::call_regs(0x0054450f, s); break;
        case 2: gp4::call_regs(0x005445d8, s); break;
        default: gp4::call_regs(0x005446a1, s); break;
        }
    }
    *r = s;
}
GP4_IMPL(0x005443a1, PerfPrint_DrawLapTraces_EAXpens_ESIlap,
    "regs(eax:ptr[0x10]:{0*4/4:ptr[4]:bytes}, esi:ptr[0x200]:{*bytes, 0:u32[0..6]}) -> (ebx, esi, edi, ebp); "
    "gfields={0x00831377*4/1:u8{=0,1,2,3,4,5,20,21,255}, 0x008310d8*21/0x14:u32[0..26], 0x008310dc*21/0x14:u32{=0,1,2,3,4,9}, "
    "0x008310e0*21/0x14:i32[-16..16], 0x008310e4*21/0x14:i32[-300..300], 0x008310e8*21/0x14:i32[-7000000..7000000], "
    "0x008310c0:i32[0..1000], 0x008310c4:i32{=0,1,7,100}, 0x008310cc:i32[-1000..1000], 0x008310d0:i32{=0,65536,1000000}, "
    "0x0083153b:i32[-1000..1000], 0x00831543:i32[0..1000], 0x00831547:i32[-1000..1000], 0x0083154f:i32[0..1000], "
    "0x0083137b:i32[-16..16], 0x0083137f:i32[-16..16], 0x007ab53c:u8{=0,1}, 0x00b1bfa4:u32{=0,0x1234}}")
