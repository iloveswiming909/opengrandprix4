#include <gp4/gp4.h>
#include <gp4/types/Class_005f9e74.h>
#include <gp4/types/Class_005f9c08.h>

#define DAT_009ed53c GP4_GLOBAL(uint32_t, 0x009ed53c)  // "gsmh"
#define DAT_009ed544 GP4_GLOBAL(uint32_t, 0x009ed544)  // "samd"
#define DAT_009ed54c GP4_GLOBAL(uint32_t, 0x009ed54c)  // "samh"
#define DAT_009ed554 GP4_GLOBAL(uint32_t, 0x009ed554)  // "head"
#define DAT_009ed55c GP4_GLOBAL(uint32_t, 0x009ed55c)  // "samb"
#define DAT_009ed564 GP4_GLOBAL(uint32_t, 0x009ed564)  // "HIAS"

// Big-endian writers: the original sets ecx to the codec for both (they ignore it). The dword writer has one
// out-of-line site so that it stays a direct call.
static __forceinline void PutWord(Class_005f9e74* self, uint8_t* out, uint32_t value) {
    gp4::thiscall_<0x005b14c0, void>(self, out, value);
}
static __declspec(noinline) void PutDword(Class_005f9e74* self, uint8_t* out, uint32_t value) {
    gp4::thiscall_<0x005b1510, uint32_t>(self, out, value);
}

// Saves the sample bank as a "HIAS" / "samb" image in a new heap block: stores the block and its size
// through the two output pointers (third argument unused). Sizes the block from all 0x100 slots, then writes
// the entries up to the first empty one: "gsmh" for a bank-loaded voice, else "samh" plus its "samd" block.
// Returns 1 when there is no bank, else 0.
// FUNCTION: GP4 0x005b1540
int32_t __fastcall FUN_005b1540(Class_005f9e74* self, void* /*edx*/, uint8_t** outData, int32_t* outSize,
                                int32_t /*unused*/) {
    if (self->bank_004 == nullptr) {
        return 1;
    }
    int32_t size = 0x32;
    for (int32_t i = 0; (uint16_t)i < 0x100; i++) {
        Class_005f9c08* voice =
            (Class_005f9c08*)gp4::thiscall_<0x005b1b70, int32_t>(self->bank_004, i);
        if (voice != nullptr) {
            if (voice->flag_07d == 0) {
                size += voice->field_0a4 + 0x82;
            } else {
                size += 0x70;
            }
        }
    }
    uint8_t* data = (uint8_t*)gp4::cdecl_<0x00446a40, int32_t>(size);
    *outData = data;
    *(uint32_t*)data = DAT_009ed564;
    *(uint32_t*)(data + 4) = DAT_009ed55c;
    *(uint32_t*)(data + 8) = DAT_009ed554;
    uint8_t* out = data + 0xc;
    PutWord(self, out, 0x2a);
    out += 2;
    PutWord(self, out, 0x100);
    out += 2;
    PutWord(self, out, 0x20);
    out += 2;

    char title[0x20] = "";
    const char* name = GP4_ARRAY(const char, 0x009ed56c);
    int n = 0;
    char c;
    do {
        c = name[n];
        title[n] = c;
        n++;
    } while (c != '\0');
    for (int j = 0; j < 8; j++) {
        ((uint32_t*)out)[j] = ((uint32_t*)title)[j];
    }
    out += 0x20;

    for (int32_t k = 0; (uint16_t)k < 0x100; k++) {
        Class_005f9c08* voice =
            (Class_005f9c08*)gp4::thiscall_<0x005b1b70, int32_t>(self->bank_004, k);
        if (voice == nullptr) {
            break;
        }
        if (voice->flag_07d == 0) {
            *(uint32_t*)out = DAT_009ed54c;
            out += 4;
            PutWord(self, out, 0x7c);
            out += 2;
            PutWord(self, out, (uint32_t)(uint8_t)voice->field_05c);
            out += 2;
            PutDword(self, out, voice->field_060);
            out += 4;
            PutDword(self, out, voice->field_0a4);
            out += 4;
            PutWord(self, out, (uint32_t)voice->field_03a);
            out += 2;
            PutWord(self, out, 1);
            out += 2;
            PutWord(self, out, 1);
            out += 2;
            PutWord(self, out, 0x66);
            out += 2;
            const uint8_t* header = (const uint8_t*)voice->value_008;
            for (int j = 0; j < 0x19; j++) {
                ((uint32_t*)out)[j] = ((const uint32_t*)header)[j];
            }
            *(uint16_t*)(out + 0x64) = *(const uint16_t*)(header + 0x64);
            out += 0x66;
            *(uint32_t*)out = DAT_009ed544;
            out += 4;
            const uint32_t length = voice->field_0a4;
            const uint8_t* block = (const uint8_t*)voice->block_0a8;
            for (uint32_t j = 0; j < (length >> 2); j++) {
                ((uint32_t*)out)[j] = ((const uint32_t*)block)[j];
            }
            for (uint32_t j = length & ~3u; j < length; j++) {
                out[j] = block[j];
            }
            out += voice->field_0a4;
        } else {
            *(uint32_t*)out = DAT_009ed53c;
            out += 4;
            PutWord(self, out, 0x70);
            out += 2;
            PutWord(self, out, (uint32_t)voice->field_07e);
            out += 2;
            PutWord(self, out, 0x66);
            out += 2;
            const uint8_t* header = (const uint8_t*)voice->value_008;
            for (int j = 0; j < 0x19; j++) {
                ((uint32_t*)out)[j] = ((const uint32_t*)header)[j];
            }
            *(uint16_t*)(out + 0x64) = *(const uint16_t*)(header + 0x64);
            out += 0x66;
        }
    }
    *outSize = size;
    return 0;
}
GP4_IMPL(0x005b1540, FUN_005b1540, "thiscall(ptr[0x100]:{4:nptr[0x20]:{8:ptr[0x18]:{0:u32{=0x005f9a10}, 4:u16[0..4], 6:u16[0..4], 8:ptr[0x10]:{0*4/4:nptr[0xb0]:{8:ptr[0x68]:bytes, 0x3a:u8, 0x5c:u32, 0x60:u32, 0x7d:u8{=0,1}, 0x7e:u16, 0xa4:u32[0..24], 0xa8:ptr[0x20]:bytes}}, 0xc:ptr[0x20]:bytes}}}, ptr[0x10]:bytes, ptr[0x10]:bytes, i32) -> i32")
