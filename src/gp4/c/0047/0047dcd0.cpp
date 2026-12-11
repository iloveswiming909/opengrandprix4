#include <gp4/gp4.h>
#include <gp4/types/Class_005f0850.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

// Destructor body of the 0x005f0850 family: stores the vtable and releases the two CountedStrings
// (+0xa0 first, then +0x04): a count of 0 or 0xff frees the block, any other count is decremented;
// their data/length/capacity words are cleared. eax (read by the caller) ends as the last release
// left it: 0 when the string at +0x04 was empty, else the block address or the HeapFree result.
// FUNCTION: GP4 0x0047dcd0
uint32_t __fastcall Class_005f0850_DestructorBody(Class_005f0850* self) {
    HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
    GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    self->vtable = reinterpret_cast<const void*>(0x005f0850);
    uint8_t* data = self->field_0a0.data;
    if (data != nullptr) {
        uint8_t count = data[-1];
        if (count == 0 || count == 0xff) {
            heapFree(getHeap(), 0, data - 1);
        } else {
            data[-1] = static_cast<uint8_t>(count - 1);
        }
    }
    self->field_0a0.data = nullptr;
    self->field_0a0.field_08 = 0;
    self->field_0a0.field_0c = 0;
    uint32_t result = 0;
    data = self->field_004.data;
    if (data != nullptr) {
        uint8_t count = data[-1];
        result = reinterpret_cast<uint32_t>(data - 1);
        if (count == 0 || count == 0xff) {
            result = static_cast<uint32_t>(heapFree(getHeap(), 0, data - 1));
        } else {
            data[-1] = static_cast<uint8_t>(count - 1);
        }
    }
    self->field_004.data = nullptr;
    self->field_004.field_08 = 0;
    self->field_004.field_0c = 0;
    return result;
}
GP4_IMPL(0x0047dcd0, Class_005f0850_DestructorBody, "thiscall(ptr[0x100]:{0xa4:nptr[0x10]+1:{0:u8{=0,1,2,0xff}}, 8:nptr[0x10]+1:{0:u8{=0,1,2,0xff}}}) -> u32")
