#include <gp4/gp4.h>

// Runs one sound/music command record: a word type, a word id and up to three dwords. Returns 1 when
// there is no audio driver at [[this+0x74]+0x238] (or it has no sound manager), else 0.
// FUNCTION: GP4 0x004d1470
int __fastcall FUN_004d1470(uint8_t* self, void* /*edx*/, uint16_t* command) {
    typedef void(__fastcall * Slot3_t)(void* obj, void* edx, float a, float b, float c);
    typedef void*(__fastcall * Slot0_t)(void* obj, void* edx);
    typedef void(__fastcall * Delete_t)(void* obj, void* edx, int flags);
    typedef int(__stdcall * BinkSetSoundSystem_t)(void* open, void* param);

    uint8_t* const driver = *(uint8_t**)(*(uint8_t**)(self + 0x74) + 0x238);
    if (driver == nullptr) {
        return 1;
    }
    void* const sounds = *(void**)(driver + 8);
    if (sounds == nullptr) {
        return 1;
    }
    const uint32_t high = (uint32_t)driver & 0xffff0000u;
    const uint32_t* const data = (const uint32_t*)(command + 2);
    switch (command[0]) {
    case 1:
        gp4::thiscall_<0x005a7770, int>(sounds, (uint32_t)command[1]);
        break;
    case 2:
        gp4::thiscall_<0x005a77a0, int>(sounds, high | command[1]);
        break;
    case 3:
        gp4::thiscall_<0x005a7580, int>(sounds, high | command[1], (uint32_t)(data[0] == 1));
        break;
    case 4:
        gp4::thiscall_<0x005a7540, int>(sounds, high | command[1], data[0]);
        break;
    case 5:
        gp4::thiscall_<0x005a76c0, int>(sounds, high | command[1], (uint32_t) * (const uint16_t*)data);
        break;
    case 6:
        gp4::thiscall_<0x005a7680, int>(sounds, high | command[1], (uint32_t)(data[0] == 1));
        break;
    case 7:
        gp4::thiscall_<0x005a7420, int>(sounds, (data[0] & 0xffff0000u) | command[1], *(const float*)data[0],
                                        *(const float*)data[1], *(const float*)data[2]);
        break;
    case 8:
        gp4::thiscall_<0x005a7460, int>(sounds, (uint32_t)command[1], high | *(const uint16_t*)data);
        break;
    case 9:
        ((Slot3_t)(*(uint32_t**)driver)[0xf8 / 4])(driver, nullptr, *(const float*)data[0], *(const float*)data[1],
                                                  *(const float*)data[2]);
        break;
    case 10:
        gp4::thiscall_<0x005a75c0, int>(sounds, (uint32_t)command[1], (float)(int32_t)data[0],
                                        (float)(int32_t)data[1]);
        break;
    case 11:
        if (self[0x68] == 0) {
            gp4::thiscall_<0x004d2150, int>(self);
        }
        break;
    case 12:
        if (self[0x68] == 1) {
            self[0x68] = 0;
            if (*(void**)(self + 0x6c) != nullptr) {
                *(int*)(self + 0x7c) = gp4::thiscall_<0x005ab3c0, int>(*(void**)(self + 0x6c));
                gp4::thiscall_<0x005aa600, int>(*(void**)(self + 0x6c));
                void* const stream = *(void**)(self + 0x6c);
                if (stream != nullptr) {
                    ((Delete_t)(*(uint32_t**)stream)[0])(stream, nullptr, 1);
                }
                *(void**)(self + 0x6c) = nullptr;
            }
        }
        break;
    case 13:
        if (self[0x68] == 1) {
            if (*(void**)(self + 0x6c) != nullptr && data[0] != 10000) {
                gp4::thiscall_<0x005aad10, int>(*(void**)(self + 0x6c), (uint32_t)(uint16_t)(data[0] + 600));
            }
        } else if (*(void**)(self + 0x6c) == nullptr && data[0] != 10000 && self[0x80] == 1) {
            self[0x80] = 0;
            gp4::thiscall_<0x004d2150, int>(self);
            if (*(void**)(self + 0x6c) != nullptr) {
                gp4::thiscall_<0x005aad10, int>(*(void**)(self + 0x6c), (uint32_t) * (const uint16_t*)data);
            }
        }
        break;
    case 17: {
        void* const device = ((Slot0_t)(*(uint32_t**)driver)[0x50 / 4])(driver, nullptr);
        GP4_IAT(BinkSetSoundSystem_t, 0x005f03cc)(GP4_IAT(void*, 0x005f03c0), device);
        break;
    }
    }
    return 0;
}
GP4_IMPL(0x004d1470, FUN_004d1470, "thiscall(ptr[0x84]:{*bytes, 0x68:u8{=0,0,1,2}, 0x6c:u32{=0,0,0xa70000}, 0x74:ptr[0x23c]:{0x238:nptr[0x10]:{0:u32{=0x005f9c80}, 8:u32{=0xa70500,0xa70500,0xa70500,0}}}, 0x80:u8{=0,1}}, u32{=0xa70400,0xa70420,0xa70420,0xa70440,0xa70440}) -> i32; gfields={0x00a70000:u32{=0x005f9c08}, 0x00a70300*3/4:f32, 0x00a70400:u16{=7,9}, 0x00a70402:u16, 0x00a70404:u32{=0xa70300}, 0x00a70408:u32{=0xa70304}, 0x00a7040c:u32{=0xa70308}, 0x00a70420:u16{=0,1,2,3,4,5,6,8,10,17,17,18}, 0x00a70422:u16, 0x00a70424:u32{=1,0,0x12345}, 0x00a70428:u32, 0x00a70440:u16{=11,12,13,13,13}, 0x00a70442:u16, 0x00a70444:u32{=0x2710,0,5,0x12345}}; model=0x5a7770+0x5a77a0+0x5a7580+0x5a7540+0x5a76c0+0x5a7680+0x5a7420+0x5a7460+0x5a75c0+0x5aad10+0x4d2150+0x5ab3c0+0x5aa600+0x5aa470+0x5ad380+0x5b3b20")
