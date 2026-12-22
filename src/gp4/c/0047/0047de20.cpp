#include <gp4/gp4.h>
#include <gp4/types/GP4ScreenTextObject.h>

typedef void*(__stdcall* GetProcessHeap_t)(void);
typedef int(__stdcall* HeapFree_t)(void* heap, uint32_t flags, void* mem);

// 16-byte temporary built by AnsiStr_CopyAssign from the first stack arguments and handed by value to GP4ScreenObject_Constructor.
struct Temp_0047de20 {
    uint32_t v[4];
};

// Constructor: builds the temporary, runs the base constructor, stamps the vtable and stores the
// last argument at +0xc0; then releases the reference-counted string a2 (count byte just before it).
// FUNCTION: GP4 0x0047de20
GP4ScreenTextObject* __fastcall GP4ScreenTextObject_Constructor(GP4ScreenTextObject* self, void* /*edx*/, int a1, char* a2, int a3, int a4,
                                              int a5, int a6, int a7, int a8) {
    Temp_0047de20 tmp;
    gp4::thiscall_<0x00477bb0, int>(&tmp, &a1);
    gp4::thiscall_<0x0047dba0, int>(self, a5, tmp.v[0], tmp.v[1], tmp.v[2], tmp.v[3], a8, a7);
    self->field_0c0 = (void*)a6;
    self->vtable = (const void*)0x005f0884;
    if (a2 != nullptr) {
        char* base = a2 - 1;
        char count = *base;
        if (count != 0 && count != -1) {
            *base = count - 1;
        } else {
            GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, base);
        }
    }
    return self;
}
GP4_IMPL(0x0047de20, GP4ScreenTextObject_Constructor,
         "thiscall(ptr[0x100]:bytes, i32, nptr[0x40]+4:u8{0,0xff,1,5}, i32[0..8], i32[0..16], i32, i32, i32, i32) -> i32")
