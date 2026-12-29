#include <gp4/gp4.h>
#include <gp4/types/GP4ScreenTextObject.h>

typedef void* (__stdcall* GetProcessHeap_t)(void);
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);
typedef void(__stdcall* OutputDebugStringA_t)(const char* text);

#pragma pack(push, 1)
// The 0x14-byte file wrapper built on the stack (GP4FileWrapper_ctor / _Close).
struct File_0047e180 {
    uint8_t failed;
    uint8_t rest[0x13];
};
#pragma pack(pop)

// The VC6 string destructor: drops one reference (count byte just before the text) and clears the members.
static __forceinline void Release_0047e180(CountedString* s, GetProcessHeap_t getHeap, HeapFree_t heapFree) {
    uint8_t* data = s->data;
    if (data != nullptr) {
        uint8_t* base = data - 1;
        uint8_t count = *base;
        if (count != 0 && count != 0xff) {
            *base = count - 1;
        } else {
            heapFree(getHeap(), 0, base);
        }
    }
    s->data = nullptr;
    s->field_08 = 0;
    s->field_0c = 0;
}

// std::string::compare against another string, as the original inlines it.
static __forceinline int Compare_0047e180(const CountedString* a, const CountedString* b) {
    const uint8_t* other = b->data;
    uint32_t otherLen = b->field_08;
    if (other == nullptr) {
        other = GP4_ARRAY(const uint8_t, 0x005f07d4);
    }
    uint32_t len = a->field_08;
    uint32_t n = len < otherLen ? len : otherLen;
    const uint8_t* mine = a->data;
    int r = 0;
    for (uint32_t i = 0; i < n; ++i) {
        if (mine[i] != other[i]) {
            r = mine[i] < other[i] ? -1 : 1;
            break;
        }
    }
    if (r == 0) {
        if (len < otherLen) r = -1;
        else r = len != otherLen;
    }
    return r;
}

// Finds this object's entry in the text file (a line equal to the name at +4, its text on the next line)
// and in the position file (a line equal to the key at +0xa0, then x and y).
// FUNCTION: GP4 0x0047e180
uint8_t __fastcall GP4ScreenTextObject_Load(GP4ScreenTextObject* self, void* /*edx*/, const CountedString* textFile,
                                            const CountedString* posFile) {
    const uint8_t allocByte = static_cast<uint8_t>(reinterpret_cast<uintptr_t>(textFile));
    uint8_t modeAlloc;
    File_0047e180 text;
    {
        CountedString mode;
        gp4::thiscall_<0x00471ce0, int>(&mode, GP4_ARRAY(const char, 0x00642984), &modeAlloc);
        CountedString path;
        gp4::thiscall_<0x00477bb0, int>(&path, textFile);
        const uint32_t* p = reinterpret_cast<const uint32_t*>(&path);
        const uint32_t* m = reinterpret_cast<const uint32_t*>(&mode);
        gp4::thiscall_<0x00471110, int>(&text, p[0], p[1], p[2], p[3], m[0], m[1], m[2], m[3], 0x43);
    }
    if (!gp4::thiscall_<0x004712c0, uint8_t>(&text)) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(
            GP4_ARRAY(const char, 0x00643518));
        gp4::thiscall_<0x00471250, int>(&text);
        return 0;
    }

    CountedString line;
    line.field_00 = allocByte;
    gp4::thiscall_<0x00471df0, int>(&line, 0);
    uint8_t* shown = reinterpret_cast<uint8_t*>(self) + 0x20;
    gp4::cdecl_<0x005dd478, int>(shown, GP4_ARRAY(const char, 0x00643500));
    if (gp4::thiscall_<0x00471350, uint8_t>(&text, &line)) {
        do {
            const uint8_t* name = self->field_004.data;
            uint32_t nameLen = self->field_004.field_08;
            if (name == nullptr) {
                name = GP4_ARRAY(const uint8_t, 0x005f07d4);
            }
            if (gp4::thiscall_<0x0047ec60, int>(&line, 0, line.field_08, name, nameLen) == 0) {
                if (!gp4::thiscall_<0x00471890, uint8_t>(&text, shown)) {
                    gp4::cdecl_<0x005dd478, int>(shown, GP4_ARRAY(const char, 0x006434e8));
                }
                break;
            }
        } while (gp4::thiscall_<0x00471670, uint8_t>(&text, &line));
    }
    gp4::thiscall_<0x00471330, void>(&text);

    File_0047e180 pos;
    {
        CountedString mode;
        gp4::thiscall_<0x00471ce0, int>(&mode, GP4_ARRAY(const char, 0x00642984), &textFile);
        CountedString path;
        gp4::thiscall_<0x00477bb0, int>(&path, posFile);
        const uint32_t* p = reinterpret_cast<const uint32_t*>(&path);
        const uint32_t* m = reinterpret_cast<const uint32_t*>(&mode);
        gp4::thiscall_<0x00471110, int>(&pos, p[0], p[1], p[2], p[3], m[0], m[1], m[2], m[3], 0x43);
    }
    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
    if (!gp4::thiscall_<0x004712c0, uint8_t>(&pos)) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(
            GP4_ARRAY(const char, 0x006434b4));
        gp4::thiscall_<0x00471250, int>(&pos);
        Release_0047e180(&line, getHeap, heapFree);
        gp4::thiscall_<0x00471250, int>(&text);
        return 0;
    }

    self->field_0bc = 0.0f;
    self->field_0b8 = 0.0f;
    CountedString key;
    key.field_00 = static_cast<uint8_t>(reinterpret_cast<uintptr_t>(textFile));
    key.data = nullptr;
    key.field_08 = 0;
    key.field_0c = 0;
    gp4::thiscall_<0x004712a0, int>(&pos);
    while (!*gp4::thiscall_<0x00471b00, uint8_t*>(&pos, &key)) {
        if (Compare_0047e180(&key, &self->field_0a0) == 0) {
            if (!*gp4::thiscall_<0x00471ac0, uint8_t*>(&pos, &self->field_0b8)) {
                gp4::thiscall_<0x00471ac0, uint8_t*>(&pos, &self->field_0bc);
            }
            break;
        }
    }
    if (pos.failed) {
        self->field_0b8 = 0.0f;
        self->field_0bc = 0.0f;
    }
    gp4::thiscall_<0x00471330, void>(&pos);
    Release_0047e180(&key, getHeap, heapFree);
    gp4::thiscall_<0x00471250, int>(&pos);
    Release_0047e180(&line, getHeap, heapFree);
    gp4::thiscall_<0x00471250, int>(&text);
    return 1;
}
GP4_IMPL(0x0047e180, GP4ScreenTextObject_Load,
         "thiscall(ptr[0xc4]:{4:u8, 8:nptr[0x40]+1:u8{0x41,0}, 0xc:u32{=0,0,1}, 0xa4:nptr[0x40]:u8{0x41,0x0a,0}, 0xa8:u32{=0,1,2}}, ptr[0x10]:{4:ptr[0x40]+1:u8{=0x41,0x42,1}, 8:u32{=1,2,3}, 0xc:u32{=0x1f}}, ptr[0x10]:{4:ptr[0x40]+1:u8{=0x41,0x42,1}, 8:u32{=1,2,3}, 0xc:u32{=0x1f}}) -> u8; gfields={0x0064299c:u8{=0x25}, 0x0064299d:u8{=0x63,0x66}, 0x0064299e:u8{=0}}")
