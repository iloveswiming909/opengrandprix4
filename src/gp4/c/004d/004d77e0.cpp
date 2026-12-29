#include <gp4/gp4.h>
#include <gp4/types/GPAudio.h>
#include <gp4/types/Class_005f9e74.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t size);
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

// The audio driver at GPAudio +0x238 (CAAudioDriverDX8EAX, vtable 0x005f9c80): slot 8 (0x005a9e90) binds a voice
// to every sample of a bank.
typedef int32_t(__fastcall* DriverBindBank_t)(void* driver, void* edx, SampleBank* bank);
static const int kBindBankSlot = 0x20 / 4;

// Kept out of line: with both seeks inlined the compiler forms the address of 0x4d4770 from that of 0x4d4720.
static __declspec(noinline) void Seek(void* file, int offset, int origin) {
    gp4::cdecl_<0x004d4720, int>(file, offset, origin);
}

// Virtual slot 1 of the sound manager: loads the sample bank file `name` with the path prefix `prefix` (null: the
// default one), hands the bank to the driver and returns it. Returns null when the file does not open, there is
// no memory for it or its contents are bad; in the last case the file stays open.
// Name: provisional, from the class (GPAudio, slot 1) and the "HIAS"/"samb" bank reader 0x005b0f10 it runs.
// FUNCTION: GP4 0x004d77e0
SampleBank* __fastcall GPAudio_LoadSampleBank(GPAudio* self, void* /*edx*/, const char* prefix, const char* name) {
    gp4::cdecl_<0x005ae990, void>();
    SampleBank* bank = nullptr;

    const char* previousPrefix = gp4::cdecl_<0x004d47f0, const char*>();
    gp4::cdecl_<0x004d47d0, uint32_t>(prefix);
    void* file = gp4::cdecl_<0x004d4690, void*>(name, 0);
    gp4::cdecl_<0x004d47d0, uint32_t>(previousPrefix);
    if (file == nullptr) {
        return nullptr;
    }

    Seek(file, 0, 2);
    const uint32_t size = gp4::cdecl_<0x004d4770, uint32_t>(file);
    Seek(file, 0, 0);
    void* data = GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, size);
    if (data != nullptr) {
        gp4::cdecl_<0x004d4790, uint32_t>(file, data, size);
        Class_005f9e74 reader;
        gp4::thiscall_<0x005b0ed0, void*>(&reader);
        const int error = gp4::thiscall_<0x005b0f10, int>(&reader, data, size, self->object_238);
        GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, data);
        if (error != 0) {
            gp4::thiscall_<0x005b0f00, void>(&reader);
            return nullptr;
        }
        bank = gp4::thiscall_<0x005b17a0, SampleBank*>(&reader);
        void* driver = self->object_238;
        (*reinterpret_cast<DriverBindBank_t**>(driver))[kBindBankSlot](driver, nullptr, bank);
        gp4::thiscall_<0x005b0f00, void>(&reader);
    }
    gp4::cdecl_<0x004d4710, int>(file);
    return bank;
}
// Files "a..." are the good and bad bank images of 0x005b0f10, "c..." holds one sample with data and one record
// that reuses it. A full stream table (0x00b48ea0 = 0) makes the open fail, allocfail the file's buffer.
#define BAD_OR_GOOD_BANK "a*!:buf[0x80]:{0:u32{=0x53414948,0x53414948,0x53414948,0x53414948,0x53414948,0x53414948,1}, " \
    "4:u32{=0x626d6173,0x626d6173,0x626d6173,0x626d6173,0x626d6173,0x626d6173,1}, " \
    "8:u32{=0x64616568,0x64616568,0x64616568,0x64616568,0x64616568,0x64616568,1}, " \
    "0xd:u8{=10,10,10,10,9}, 0xf:u8{=2,2,2,1,0}, " \
    "0x12:u32{=0x686d6173,0x686d6173,0x686d6173,0x686d6173,0x686d6173,1,0x686d7367}, " \
    "0x17:u8{=0x16,0x16,0x16,0x16,0x16,0x15}, 0x19:u8{=8,0x10,3}, 0x1c:u8, 0x1d:u8, 0x21:u8{=8}, " \
    "0x23:u8{=0,1}, 0x24:u8, 0x25:u8, 0x29:u8{=4}, 0x2a:u32, " \
    "0x2e:u32{=0x646d6173,0x646d6173,0x646d6173,0x646d6173,0x646d6173,1}, 0x32:u32, 0x36:u32, " \
    "0x3a:u32{=0x686d7367,0x686d6173,0x686d7367,0x686d6173,1}, " \
    "0x3f:u8{=0x16,0x16,0x16,0x16,0x15,9}, 0x41:u8{=0,0,0,1}, 0x43:u8{=0,4}, " \
    "0x44:u32, 0x49:u8{=0,4}, 0x4b:u8{=0,1}, 0x51:u8{=0,4}, " \
    "0x52:u32{=0x646d6173,0x646d6173,0x646d6173,1}, 0x56:u32{=0x646d6173,0x646d6173,0x646d6173,1}, 0x5a:u32}"
#define GOOD_BANK "c*!:buf[0x80]:{0:u32{=0x53414948}, 4:u32{=0x626d6173}, 8:u32{=0x64616568}, 0xd:u8{=10}, " \
    "0xf:u8{=1,2}, 0x12:u32{=0x686d6173}, 0x17:u8{=0x16}, 0x19:u8{=8,0x10}, 0x1c*2/1:u8, 0x21:u8{=8}, " \
    "0x23:u8{=0,1}, 0x24*2/1:u8, 0x29:u8{=4}, 0x2a:u32, 0x2e:u32{=0x646d6173}, 0x32*2/4:u32, " \
    "0x3a:u32{=0x686d7367}, 0x3f:u8{=0xa}, 0x43:u8{=0,4}, 0x44:u32}"
GP4_IMPL(0x004d77e0, GPAudio_LoadSampleBank,
    "thiscall(ptr[0x240]:{*bytes, 0x238:ptr[0x100]:{0:u32{=0x005f9c80}, "
    "0xc:nptr[0x10]:{0:ptr[0x20]:{0x14:u32{=0x005a82b0,0x005a8270}}, 8:nptr[8]:{0:ptr[0x50]:{0x48:u32{=0x005a82a0}}}}, "
    "0x4c:u32{=0,1}}}, "
    "nptr[0x10]:{0:u32{=0x5c646e73,0x0000005c}}, "
    "ptr[0x10]:{0:u8{=0x61,0x63,0x63}, 1:u8[0x61..0x7a], 2:u32{=0x706d732e}}) -> i32; "
    "gfields={0x006604a8:u32{=0x009fb2d4,0,0x0063ea60}, 0x00a05c28:u32{=0}, 0x00a05c30:u32{=0,1}, 0x00a05c38:u32{=0}, "
    "0x00b48ea0:u32{=0x14,0x14,0x14,0x14,0x14,0x14,0x14,0}}; allocfail=0x80#4; "
    "files={" BAD_OR_GOOD_BANK ", " GOOD_BANK "}; cases=300")
