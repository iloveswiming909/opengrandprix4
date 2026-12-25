#include <gp4/gp4.h>

// Reconstruction of FUN_005b90e0 (this function at 0x005b90e0).
#pragma pack(push, 1)
struct Unknown_005b90e0_Node {
    uint8_t* Data00;
    int32_t Value04;
    int32_t Count08;
    uint8_t Flag0c;
    uint8_t Pad0d[3];
    Unknown_005b90e0_Node* Next10;
};

struct Unknown_005b90e0 {
    uint32_t Head00;
    Unknown_005b90e0_Node* Pending04;
    int32_t Max08;
    uint8_t Unknown0c[0x40];
    Unknown_005b90e0_Node* Slots4c[0x1000];
    int32_t Field404c;
    int32_t Field4050;
};
#pragma pack(pop)

#define DAT_009ed5d4 GP4_GLOBAL(char*, 0x009ed5d4)
#define DAT_00b471c0 GP4_GLOBAL(char*, 0x00b471c0)
#define DAT_009ed638 GP4_ARRAY(const char, 0x009ed638)
#define DAT_009ed630 GP4_ARRAY(const char, 0x009ed630)
#define DAT_0063ea60 GP4_ARRAY(const char, 0x0063ea60)
#define g_nMenuGpm_FileVersion GP4_GLOBAL(int32_t, 0x00b2ec24)

static __forceinline void append_string(char* buffer, const char* source) {
    char* dst = buffer;
    while (*dst != '\0') {
        dst++;
    }
    while ((*dst = *source) != '\0') {
        dst++;
        source++;
    }
}

static __declspec(noinline) void stream_read(int32_t handle, void* dest, int32_t size, int32_t count) {
    gp4::Regs c{};
    const uint32_t args[4] = {
        static_cast<uint32_t>(reinterpret_cast<uintptr_t>(dest)),
        static_cast<uint32_t>(size),
        static_cast<uint32_t>(count),
        static_cast<uint32_t>(handle)
    };
    gp4::call_regs_cdecl(0x005c2890, c, args);
}

static __forceinline int32_t atoi_buffer(const char* buffer) {
    return gp4::cdecl_<0x005dc0b2, int32_t>(buffer);
}

static __forceinline int32_t stream_at_end(int32_t handle) {
    return gp4::cdecl_<0x005c29a0, int32_t>(handle);
}

static __declspec(noinline) void zero_number_buffer(char* number) {
    uint32_t* p = reinterpret_cast<uint32_t*>(number);
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
}

static __declspec(noinline) int32_t open_to_memory_ecx(const char* path, uint32_t* out_ecx) {
    gp4::Regs c{};
    const uint32_t args[2] = {
        static_cast<uint32_t>(reinterpret_cast<uintptr_t>(path)),
        static_cast<uint32_t>(reinterpret_cast<uintptr_t>(DAT_0063ea60))
    };
    gp4::call_regs_cdecl(0x005c27a0, c, args);
    *out_ecx = c.ecx;
    return static_cast<int32_t>(c.eax);
}

