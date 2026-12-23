#include <gp4/gp4.h>

// Ends the text capture (index 0x00669ed8 back to -1): terminates the capture buffer 0x00aa2e50, converts it into
// a local copy with 0x004fdd40 and hands the copy to 0x005b4b50 for the value 0x005b4d40 reads from the control
// selected by 0x00aa3574, when that value is set.
// FUNCTION: GP4 0x004fd770
void __cdecl FUN_004fd770() {
    char buffer[0x100];
    const int32_t index = GP4_GLOBAL(int32_t, 0x00669ed8);
    GP4_GLOBAL(int32_t, 0x00669ed8) = -1;
    GP4_ARRAY(char, 0x00aa2e50)[index] = 0;
    gp4::stdcall_<0x004fdd40, void>(GP4_ARRAY(const char, 0x00aa2e50), buffer, 0x100, 1);
    const int32_t control = *gp4::cdecl_<0x005b4d40, int32_t*>(GP4_GLOBAL(int32_t, 0x00aa3574));
    if (control != 0) {
        gp4::cdecl_<0x005b4b50, void>(control, buffer);
    }
}
GP4_IMPL(0x004fd770, FUN_004fd770, "cdecl() -> void; gfields={0x00669ed8:u32[0..0x3f], 0x00aa2e50*0x40/1:u8{=0x41,0x42,0x20,0x14,0x0a,0}, 0x00aa3574:u32[0..3], 0x009ed8d0:u8{=0,1,2,3}, 0x009ed8d1*3/1:u8{=0}, 0x00b2dd0c:ptr[0x2800]:bytes, 0x00b3d52c*4/4:ptr[0x80]:{0:ptr[0x80]:{0x5c:u32{=0x005cada0}}, 0x30:i32{=0,1}}, 0x00b471c4:ptr[0x100]:{0x10*57/4:ptr[0x60]:{0:u32{=0x005fa5b8}, 4:u32{=3,3,5}, 8:i32[0..7], 0x18:i32[0..8], 0x20:i32[-1..4], 0x24:ptr[0x40]:bytes, 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}}}")
