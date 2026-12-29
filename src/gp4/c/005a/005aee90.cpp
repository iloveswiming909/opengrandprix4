#include <gp4/gp4.h>
#include <gp4/types/Class_005f9e28.h>

// The virtual methods the text format is read with.
typedef uint8_t(__fastcall* ReadHeader_t)(Class_005f9e28* self, void* edx);          // slot 8, 0x005af880
typedef void(__fastcall* ReadSection_t)(Class_005f9e28* self, void* edx);            // slots 6 and 7
typedef void(__fastcall* ReadPreset_t)(Class_005f9e28* self, void* edx, int preset); // slot 5, 0x005aefa0

template <class Method>
static __forceinline Method Slot(const Class_005f9e28* self, int offset) {
    return *reinterpret_cast<const Method*>(static_cast<const uint8_t*>(self->vtable) + offset);
}

// Kept out of line so that the seek routine's address is not derived from the read routine's.
static __declspec(noinline) void Seek(void* file, int offset, int origin) {
    gp4::cdecl_<0x004d4720, int>(file, offset, origin);
}

static bool IsTextHeader(const char* text) {
    const char* expected = GP4_ARRAY(const char, 0x009ecfbc);   // "***MIXER***"
    for (int i = 0; i < 12; i++) {
        if (text[i] != expected[i]) {
            return false;
        }
    }
    return true;
}

// Virtual slot 1 of the mix file: loads the file `name` with the path prefix `prefix` (null: the default one).
// "***MIXER***" starts the text format (counts, names, one section per preset, mute and solo flags), "MIXR" the
// binary one; a file with neither is ignored. Returns true when the file does not open or its text header is
// bad; in the second case the file stays open.
// Name: provisional, from its callees (MixFile_ReadExpected, MixFile_ReadNameTables, MixFile_ReadGlob).
// FUNCTION: GP4 0x005aee90
bool __fastcall MixFile_Load(Class_005f9e28* self, void* /*edx*/, const char* prefix, const char* name) {
    const char* previousPrefix = gp4::cdecl_<0x004d47f0, const char*>();
    gp4::cdecl_<0x004d47d0, uint32_t>(prefix);
    self->stream_030 = gp4::cdecl_<0x004d4690, void*>(name, 0);
    gp4::cdecl_<0x004d47d0, uint32_t>(previousPrefix);
    if (self->stream_030 == nullptr) {
        return true;
    }

    char header[12];
    gp4::cdecl_<0x004d4790, uint32_t>(self->stream_030, header, 11);
    header[11] = '\0';
    if (IsTextHeader(header)) {
        if (Slot<ReadHeader_t>(self, 0x20)(self, nullptr) == 1) {
            return true;
        }
        Slot<ReadSection_t>(self, 0x1c)(self, nullptr);         // names
        for (int preset = 0; preset < self->rows; preset++) {
            Slot<ReadPreset_t>(self, 0x14)(self, nullptr, preset);
        }
        Slot<ReadSection_t>(self, 0x18)(self, nullptr);         // mute and solo flags
    } else {
        Seek(self->stream_030, 0, 0);
        gp4::cdecl_<0x004d4790, uint32_t>(self->stream_030, header, 4);
        if (*reinterpret_cast<const uint32_t*>(header) == GP4_GLOBAL(const uint32_t, 0x009ecfb4)) {   // "MIXR"
            gp4::thiscall_<0x005b0a20, void>(self);
            gp4::thiscall_<0x005b0af0, void>(self);
            gp4::thiscall_<0x005b0c50, void>(self);
            gp4::thiscall_<0x005b0de0, void>(self);
        }
    }
    gp4::cdecl_<0x004d4710, int>(self->stream_030);
    self->stream_030 = nullptr;
    return false;
}
// The object has its real vtable. File "a..." is a text file (complete, without names, with too many sliders, with
// no counts, with another first line), "b..." a binary one for 2 columns, 1 line and 2 rows, "c..." neither. The
// texts end in dashes so that the search by blocks of 0x80 never meets a short first block. Names in the text have
// no terminator (a spec cannot hold a semicolon): 0x005afba0 then stores null. A full stream table (0x00b48ea0 = 0)
// makes the open fail.
#define DASHES "--------------------------------------------------------------------------------"
#define COUNTS "~NumSliders,002~NumGroups,01~NumSubGroups,02~GlobalMuteSolo,0#~~"
#define NAMES "***NAMES***~Name,000,Engine~Name,001,Tyres~GName,000,Cars~PName,000,Default~"
#define SLIDER(n) "Slider," n ",Volume,#~~~EAXVol,#~~~GroupNo,#~~Mute,0#~Solo,0#~"
#define PRESET(n) "***PRESET***," n "~" SLIDER("000") SLIDER("001") "Group,00,Volume,#~~~SubGroupNo,#~~Mute,0#~Solo,0#~"
#define PRESETS PRESET("00") PRESET("01")
#define FLAGS "GFader,000,Mute,#~Solo,#~GFader,001,Mute,#~Solo,#~GGroup,000,Mute,#~Solo,#~"
#define TEXT_FILE "a*!:text[1..1]{***MIXER***" COUNTS NAMES PRESETS FLAGS DASHES DASHES \
    "|***MIXER***" COUNTS PRESETS FLAGS DASHES DASHES \
    "|***MIXER***" COUNTS NAMES PRESET("00") DASHES DASHES \
    "|***MIXER***~NumSliders,999~" DASHES DASHES \
    "|***MIXER***~" DASHES DASHES \
    "|***MIXER!**" COUNTS DASHES DASHES "}"
