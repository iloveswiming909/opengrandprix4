#include <gp4/gp4.h>
#include <string.h>

typedef void*(__fastcall* LoadFn_004d6e30)(void* self, void* edx, const void* archive, const char* name);
typedef void(__fastcall* DeleteFn_004d6e30)(void* self, void* edx, int32_t flags);

static __forceinline void* LoadFile_004d6e30(void* loader, const char* name) {
    void** vtable = *reinterpret_cast<void***>(loader);
    return reinterpret_cast<LoadFn_004d6e30>(vtable[1])(loader, nullptr, GP4_ARRAY(const uint8_t, 0x009fb2d4), name);
}

static __forceinline void DeleteBank_004d6e30(void* bank) {
    void** vtable = *reinterpret_cast<void***>(bank);
    reinterpret_cast<DeleteFn_004d6e30>(vtable[0])(bank, nullptr, 1);
}

// Loads the sample banks through the object's loader slot (+4): the game sounds (kept at +0x248), then,
// for the language named at +0x260 (+0x15), the radio and pit-problem banks, whose voices are moved into
// the game bank (20 voices to 70, 15 voices to 180) before the two banks are deleted. Finally the game
// bank is handed to the driver (+0x238) and "mix.bin" is loaded through the object at +0x244.
// FUNCTION: GP4 0x004d6e30
void __fastcall FUN_004d6e30(uint8_t* self, void* /*edx*/) {
    *reinterpret_cast<void**>(self + 0x248) =
        LoadFile_004d6e30(self, GP4_ARRAY(const char, 0x00660718));

    const uint8_t* settings = *reinterpret_cast<const uint8_t**>(self + 0x260);
    if (settings != nullptr) {
        const char* language = reinterpret_cast<const char*>(settings + 0x15);
        void* radio;
        void* pitProblem;
        if (memcmp(language, GP4_ARRAY(const char, 0x0064a5a0), 8) == 0) {
            radio = LoadFile_004d6e30(self, GP4_ARRAY(const char, 0x00660700));
            pitProblem = LoadFile_004d6e30(self, GP4_ARRAY(const char, 0x006606e4));
        } else if (memcmp(language, GP4_ARRAY(const char, 0x0064a594), 9) == 0) {
            radio = LoadFile_004d6e30(self, GP4_ARRAY(const char, 0x006606cc));
            pitProblem = LoadFile_004d6e30(self, GP4_ARRAY(const char, 0x006606b0));
        } else if (memcmp(language, GP4_ARRAY(const char, 0x0064a58c), 8) == 0) {
            radio = LoadFile_004d6e30(self, GP4_ARRAY(const char, 0x00660698));
            pitProblem = LoadFile_004d6e30(self, GP4_ARRAY(const char, 0x0066067c));
        } else if (memcmp(language, GP4_ARRAY(const char, 0x0064a578), 8) == 0) {
            radio = LoadFile_004d6e30(self, GP4_ARRAY(const char, 0x00660664));
            pitProblem = LoadFile_004d6e30(self, GP4_ARRAY(const char, 0x00660648));
        } else if (memcmp(language, GP4_ARRAY(const char, 0x0064a580), 9) == 0) {
            radio = LoadFile_004d6e30(self, GP4_ARRAY(const char, 0x00660630));
            pitProblem = LoadFile_004d6e30(self, GP4_ARRAY(const char, 0x00660614));
        } else if (memcmp(language, GP4_ARRAY(const char, 0x00660608), 10) == 0) {
            radio = LoadFile_004d6e30(self, GP4_ARRAY(const char, 0x006605f0));
            pitProblem = LoadFile_004d6e30(self, GP4_ARRAY(const char, 0x006605d4));
        } else if (memcmp(language, GP4_ARRAY(const char, 0x006605cc), 7) == 0) {
            radio = LoadFile_004d6e30(self, GP4_ARRAY(const char, 0x006605b4));
            pitProblem = LoadFile_004d6e30(self, GP4_ARRAY(const char, 0x00660598));
        } else {
            radio = nullptr;
            pitProblem = nullptr;
        }

        uint32_t mover[2];
        gp4::thiscall_<0x005b0ed0, int>(mover);
        if (radio != nullptr) {
            gp4::thiscall_<0x005b17b0, int>(mover, radio, *reinterpret_cast<void**>(self + 0x248), 0, 20, 70);
            DeleteBank_004d6e30(radio);
        }
        if (pitProblem != nullptr) {
            gp4::thiscall_<0x005b17b0, int>(mover, pitProblem, *reinterpret_cast<void**>(self + 0x248), 0, 15, 180);
            DeleteBank_004d6e30(pitProblem);
        }
        gp4::thiscall_<0x005b0f00, int>(mover);
    }

    uint8_t* driver = *reinterpret_cast<uint8_t**>(self + 0x238);
    *reinterpret_cast<void**>(*reinterpret_cast<uint8_t**>(driver + 8) + 4) =
        *reinterpret_cast<void**>(self + 0x248);
    LoadFile_004d6e30(*reinterpret_cast<void**>(self + 0x244), GP4_ARRAY(const char, 0x00660540));
}
GP4_IMPL(0x004d6e30, FUN_004d6e30,
         "thiscall(ptr[0x280]:{0:ptr[0x10]:{4:u32{=0x005cd400}}, "
         "0x238:ptr[0x10]:{8:ptr[0x10]:bytes}, "
         "0x244:ptr[0x40]:{0:ptr[0x10]:{4:u32{=0x005cd400}}}, "
         "0x260:u32{=0,0x0064a58b,0x0064a57f,0x0064a577,0x0064a563,0x0064a56b,0x006605f3,0x006605b7,0x0064a500}}) -> void; "
         "gfields={0x009fb2d4:ptr[0x10]:{0:u32{=0x005a82b0}}, 0x009fb2d8:u16{=0,30,100,200,220}, "
         "0x009fb2dc:ptr[0x18]:{0:u32{=0x005f9a10}, 4:u16{=220}, 6:u16{=16}, "
         "8:ptr[0x380]:{0*220/4:nptr[0x10]:{0:ptr[0x10]:{0:u32{=0x005a82b0}}}}, 0xc:ptr[0x20]:bytes}}")
