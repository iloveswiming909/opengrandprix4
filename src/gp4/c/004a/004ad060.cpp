#include <gp4/gp4.h>

// Measures a multi-line wide string: widest line into *width, summed line heights into *height.
// FUNCTION: GP4 0x004ad060
void __cdecl FUN_004ad060(uint16_t* text, float* width, float* height, int size) {
    float lineWidth;
    float lineHeight;
    *height = 0.0f;
    *width = 0.0f;
    gp4::thiscall_<0x00477980, int>(GP4_GLOBAL(void*, 0x00a64f38), GP4_GLOBAL(int, 0x00a64f4c), size, 0);
    uint16_t* newline;
    while ((newline = gp4::cdecl_<0x005dd9d5, uint16_t*>(text, 10)) != 0) {
        int length = newline - text;
        text[length] = 0;
        gp4::thiscall_<0x00477a60, void>(GP4_GLOBAL(void*, 0x00a64f38), text, GP4_GLOBAL(int, 0x00a64f4c), &lineWidth, &lineHeight);
        if (lineWidth > *width) {
            *width = lineWidth;
        }
        *height = lineHeight + *height + GP4_GLOBAL(float, 0x005f09d0);
        text[length] = 10;
        text = text + length + 1;
    }
    gp4::thiscall_<0x00477a60, void>(GP4_GLOBAL(void*, 0x00a64f38), text, GP4_GLOBAL(int, 0x00a64f4c), &lineWidth, &lineHeight);
    if (lineWidth > *width) {
        *width = lineWidth;
    }
    *height = lineHeight + *height + GP4_GLOBAL(float, 0x005f09d0);
    *width = *width + GP4_GLOBAL(float, 0x005f0628);
}
GP4_IMPL(0x004ad060, FUN_004ad060, "cdecl(ptr[0x40]:{0*6/2:u16{=0,10,0x20,0x41}}, ptr[8]:f32[-100..100], ptr[8]:f32[-100..100], i32[0..2]) -> void; gfields={0x00a64f38:ptr[0x40]:{0*3/4:ptr[0x470]:{0x24:f32{=1.0,3.0,640.0,0.3}, 0x28:f32{=1.0,7.0,480.0,0.1}, 0x68*0x101/4:nptr[0x20]:f32[-100..100]}}, 0x00a64f4c:u32{=0,1,2}}")
