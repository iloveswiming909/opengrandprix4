#include <gp4/gp4.h>

typedef int32_t(__stdcall* CoCreateInstance_t)(const void* rclsid, void* outer, uint32_t ctx, const void* riid, void** out);
typedef int32_t(__stdcall* M98)(void*, void*, int);
typedef uint32_t(__stdcall* ReleaseFn)(void*);

// Walks the four 16-byte GUIDs at 0x00b1b828; for the one equal to the first argument it creates the COM
// object (CLSID 0x005f6390, IID 0x005f63a0), calls vtable slot +0x98 with the second argument, releases it
// and records in the flag array at 0x00b1bb74 whether the matched entry is one of the first two GUIDs.
// FUNCTION: GP4 0x00506c40
int __stdcall DirectPlay_CreateForGuid(const uint32_t* guid, void* arg, int, int, int, int) {
    void* obj;
    int index = 0;
    for (uint32_t* entry = &GP4_ARRAY(uint32_t, 0x00b1b828)[0]; reinterpret_cast<uintptr_t>(entry) < 0x00b1b868;
         entry += 4, index++) {
        if (entry[0] == guid[0] && entry[1] == guid[1] && entry[2] == guid[2] && entry[3] == guid[3]) {
            if (GP4_IAT(CoCreateInstance_t, 0x005f03f8)(&GP4_ARRAY(uint8_t, 0x005f6390)[0], nullptr, 1,
                                                       &GP4_ARRAY(uint8_t, 0x005f63a0)[0], &obj) < 0) {
                return 0;
            }
            void** vtbl = *reinterpret_cast<void***>(obj);
            if (reinterpret_cast<M98>(vtbl[0x98 / 4])(obj, arg, 0) < 0) {
                if (obj != nullptr) {
                    reinterpret_cast<ReleaseFn>((*reinterpret_cast<void***>(obj))[2])(obj);
                }
                return 1;
            }
            if (obj != nullptr) {
                reinterpret_cast<ReleaseFn>((*reinterpret_cast<void***>(obj))[2])(obj);
                obj = nullptr;
            }
            if (entry == reinterpret_cast<uint32_t*>(0x00b1b838) || entry == reinterpret_cast<uint32_t*>(0x00b1b828)) {
                GP4_ARRAY(uint8_t, 0x00b1bb74)[index] = 0;
            } else {
                GP4_ARRAY(uint8_t, 0x00b1bb74)[index] = 1;
            }
        }
    }
    return 1;
}
GP4_IMPL(0x00506c40, DirectPlay_CreateForGuid, "stdcall(ptr[16]:{0:u32{=1,2,3}, 4:u32{=0}, 8:u32{=0}, 12:u32{=0}}, ptr[0x40]:bytes, i32, i32, i32, i32) -> i32; gfields={0x00b1b828*4/16:u32{=1,2,3}, 0x00b1b82c*4/16:u32{=0}, 0x00b1b830*4/16:u32{=0}, 0x00b1b834*4/16:u32{=0}}")
