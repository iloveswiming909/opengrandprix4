#include <gp4/gp4.h>
#include <gp4/types/ResourceCache.h>
#include <string.h>

#define DAT_009ed5d4 GP4_GLOBAL(const char*, 0x009ed5d4)  // the menu folder
#define g_nMenuGpm_FileVersion GP4_GLOBAL(int32_t, 0x00b2ec24)

// Loads "<menu folder><name>.gph": the number of records plus one, a dword kept at +0, then the records,
// each with its own item table (Stream_ReadRecordTable). Older menus open the file in another mode.
// FUNCTION: GP4 0x005b7fc0
void __fastcall ResourceCache_LoadFile(ResourceCache* self, void* /*edx*/, const char* name) {
    char path[0x80];
    strcpy(path, DAT_009ed5d4);
    strcat(path, name);
    strcat(path, GP4_ARRAY(const char, 0x009ed624));  // ".gph"

    int32_t stream;
    if (g_nMenuGpm_FileVersion >= 0x40b) {
        stream = gp4::cdecl_<0x005c27a0, int32_t>(static_cast<const char*>(path), GP4_ARRAY(const char, 0x0063ea60));
    } else {
        stream = gp4::cdecl_<0x005c27a0, int32_t>(static_cast<const char*>(path), GP4_ARRAY(const char, 0x00642984));
    }
    if (stream == 0) {
        return;
    }
    gp4::cdecl_<0x005c2890, uint32_t>(&self->unk_20c, 4, 1, stream);  // Stream_ReadBuffer
    gp4::cdecl_<0x005c2890, uint32_t>(self, 4, 1, stream);
    self->records = gp4::cdecl_<0x00446a40, ResourceRecord*>(self->unk_20c * sizeof(ResourceRecord));
    for (int32_t i = 0; i < static_cast<int32_t>(self->unk_20c) - 1; i++) {
        ResourceRecord record;
        gp4::stdcall_<0x005b7c40, void>(&record, stream);
        self->records[i] = record;
    }
    gp4::cdecl_<0x005c2940, int32_t>(stream);
}
// A name starting with Z is an empty file, so its open fails. The bytes at 0xc, 0x3a and 0x4a are the item
// counts of the first and (after one or two items) of the second record.
GP4_IMPL(0x005b7fc0, ResourceCache_LoadFile,
    "thiscall(ptr[0x218]:bytes, ptr[0x10]:{0:u8{=0x41,0x42,0x43,0x5a}, 1:u8{=0,0x61}}) -> void; "
    "gfields={0x00b2ec24:i32{=0x3fe,0x40a,0x40b,0x44c}, 0x009ed5d4:ptr[0x10]:{0:u8{=0,0x43}, 1:u8{=0x5c}}}; "
    "files={Z*!:empty, *!:buf[0x90]:{0:u32[0..3], 4:u32, 8:u32, 0xc:u8{=0,1}, 0xd:u8, 0xe*32/4:u32, 0x3a:u8{=0,1}, 0x4a:u8{=0,1}}}")
