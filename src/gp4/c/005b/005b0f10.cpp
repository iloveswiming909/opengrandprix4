#include <gp4/gp4.h>
#include <string.h>

#pragma pack(push, 1)
struct Unknown_005b0f10_Table {
    void** Vptr00;
    uint16_t Count04;
};
struct Unknown_005b0f10 {
    uint8_t Unknown00[4];
    Unknown_005b0f10_Table* Table04;
};
struct Unknown_005b0f10_Voice {
    uint8_t Unknown00[0x38];
    uint16_t Volume38;
    uint8_t Byte3a;
    uint8_t Unknown3b[0x1d];
    uint32_t Value58;
    uint8_t Bits5c;
    uint8_t Unknown5d[3];
    uint32_t Rate60;
    uint8_t Unknown64[0xe];
    uint8_t Flag72;
    uint8_t Unknown73;
    uint16_t Word74;
    uint8_t Unknown76[7];
    uint8_t Flag7d;
    uint16_t Source7e;
    void* Bank80;
    uint8_t Unknown84[4];
    uint32_t Value88;
    uint8_t Unknown8c[0x18];
    uint32_t ValueA4;
    void* DataA8;
};
#pragma pack(pop)

typedef void(__fastcall* Unknown_005b0f10_Delete)(void*, void*, int32_t);

static __forceinline uint32_t Read16(void* self, const uint8_t* p) {
    return (uint32_t)gp4::stdcall_<0x005b14a0, int32_t>(p);
}

