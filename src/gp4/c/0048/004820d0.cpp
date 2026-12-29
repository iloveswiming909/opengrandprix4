#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)(void);
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t size);
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);
typedef void(__stdcall* OutputDebugStringA_t)(const char* text);

#pragma pack(push, 1)
// Reference-counted string (VC6 std::string); the count byte sits just before Data04.
struct CountedStr {
    uint32_t Allocator00;
    uint8_t* Data04;
    uint32_t Length08;
    uint32_t Capacity0c;
};
struct FileWrapper {
    uint8_t Body00[0x14];
};
struct VduText {
    int32_t Kind00;
    uint32_t Vtable04;
    uint8_t Unknown08[0x2c];
    int32_t Unknown34;
    void* Source38;       // holds the path strings
    int32_t Labels3c[8];  // one 4-byte label object each, or 0
};
#pragma pack(pop)

// Constructs the VDU text table: builds the unicode text file name from the source's strings, opens
// the file and looks up the eight labels.
// Name: provisional, from gp4-decomp by deoka31 (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x004820d0
VduText* __fastcall CGP4VduText_ctor(VduText* self, void* /*edx*/, int32_t arg1, void* source, int32_t kind) {
    gp4::thiscall_<0x0046bba0, int>(&self->Vtable04);
    self->Vtable04 = 0x005f0818;
    self->Unknown34 = arg1;
    self->Kind00 = kind;
    self->Source38 = source;

    CountedStr fileName;
    {
        CountedStr folder, language, joined, named;
        void* tail = gp4::thiscall_<0x00476450, void*>(source, &language);
        void* start = gp4::thiscall_<0x00476320, void*>(self->Source38, &folder);
        void* head = gp4::cdecl_<0x00475cf0, void*>(&joined, start, GP4_ARRAY(const char, 0x0063e88c));
        void* full = gp4::cdecl_<0x00475e20, void*>(&named, head, tail);
        gp4::cdecl_<0x00475cf0, void*>(&fileName, full, ".uni");
        gp4::thiscall_<0x00471df0, int>(&named, 1);
        gp4::thiscall_<0x00471df0, int>(&joined, 1);
        gp4::thiscall_<0x00471df0, int>(&folder, 1);
        gp4::thiscall_<0x00471df0, int>(&language, 1);
    }

    FileWrapper file;
    {
        CountedStr modeArg, nameArg;
        gp4::thiscall_<0x00471ce0, int>(&modeArg, GP4_ARRAY(const char, 0x00642984), &kind);
        gp4::thiscall_<0x00477bb0, int>(&nameArg, &fileName);
        gp4::thiscall_<0x00471110, int>(&file, nameArg, modeArg, 0x43);
    }

    if ((gp4::thiscall_<0x004712c0, int>(&file) & 0xff) == 0) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)("CGP4VduText::CGP4VduText - failed to open unicode text file.\n");
        gp4::thiscall_<0x00471250, int>(&file);
        gp4::thiscall_<0x00471df0, int>(&fileName, 1);
        return self;
    }

    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x005f02a8);
    void* mem;

#define LOOKUP_LABEL(index, label)    \
    mem = heapAlloc(getHeap(), 0, 4); \
    self->Labels3c[index] = mem != nullptr ? gp4::thiscall_<0x00481660, int32_t>(mem, &file, label) : 0;

    LOOKUP_LABEL(0, "TEXT_POS")
    LOOKUP_LABEL(1, "TEXT_N")
    LOOKUP_LABEL(2, "TEXT_DRIVER")
    LOOKUP_LABEL(3, GP4_ARRAY(const char, 0x00643000))  // "TEXT_LAPTIME"
    LOOKUP_LABEL(4, "TEXT_TIME")
    LOOKUP_LABEL(5, "TEXT_MINS")
    LOOKUP_LABEL(6, "TEXT_CARS_OUT")
    LOOKUP_LABEL(7, "TEXT_PRESSN")
#undef LOOKUP_LABEL

    gp4::thiscall_<0x00471330, int>(&file);
    gp4::thiscall_<0x00471250, int>(&file);
    uint8_t* data = fileName.Data04;
    if (data != nullptr) {
        uint8_t* block = data - 1;
        uint8_t count = *block;
        if (count != 0 && count != 0xff) {
            *block = static_cast<uint8_t>(count - 1);
        } else {
            GP4_IAT(HeapFree_t, 0x005f02a0)(getHeap(), 0, block);
        }
    }
    return self;
}
GP4_IMPL(0x004820d0, CGP4VduText_ctor,
         "thiscall(ptr[0x100]:bytes, i32, ptr[0x100]:{0x10:u32[0..3], 0x14:u8{=0,0x41}, 0x18:ptr[0x80]+1:u8{=1,2,0x41,0x42}, "
         "0x1c:u32[0..0x10], 0x20:u32{=0x20}, 0x24*4/16:u8{=0,0x41}, 0x28*4/16:ptr[0x80]+1:u8{=1,2,0x41,0x42}, "
         "0x2c*4/16:u32[0..0x10], 0x30*4/16:u32{=0x20}}, i32) -> i32; allocfail=4#8")