#define BINARY_FILE "b*!:buf[0x300]:{*bytes, 0:u32{=0x5258494d}, 4:u16{=0x0200}, 6:u16{=0x0100}, 8:u16{=0x0200}, " \
    "0xa:u16{=0x0200}, 0xc:u16{=0,0x0100}, 0x10:u32{=0x454d414e,0x454d414e,0x454d414e,0}, " \
    "0xc0:u32{=0x53455250,0x53455250,0x53455250,0}, 0xce*2/1:u8{=0,1}, 0xd6*2/1:u8{=0,1}, 0xe0*2/1:u8{=0,1}, " \
    "0xec*2/1:u8{=0,1}, 0xf4*2/1:u8{=0,1}, 0xfe*2/1:u8{=0,1}, 0x100:u32{=0x424f4c47,0x424f4c47,0x424f4c47,0}, " \
    "0x108*4/1:u8{=0,1}, 0x110*2/1:u8{=0,1}}"
GP4_IMPL(0x005aee90, MixFile_Load,
    "thiscall(ptr[0x34]:{*bytes, 0:u32{=0x005f9e28}, 8:i32{=2,2,2,1}, 0xc:i32{=1,1,1,2}, 0x10:i32{=2,2,2,3}, "
    "0x14:i32{=2,2,2,1,0}, "
    "0x20:ptr[0x20]:{0*2/0x10:ptr[0xa]:bytes, 4*2/0x10:ptr[8]:bytes, 8*2/0x10:ptr[2]:bytes}, "
    "0x24:ptr[0xc]:{0*3/4:ptr[8]:u32{=0}}, 0x28:ptr[4]:bytes, 0x2c:ptr[4]:bytes}, "
    "nptr[0x10]:{0:u32{=0x5c646e73,0x0000005c}}, "
    "ptr[0x10]:{0:u8{=0x61,0x61,0x62,0x62,0x63}, 1:u8[0x61..0x7a], 2:u32{=0x78696d2e}}) -> u8; "
    "gfields={0x006604a8:u32{=0x009fb2d4,0,0x0063ea60}, 0x00a05c28:u32{=0}, 0x00a05c30:u32{=0,1}, 0x00a05c38:u32{=0}, "
    "0x00b48ea0:u32{=0x14,0x14,0x14,0x14,0x14,0x14,0x14,0}}; "
    "files={" TEXT_FILE ", " BINARY_FILE ", c*!:buf[0x40]:{*bytes, 0:u32}}; cases=300")