// FUNCTION: GP4 0x005b90e0
void __cdecl FUN_005b90e0(gp4::Regs* r, const char* name) {
    Unknown_005b90e0* self = reinterpret_cast<Unknown_005b90e0*>(r->ecx);

    Unknown_005b90e0_Node* tail = nullptr;
    if (self->Pending04 != nullptr) {
        tail = self->Pending04;
        while (tail->Next10 != nullptr) {
            tail = tail->Next10;
        }
    } else {
        self->Max08 = 0;
    }

    char buffer[0xfe00];
    char* dst = buffer;
    const char* src = DAT_009ed5d4;
    while ((*dst = *src) != '\0') {
        dst++;
        src++;
    }
    append_string(buffer, DAT_00b471c0);
    append_string(buffer, DAT_009ed638);
    append_string(buffer, name);
    append_string(buffer, DAT_009ed630);

    uint32_t open_ecx = 0;
    int32_t stream = open_to_memory_ecx(buffer, &open_ecx);
    if (stream == 0) {
        r->eax = 0;
        r->ecx = open_ecx;
        return;
    }

    uint32_t version_field = 0;
    if (g_nMenuGpm_FileVersion >= 0x430) {
        stream_read(stream, &version_field, 2, 1);
    } else {
        stream_read(stream, &version_field, 4, 1);
    }

    uint8_t eof_flag = 0;
    uint16_t char_scratch = 0x31;
    uint16_t read_scratch = 0;
    int32_t parsed = 0;
    char number[16];
    zero_number_buffer(number);
    char* number_write = number;
    for (;;) {
        stream_read(stream, &char_scratch, 2, 1);
        *number_write++ = static_cast<char>(static_cast<uint8_t>(char_scratch));
        if (stream_at_end(stream) != 0) {
            char_scratch = 0x20;
            eof_flag = 1;
            break;
        }
        if (char_scratch == 0x20) {
            break;
        }
    }
    if (eof_flag == 0) {
        parsed = atoi_buffer(number);
    }
    if (stream_at_end(stream) != 0) {
        goto cleanup;
    }
    if (eof_flag != 0) {
        goto cleanup;
    }

    for (;;) {
        if (parsed > self->Max08) {
            self->Max08 = parsed;
        }
        if (g_nMenuGpm_FileVersion < 0x420) {
            stream_read(stream, &read_scratch, 2, 1);
        }
        stream_read(stream, &read_scratch, 2, 1);

        uint16_t word_count = 0;
        for (;;) {
            stream_read(stream, &read_scratch, 2, 1);
            uint16_t token = read_scratch;
            if (token == 0x15) {
                break;
            }
            if (token == 0x0d) {
                *reinterpret_cast<uint16_t*>(buffer + 0x100 + word_count * 2) = 0x0a;
                stream_read(stream, &read_scratch, 2, 1);
            } else {
                *reinterpret_cast<uint16_t*>(buffer + 0x100 + word_count * 2) = token;
            }
            word_count++;
        }
        *reinterpret_cast<uint16_t*>(buffer + 0x100 + word_count * 2) = 0;

        int32_t allocated = gp4::cdecl_<0x00446a40, int32_t>(0x14);
        Unknown_005b90e0_Node* node = nullptr;
        if (allocated != 0) {
            node = reinterpret_cast<Unknown_005b90e0_Node*>(
                gp4::thiscall_<0x005b8bb0, int32_t>(reinterpret_cast<uint8_t*>(allocated)));
        }

        uint32_t saved_word_count = word_count;
        int32_t key = parsed;
        gp4::thiscall_<0x005b8be0, void>(
            node, key, reinterpret_cast<const uint8_t*>(buffer + 0x100),
            static_cast<int32_t>(saved_word_count));

        uint32_t head = self->Head00;
        node->Flag0c = 0;
        node->Next10 = reinterpret_cast<Unknown_005b90e0_Node*>(head);
        self->Head00 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(node));
        self->Slots4c[key] = node;

        if (g_nMenuGpm_FileVersion >= 0x420) {
            stream_read(stream, &read_scratch, 2, 1);
            stream_read(stream, &read_scratch, 2, 1);
        }

        zero_number_buffer(number);
        number_write = number;
        for (;;) {
            stream_read(stream, &char_scratch, 2, 1);
            *number_write++ = static_cast<char>(static_cast<uint8_t>(char_scratch));
            if (stream_at_end(stream) != 0) {
                char_scratch = 0x20;
                eof_flag = 1;
                break;
            }
            if (char_scratch == 0x20) {
                break;
            }
        }
        if (eof_flag == 0) {
            parsed = atoi_buffer(number);
        }
        if (stream_at_end(stream) != 0) {
            break;
        }
        if (eof_flag != 0) {
            break;
        }
    }

cleanup:
    gp4::cdecl_<0x005c2940, int32_t>(stream);
    int32_t final_count = self->Max08;
    Unknown_005b90e0_Node* old_pending = self->Pending04;
    final_count++;
    self->Field404c = final_count;
    int32_t out_ecx;
    if (old_pending != nullptr) {
        tail->Next10 = reinterpret_cast<Unknown_005b90e0_Node*>(self->Head00);
        self->Head00 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(old_pending));
        self->Pending04 = nullptr;
        out_ecx = static_cast<int32_t>(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(old_pending)));
    } else {
        out_ecx = final_count;
    }

    self->Field4050 = 1;
    uint32_t out_eax;
    if (self->Slots4c[1] != nullptr) {
        uint32_t index = 0;
        for (;;) {
            index = static_cast<uint32_t>(self->Field4050) + 1;
            self->Field4050 = static_cast<int32_t>(index);
            if (self->Slots4c[index] == nullptr) {
                break;
            }
        }
        out_eax = (index & 0xffffff00u) | 1u;
    } else {
        out_eax = 1;
    }
    r->eax = out_eax;
    r->ecx = static_cast<uint32_t>(out_ecx);
}
GP4_IMPL(0x005b90e0, FUN_005b90e0, "regs(ecx:ptr[0x4054]:{0x4:nptr[0x20]:{0x10:nptr[0x20]:{0x10:u32{=0}}}, 0x8:i32[-1000..1000], 0x50:u32{=0,0x41414141}}, arg0:ptr[0x40]:u8{=0,0x41}) -> (eax, ecx); pop=4; gfields={0x00b471c0:ptr[0x40]:u8{=0,0x41}, 0x0063ea60:u8{=0x7a,0}, 0x00b2ec24:u32{=0x41f,0x420,0x430}}")
