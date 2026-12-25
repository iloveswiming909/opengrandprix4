#include <gp4/gp4.h>

// Rescans the file dialog's current folder into its list (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x0052e589
void __cdecl FileDlg_RescanFolder(gp4::Regs* r) {
    gp4::call_regs(0x0052e58f, *r);
}
GP4_IMPL(0x0052e589, FileDlg_RescanFolder, "regs() -> (eax, ebx, ecx, edx, esi, edi, cf, pf, af, zf, sf, of); globals=fuzz:i32+layout=script_all_00835846; gfields={0x00826d11:ptr[0x80]:{0x44:i32{=-100,0,0x20}, 0x48:i32{=0x20,100,200}, 0x53:u8{=0,0xff}, 0x54:u8{=0,0xff}, 0x56:u8{=0,0xff}}, 0x00826cd6:u8{=0,0xff}, 0x00826cd2:u32{=0,1,3}, 0x00826dbe*32/1:u8{=0x3f,0x3f,0x3f,0x74},0x00a562e9:u8{=0}, 0x00b2cefc:u32{=0,1}, 0x00b2cf04:u32{=0,0x1234}, 0x00826b6c:ptr[0x4000]:bytes, 0x007ab184:u8{=0,1}, 0x0081ea08*26/1:u8{=0,0,1,2,3}, 0x0081e7f2:u8{=0x43,0x63,0x64,0x7a,0x30}, 0x00845192:ptr[8]:{0:ptr[8]:{0:ptr[8]:{0:ptr[8]:{0:ptr[8]:{0:ptr[8]:{0:ptr[8]:{0:ptr[8]:{0:ptr[8]:{0:ptr[8]:{0:ptr[8]:{0:ptr[8]:{0:ptr[0x40]:{*bytes, 0:u32{=0}, 0xe:ptr[8]:bytes, 0x16:u32{=0x53b297,0x53ddba}, 0x1e:u8{=0,1}, 0x1f:u8{=0,0x40}, 0x26:ptr[16]:bytes}}}}}}}}}}}}}}; emu=skip:win32 PeekMessageA")