// Loads a sound bank ("HIAS" "samb" "head" header, then "samh" sample records and "gsmh" records that
// clone an earlier sample) from a memory image into a new voice table at +4. Returns 0, 4 (out of
// memory) or 6 (bad data).
// FUNCTION: GP4 0x005b0f10
int32_t __fastcall FUN_005b0f10(Unknown_005b0f10* self, void* /*edx*/, const uint8_t* data, int32_t unused,
                                void* owner) {
    if (self->Table04 != nullptr) {
        gp4::thiscall_<0x005b1cb0, int32_t>(self->Table04);
        Unknown_005b0f10_Table* old = self->Table04;
        if (old != nullptr) {
            ((Unknown_005b0f10_Delete)old->Vptr00[0])(old, nullptr, 1);
        }
        self->Table04 = nullptr;
    }
    const uint32_t* header = reinterpret_cast<const uint32_t*>(data);
    if (header[0] != GP4_GLOBAL(uint32_t, 0x009ed564)) {
        return 6;
    }
    if (header[1] != GP4_GLOBAL(uint32_t, 0x009ed55c)) {
        return 6;
    }
    if (header[2] != GP4_GLOBAL(uint32_t, 0x009ed554)) {
        return 6;
    }
    if ((uint16_t)gp4::thiscall_<0x005b14a0, int32_t>(self, data + 0xc) < 10) {
        return 6;
    }
    const uint32_t count = (uint32_t)gp4::thiscall_<0x005b14a0, int32_t>(self, data + 0xe);
    if ((uint16_t)count == 0) {
        return 6;
    }
    uint32_t offset = (gp4::thiscall_<0x005b14a0, int32_t>(self, data + 0x10) & 0xffff) + 0x12;

    void* mem = gp4::cdecl_<0x00446a40, void*>(0x10u);
    Unknown_005b0f10_Table* table = nullptr;
    if (mem != nullptr) {
        table = reinterpret_cast<Unknown_005b0f10_Table*>(gp4::thiscall_<0x005b1a10, uint32_t>(mem, count));
    }
    self->Table04 = table;

    for (uint32_t i = 0; (uint16_t)i < (uint16_t)count; ++i) {
        Unknown_005b0f10_Voice* voice;
        char* name;
        if (*reinterpret_cast<const uint32_t*>(data + offset) == GP4_GLOBAL(uint32_t, 0x009ed54c)) {
            offset += 4;
            const uint16_t size = (uint16_t)gp4::thiscall_<0x005b14a0, int32_t>(self, data + offset);
            offset += 2;
            if (size < 0x16) {
                return 6;
            }
            const int32_t bits = gp4::thiscall_<0x005b14a0, int32_t>(self, data + offset);
            offset += 2;
            const uint32_t rate = gp4::thiscall_<0x005b14e0, uint32_t>(self, data + offset);
            offset += 4;
            const uint32_t length = gp4::thiscall_<0x005b14e0, uint32_t>(self, data + offset);
            offset += 4;
            const int32_t loop = gp4::thiscall_<0x005b14a0, int32_t>(self, data + offset);
            offset += 2;
            const int32_t extra = gp4::thiscall_<0x005b14a0, int32_t>(self, data + offset);
            offset += 2;
            gp4::thiscall_<0x005b14a0, int32_t>(self, data + offset);
            offset += 2;
            const uint32_t nameLength = (uint32_t)gp4::thiscall_<0x005b14a0, int32_t>(self, data + offset);
            offset += 2;
            if ((uint16_t)nameLength > 0) {
                const uint32_t n = nameLength & 0xffff;
                name = gp4::cdecl_<0x00446a40, char*>(n + 1);
                if (name == nullptr) {
                    return 4;
                }
                memcpy(name, data + offset, n);
                offset += n;
                name[n] = 0;
            } else {
                name = nullptr;
            }
            if (*reinterpret_cast<const uint32_t*>(data + offset) != GP4_GLOBAL(uint32_t, 0x009ed544)) {
                gp4::cdecl_<0x00446a60, int32_t>(name);
                return 6;
            }
            offset += 4;
            void* samples = nullptr;
            if (length > 0) {
                samples = gp4::cdecl_<0x00446a40, void*>(length);
                if (samples == nullptr) {
                    gp4::cdecl_<0x00446a60, int32_t>(name);
                    return 4;
                }
                memcpy(samples, data + offset, length);
            }
            offset += length;
            void* block = gp4::cdecl_<0x00446a40, void*>(0xb0u);
            voice = nullptr;
            if (block != nullptr) {
                voice = reinterpret_cast<Unknown_005b0f10_Voice*>(
                    gp4::thiscall_<0x005aa160, uint32_t>(block, i, name, owner, 0));
            }
            if (voice == nullptr) {
                gp4::cdecl_<0x00446a60, int32_t>(name);
                return 4;
            }
            gp4::thiscall_<0x005aaea0, int32_t>(voice, bits);
            gp4::thiscall_<0x005aaed0, int32_t>(voice, rate);
            gp4::thiscall_<0x005aada0, int32_t>(voice, rate);
            gp4::thiscall_<0x005aae10, int32_t>(voice, length);
            gp4::thiscall_<0x005aae40, int32_t>(voice, samples);
            voice->Value88 = extra & 0xffff;
            gp4::thiscall_<0x005ab340, int32_t>(voice, 1);
            gp4::thiscall_<0x005ab040, int32_t>(voice, 0);
            gp4::thiscall_<0x005aae70, int32_t>(voice, (int32_t)((uint16_t)loop == 1));
        } else {
            if (*reinterpret_cast<const uint32_t*>(data + offset) != GP4_GLOBAL(uint32_t, 0x009ed53c)) {
                return 6;
            }
            offset += 4;
            if ((uint16_t)gp4::thiscall_<0x005b14a0, int32_t>(self, data + offset) < 0xa) {
                return 6;
            }
            offset += 2;
            const int32_t source = gp4::thiscall_<0x005b14a0, int32_t>(self, data + offset);
            if ((uint16_t)source >= (uint16_t)i) {
                return 6;
            }
            offset += 2;
            const Unknown_005b0f10_Voice* original = reinterpret_cast<const Unknown_005b0f10_Voice*>(
                gp4::thiscall_<0x005b1b70, int32_t>(self->Table04, source));
            if (original == nullptr) {
                return 6;
            }
            const uint32_t nameLength = (uint32_t)gp4::thiscall_<0x005b14a0, int32_t>(self, data + offset);
            offset += 2;
            if ((uint16_t)nameLength > 0) {
                const uint32_t n = nameLength & 0xffff;
                name = gp4::cdecl_<0x00446a40, char*>(n + 1);
                if (name == nullptr) {
                    return 4;
                }
                memcpy(name, data + offset, n);
                offset += n;
                name[n] = 0;
            } else {
                name = nullptr;
            }
            void* block = gp4::cdecl_<0x00446a40, void*>(0xb0u);
            voice = nullptr;
            if (block != nullptr) {
                voice = reinterpret_cast<Unknown_005b0f10_Voice*>(
                    gp4::thiscall_<0x005aa160, uint32_t>(block, i, name, owner, 0));
            }
            if (voice == nullptr) {
                gp4::cdecl_<0x00446a60, int32_t>(name);
                return 4;
            }
            gp4::thiscall_<0x005aaed0, int32_t>(voice, original->Rate60);
            gp4::thiscall_<0x005aaea0, int32_t>(voice, (int32_t)original->Bits5c);
            gp4::thiscall_<0x005aada0, int32_t>(voice, original->Value58);
            gp4::thiscall_<0x005aae70, int32_t>(voice, (int32_t)original->Byte3a);
            gp4::thiscall_<0x005ab070, int32_t>(voice, (int32_t)original->Word74);
            gp4::thiscall_<0x005aae40, int32_t>(voice, original->DataA8);
            voice->Value88 = original->Value88;
            gp4::thiscall_<0x005ab340, int32_t>(voice, 0);
            gp4::thiscall_<0x005aae10, int32_t>(voice, original->ValueA4);
            gp4::thiscall_<0x005aad10, int32_t>(voice, (int32_t)original->Volume38);
            gp4::thiscall_<0x005ab040, int32_t>(voice, (int32_t)original->Flag72);
            voice->Flag7d = 1;
            voice->Bank80 = self->Table04;
            voice->Source7e = (uint16_t)source;
        }
        gp4::thiscall_<0x005b1b90, int32_t>(self->Table04, i, voice);
    }
    return 0;
}
GP4_IMPL(0x005b0f10, FUN_005b0f10,
         "thiscall(ptr[0x100]:{4:nptr[0x20]:{0:ptr[8]:{0:u32{=0x0046b3c0}}, 4:u16{=0}}}, "
         "ptr[0x80]:{0:u32{=0x53414948,0x53414948,0x53414948,0x53414948,0x53414948,0x53414948,1}, "
         "4:u32{=0x626d6173,0x626d6173,0x626d6173,0x626d6173,0x626d6173,0x626d6173,1}, "
         "8:u32{=0x64616568,0x64616568,0x64616568,0x64616568,0x64616568,0x64616568,1}, "
         "0xd:u8{=10,10,10,10,9}, 0xf:u8{=2,2,2,1,0}, "
         "0x12:u32{=0x686d6173,0x686d6173,0x686d6173,0x686d6173,0x686d6173,1,0x686d7367}, "
         "0x17:u8{=0x16,0x16,0x16,0x16,0x16,0x15}, 0x19:u8{=8,0x10,3}, 0x1c:u8, 0x1d:u8, 0x21:u8{=8}, "
         "0x23:u8{=0,1}, 0x24:u8, 0x25:u8, 0x29:u8{=4}, 0x2a:u32, "
         "0x2e:u32{=0x646d6173,0x646d6173,0x646d6173,0x646d6173,0x646d6173,1}, 0x32:u32, 0x36:u32, "
         "0x3a:u32{=0x686d7367,0x686d6173,0x686d7367,0x686d6173,1}, "
         "0x3f:u8{=0x16,0x16,0x16,0x16,0x15,9}, 0x41:u8{=0,0,0,1}, 0x43:u8{=0,4}, "
         "0x44:u32, 0x49:u8{=0,4}, 0x4b:u8{=0,1}, 0x51:u8{=0,4}, "
         "0x52:u32{=0x646d6173,0x646d6173,0x646d6173,1}, "
         "0x56:u32{=0x646d6173,0x646d6173,0x646d6173,1}, 0x5a:u32}, "
         "i32, ptr[0x100]:{0:ptr[0xc8]:{0xbc:u32{=0x005cb680}}, 0x4c:u32{=0,1}}) -> i32; allocfail=@10")
