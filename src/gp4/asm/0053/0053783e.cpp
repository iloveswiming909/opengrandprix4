#include <gp4/gp4.h>
#include <gp4/flags.h>

struct MemBlock {
    uint32_t size;
    uint32_t name;
    uint32_t flags;
    uint8_t unknown0c;
    uint8_t state;
    uint8_t unknown0e[2];
    uint32_t allocated;
    uint32_t handle;
};
enum { kSizeFromFile = 0x1000, kLoadFile = 0x2000, kFailed = 0x8000, kInUse = 0x80, kRetry = 4 };

static __declspec(noinline) bool Failed(const gp4::Regs* r) { return (r->eflags & gp4::flags::CF) != 0; }

// Allocates the block of the descriptor edx and loads its file into it. Without memory the player can try again; the
// original passes the first characters of the texts to the message box instead of the texts, and as it pushes them as 16-bit
// values, its stack is wrong afterwards: a retry crashes there. Returns CF set when the file could not be read.
// FUNCTION: GP4 0x0053783e
void __cdecl MemBlocks_AllocBlock_EDX_CF(gp4::Regs* r)
{
    gp4::Regs regs = *r;
    MemBlock* const block = reinterpret_cast<MemBlock*>(r->edx);
    for (;;) {
        regs.edx = r->edx;
        if (block->flags & kSizeFromFile) {
            gp4::call_regs(0x005379b7, regs);  // MemBlocks_QueryFileSizeIntoDesc_EDX_CF
            if (Failed(&regs)) break;
        }
        const uint32_t handle = gp4::stdcall_<0x005a48d0, uint32_t>(0u, block->size);  // GlobalAlloc
        if (handle != 0) {
            block->handle = handle;
            block->allocated = block->size;
            block->state |= kInUse;
            if (block->flags & kLoadFile) {
                gp4::call_regs(0x00537a49, regs);  // MemBlocks_LoadFileIntoBlock_EDX_CF
                if (Failed(&regs)) break;
            }
            r->eflags &= ~gp4::flags::CF;
            return;
        }
        block->flags |= kFailed;
        // "Error", "Memory allocation failed"
        const uint32_t box[2] = {GP4_GLOBAL(uint8_t, 0x008297ca), GP4_GLOBAL(uint8_t, 0x008297c4) << 16};
        gp4::call_regs_stdcall(0x0054c27d, regs, box);  // WinMsgBox_RetryCancelWarning_TextCaption
        if (regs.eax != kRetry) {
            gp4::call_regs(GP4_GLOBAL(uint32_t, 0x008334d7), regs);  // g_dwFatalError_JumpTarget, does not return
            break;
        }
    }
    r->eflags |= gp4::flags::CF;
}
GP4_IMPL(0x0053783e, MemBlocks_AllocBlock_EDX_CF, "regs(eax:u32, ebx:u32, ecx:u32, edx:ptr[0x18]:{0:u32[0..0x10000], 4:u32, 8:u32{=0,0x1000,0x2000,0x3000,0x3001}, 0xc:u32, 0x10:u32, 0x14:u32}, esi:u32, edi:u32, ebp:u32) -> (eax, ebx, ecx, edx, esi, edi, ebp, cf, pf, af, zf, sf, of); globals=layout=texttable_00835846+surfcopy_00549d55; model=0x5379b7+0x537a49+0x54c27d+0x5a48d0")
