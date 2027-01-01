#include <gp4/gp4.h>
#include <gp4/flags.h>

static const uint32_t kErrorCode = 0x00824566;         // g_bFileIO_ErrorCode
static const uint32_t kBuffer = 0x008914e8;            // g_dwTrackFile_RawBufferPtr
static const uint32_t kOpenFileSize = 0x0081ea30;      // g_dwFileIO_OpenFileSize
static const uint32_t kMaxTrackFileBytes = 200000;

// Loads the data file of track eax (circuits\\f1ctNN.dat, or s1ctNN.dat) and checks its checksums. With a link both
// machines must have read theirs. On an error the player is asked to retry; CF set when they give up.
// FUNCTION: GP4 0x00536a48
void __cdecl TrackFile_LoadCircuitDat_CF(gp4::Regs* r)
{
    GP4_GLOBAL(uint32_t, 0x00829418) = r->eax;  // g_nTrackFile_LoadTrackIndex
    GP4_GLOBAL(uint8_t, 0x0082941c) = 1;
    for (;;) {
        r->eax = GP4_GLOBAL(uint8_t, 0x0082941c);
        gp4::call_regs(0x005367d8, *r);  // FileDir_SetCwdForInstallLevel_RetryCD_CF
        r->ecx = GP4_GLOBAL(uint32_t, 0x00829418);
        const bool originalNames = GP4_GLOBAL(uint8_t, 0x007ad817) == 0;  // g_bTrackFile_UseS1ctNames
        r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic8(GP4_GLOBAL(uint8_t, 0x007ad817)));
        r->esi = originalNames ? 0x0082941du : 0x00829582u;  // name lists, one entry per track
        gp4::call_regs(0x0054d0ac, *r);  // StrList_SkipEntries_ESI
        r->edi = GP4_GLOBAL(uint32_t, kBuffer);
        r->ecx = kMaxTrackFileBytes;
        gp4::call_regs(0x005364c5, *r);  // File_ReadWholeFileToBuffer_CF
        if (!(r->eflags & gp4::flags::CF)) {
            r->esi = GP4_GLOBAL(uint32_t, kBuffer);
            r->ecx = GP4_GLOBAL(uint32_t, kOpenFileSize);
            GP4_GLOBAL(uint32_t, 0x00829290) = r->ecx;  // g_dwTrackFile_SizeBytes
            gp4::call_regs(0x0053648e, *r);             // File_VerifyTrailingChecksums_CF
            r->edi = GP4_GLOBAL(uint32_t, kBuffer) + GP4_GLOBAL(uint32_t, kOpenFileSize);
            gp4::call_regs(0x00536b09, *r);  // TrackFile_RemovedPostLoadStep_RetStub
        }

        if (GP4_GLOBAL(uint8_t, 0x007aafd3) == 0xff) {  // g_bNetLink_IsConnected
            gp4::call_regs(0x0054a268, *r);             // NetLink_ExchangeFileResultWithPartner_Cmd13
            const uint8_t ownError = GP4_GLOBAL(uint8_t, kErrorCode);
            const uint8_t anyError = ownError | GP4_GLOBAL(uint8_t, 0x00824567);  // g_bNetLink_PartnerFileResultCode
            // The original tests the combined code twice, so an error of the partner alone keeps code 0 here.
            r->eax = (r->eax & 0xffffff00u) | anyError;
        }
        if (GP4_GLOBAL(uint8_t, kErrorCode) == 0) {
            r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(0u));
            return;
        }

        r->eax = 0x3d;                   // the file error message with a retry button
        gp4::call_regs(0x00531f9c, *r);  // DispatchCommand_ByOpcodeTable
        if (r->eax != 0) {
            GP4_GLOBAL(uint16_t, 0x007a93e4) = 0x8000;  // g_wMenuOp_ResultFlags: cancelled
            r->eflags = gp4::flags::merge(r->eflags, gp4::flags::logic32(r->eax)) | gp4::flags::CF;
            return;
        }
    }
}
GP4_IMPL(0x00536a48, TrackFile_LoadCircuitDat_CF, "regs(eax:u32[0..15], ebx:u32, ecx:u32, edx:u32, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x5364c5+0x54a268+0x53c8c8+0x53c8af; gfields={0x0081ea40:u32{=0,0,1}, 0x007aafd3:u8{=0xff,0xff,0,1}, 0x00a562e9:u8{=0}, 0x008293ec:u32{=0xffffffff,0,1}, 0x008293f4:u32[0..0x3ff], 0x008293f8:u32[0..0x3ff], 0x0081ea08*26/1:u8{=0,1,2,3,4,6,7,8,9,10,11,12,13,14,15,5}, 0x008914e8:ptr[0x100]:u8{=0}, 0x007ad817:u8{=0,0,1}, 0x00829418:u32, 0x007ad894:u32[0..16], 0x00824566:u8{=0,1}, 0x00824567:u8{=0,6}}")
