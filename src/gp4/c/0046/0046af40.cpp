#include <gp4/gp4.h>

#define DAT_00a03608 GP4_GLOBAL(int, 0x00a03608)
#define DAT_00a03a1c GP4_GLOBAL(uint32_t, 0x00a03a1c)
#define DAT_00a03a20 GP4_GLOBAL(char*, 0x00a03a20)
#define DAT_00a05c28 GP4_GLOBAL(int, 0x00a05c28)
#define DAT_00a05c30 GP4_GLOBAL(int, 0x00a05c30)
#define DAT_00a05c3c GP4_GLOBAL(uint32_t, 0x00a05c3c)

// FUNCTION: GP4 0x0046af40
int __stdcall AssetFileExists(char* path, int flags)
{
    for (int i = 0; i < 19; i++) {
        char* slash = gp4::cdecl_<0x005db3d0, char*>(path, '\\');
        if (slash != nullptr &&
            gp4::cdecl_<0x005dc930, int>(slash + 1, GP4_ARRAY(char*, 0x0063f740)[i]) == 0) {
            int counter = DAT_00a05c30;
            DAT_00a05c28 = 0;
            DAT_00a05c30 = counter + 1;
            goto fallback;
        }
    }
    if (DAT_00a05c28 != 0) {
        if (flags != 0) {
            return -1;
        }
        char* name = path;
        if (gp4::cdecl_<0x005eb150, int>(path, GP4_ARRAY(char, 0x00a03612), DAT_00a03608 - 2) == 0) {
            name = path + DAT_00a03608 - 1;
        }
        uint32_t count = DAT_00a03a1c;
        if (count != 0) {
            uint32_t index = DAT_00a05c3c;
            uint32_t tried = 0;
            for (;;) {
                if (index >= count) {
                    index = 0;
                }
                if (gp4::cdecl_<0x005dc930, int>(name, DAT_00a03a20 + index * 0x88) == 0) {
                    DAT_00a05c3c = index;
                    if (DAT_00a03a20 + index * 0x88 == nullptr) {
                        return -1;
                    }
                    return 0;
                }
                count = DAT_00a03a1c;
                index++;
                tried++;
                if (tried >= count) {
                    break;
                }
            }
        }
        return -1;
    }
fallback:
    int result = gp4::cdecl_<0x005dc8e2, int>(path, flags);
    if (DAT_00a05c30 != 0) {
        DAT_00a05c30 = DAT_00a05c30 - 1;
        if (DAT_00a05c30 == 0) {
            DAT_00a05c28 = 1;
        }
    }
    return result;
}
GP4_IMPL(0x0046af40, AssetFileExists, "stdcall(ptr[0x40]:{0:u8{0x41,0x42,0x5c},1:u8{0x41,0x42,0x5c,0x00},2:u8{0x41,0x5c,0x00},3:u8{0x41,0x00}}, u32{=0,1,2}) -> i32; gfields={0x00a03608:u32{=2,3},0x00a03612:u8{=0x41},0x00a03a1c:u32{=0,1,2,3},0x00a03a20:ptr[0x198]:{0:u8{=0x41},0x88:u8{=0x42}},0x00a05c28:u32{=0,1},0x00a05c30:u32{=0,1,2},0x00a05c3c:u32{=0,1,2,3,7}}")
