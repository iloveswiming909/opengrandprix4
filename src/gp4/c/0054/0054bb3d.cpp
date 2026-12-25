#include <gp4/gp4.h>
#include <gp4/flags.h>

static void RestoreGprs(gp4::Regs& c, const gp4::Regs& saved) {
    c.eax = saved.eax;
    c.ebx = saved.ebx;
    c.ecx = saved.ecx;
    c.edx = saved.edx;
    c.esi = saved.esi;
    c.edi = saved.edi;
    c.ebp = saved.ebp;
}

static void LogInstallLevel(gp4::Regs& c) {
    c.eax = GP4_GLOBAL(uint8_t, 0x008339ae);
    const gp4::Regs pushed = c;
    c.esi = 0x008337c7u;
    c.edi = 0x00823100u;
    gp4::call_regs(0x0054d7c0, c);
    c.eax = pushed.eax;
    c.ebx &= 0xffff00ffu;
    gp4::call_regs(0x0054642c, c);
    GP4_FIELD(uint8_t, c.edi, 0) = 0x0du;
    GP4_FIELD(uint8_t, c.edi, 1) = 0x0au;
    GP4_FIELD(uint8_t, c.edi, 2) = 0u;
    c.esi = 0x00823100u;
    gp4::call_regs(0x005373bf, c);
    RestoreGprs(c, pushed);
}

static void LogThreadId(gp4::Regs& c, uint32_t id, uint32_t label) {
    c.eax = id;
    const gp4::Regs pushed = c;
    c.esi = label;
    c.edi = 0x00823100u;
    gp4::call_regs(0x0054d7c0, c);
    c.eax = pushed.eax;
    gp4::call_regs(0x00546256, c);
    GP4_FIELD(uint8_t, c.edi, 0) = 0x68u;
    GP4_FIELD(uint8_t, c.edi, 1) = 0x0du;
    GP4_FIELD(uint8_t, c.edi, 2) = 0x0au;
    GP4_FIELD(uint8_t, c.edi, 3) = 0u;
    c.esi = 0x00823100u;
    gp4::call_regs(0x005373bf, c);
    RestoreGprs(c, pushed);
}

// Start-up orchestration of the game core. The helper routines are register-threaded exactly as in the
// original: most are hand-written assembly routines, and several consume or produce flags as well as GPRs.
// The three pushal logging blocks restore only the GPRs; flags and x87 state remain those of the last call.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x0054bb3d
void __cdecl GameStartup_InitAllSubsystems_RetOk(gp4::Regs* r) {
    gp4::Regs c = *r;
    c.st_in = 0;
    c.st_out = 0;

    gp4::call_regs(0x0052f933, c);
    gp4::call_regs(0x0052ac8f, c);
    gp4::call_regs(0x0054beac, c);
    gp4::call_regs(0x0054e59e, c);

    bool completed = false;
    if ((c.eflags & gp4::CF) == 0u) {
        gp4::call_regs(0x005372de, c);
        gp4::call_regs(0x0054bf31, c);
        gp4::call_regs(0x0054c746, c);
        gp4::call_regs(0x00537470, c);
        gp4::call_regs(0x00538282, c);
        gp4::call_regs(0x00537e90, c);
        gp4::call_regs(0x0053871d, c);
        gp4::call_regs(0x00549d81, c);
        c.eax = 0u;
        gp4::call_regs(0x00549d26, c);
        gp4::call_regs(0x00531af3, c);
        gp4::call_regs(0x00539ecc, c);
        gp4::call_regs(0x00541e38, c);
        gp4::call_regs(0x00528114, c);
        gp4::call_regs(0x00534a9a, c);
        gp4::call_regs(0x0054faf7, c);
        gp4::call_regs(0x0053edda, c);

        LogInstallLevel(c);

        gp4::call_regs(0x00527cd7, c);
        gp4::call_regs(0x005370bd, c);
        bool cdFailed = false;
        for (;;) {
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic32(c.eax));
            if (c.eax != 0u) break;
            c.eax = 0x30du;
            gp4::call_regs(0x00527f80, c);
            gp4::call_regs(0x005369ae, c);
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic32(c.eax));
            if (c.eax != 0u) {
                cdFailed = true;
                break;
            }
            gp4::call_regs(0x005370bd, c);
        }

        if (!cdFailed) {
            gp4::call_regs(0x00509f00, c);
            c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic32(c.eax));
            bool audioFailed = false;
            if (c.eax != 0u) {
                gp4::call_regs(0x00518a9a, c);
                gp4::call_regs(0x005ae9a0, c);
                c.eflags = gp4::flags::merge(c.eflags, gp4::flags::logic32(c.eax));
                if (c.eax == 0u) {
                    audioFailed = true;
                } else {
                    gp4::call_regs(0x005ae9a0, c);
                }
            }

            if (!audioFailed) {
                gp4::call_regs(0x00504760, c);

                uint8_t intro = GP4_GLOBAL(uint8_t, 0x0081d424);
                c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(intro, 0xffu));
                gp4::call_regs(0x0052f5f1, c);
                gp4::call_regs(0x00478120, c);
                gp4::call_regs(0x0053162a, c);
                gp4::call_regs(0x0052f922, c);
                gp4::call_regs(0x00530012, c);
                gp4::call_regs(0x0054ca5e, c);
                gp4::call_regs(0x0054c164, c);
                gp4::call_regs(0x00507a20, c);
                gp4::call_regs(0x0054481f, c);

                intro = GP4_GLOBAL(uint8_t, 0x0081d424);
                c.eflags = gp4::flags::merge(c.eflags, gp4::flags::sub8(intro, 0xffu));
                if (intro != 0xffu) {
                    gp4::call_regs(0x0054c159, c);
                }
                gp4::call_regs(0x005347f9, c);
                gp4::call_regs(0x0054851d, c);

                LogThreadId(c, GP4_GLOBAL(uint32_t, 0x00b1c7e8), 0x008337d7u);
                LogThreadId(c, GP4_GLOBAL(uint32_t, 0x00b1c8b8), 0x008337ecu);
                LogThreadId(c, GP4_GLOBAL(uint32_t, 0x00b1c884), 0x00833801u);
                completed = true;
            }
        }
    }

    c.eax = completed ? 1u : 0u;
    GP4_GLOBAL(uint8_t, 0x007a8e0e) = 0u;
    r->eax = c.eax;
    r->ecx = c.ecx;
    r->edx = c.edx;
}
GP4_IMPL(0x0054bb3d, GameStartup_InitAllSubsystems_RetOk, "regs() -> (eax, ecx, edx); gfields={0x0081d424:u8{=0xff,0xff,0,1}, 0x008339ae:u8{=0,1,2,0xff}, 0x00b1c7e8:u32, 0x00b1c884:u32, 0x00b1c8b8:u32}; emu=skip:win32 GetSystemInfo")
