#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);
typedef int(__stdcall* HeapFree_t)(void*, uint32_t, void*);

#pragma pack(push, 1)
struct Obj_004683c0 {
    uint8_t Unknown00[0x138];
    void* Buf138;
    uint8_t Unknown13c[0x34];
    int Count170;
    uint8_t* Items174;
    int Count178;
    uint8_t Unknown17c[4];
    int Count180;
    uint8_t Unknown184[4];
    uint8_t* Items188;
    void* Buf18c;
    void* Buf190;
    void* Buf194;
    uint8_t Unknown198[4];
    uint8_t Flag19c;
};
#pragma pack(pop)

// Releases the render buffers and allocates new ones for the given element counts, running the
// constructors of the 0x60-byte and 0x40-byte element arrays.
// FUNCTION: GP4 0x004683c0
void __fastcall FUN_004683c0(Obj_004683c0* self, void* /*edx*/, int count178, int count180,
                             int count170, int flag) {
    self->Flag19c = (uint8_t)flag;
    gp4::thiscall_<0x00466820, void>(self);

    const HeapFree_t heapFree = GP4_IAT(HeapFree_t, 0x005f02a0);
    const GetProcessHeap_t getHeap = GP4_IAT(GetProcessHeap_t, 0x005f02a4);
    if (self->Count170 != 0) {
        void* p = self->Items174;
        self->Count170 = 0;
        heapFree(getHeap(), 0, p);
        self->Items174 = 0;
    }
    if (self->Buf138 != 0) {
        heapFree(getHeap(), 0, self->Buf138);
        self->Buf138 = 0;
    }

    self->Count178 = count178;
    self->Count180 = count180;
    self->Count170 = count170;

    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x005f02a8);
    if (count178 != 0) {
        uint8_t* p = (uint8_t*)heapAlloc(getHeap(), 0, count178 * 0x60);
        if (p != 0) {
            uint8_t* item = p + 0x20;
            for (int i = count178 - 1; i >= 0; --i) {
                gp4::thiscall_<0x00459750, uint32_t>(item);
                item += 0x60;
            }
        }
        self->Items188 = p;
    }
    if (count180 != 0)
        self->Buf18c = heapAlloc(getHeap(), 0, count180 * 0xc);

    int n = self->Count170;
    if (n != 0) {
        uint8_t* q = (uint8_t*)heapAlloc(getHeap(), 0, n << 6);
        if (q != 0) {
            uint8_t* item = q;
            for (int i = n - 1; i >= 0; --i) {
                gp4::thiscall_<0x004597f0, int>(item);
                item += 0x40;
            }
        }
        self->Items174 = q;
    }
    if (count180 != 0) {
        self->Buf190 = heapAlloc(getHeap(), 0, count180 * 4);
        self->Buf194 = heapAlloc(getHeap(), 0, count180 * 4);
    }
}
GP4_IMPL(0x004683c0, FUN_004683c0, "thiscall(ptr[0x1a0]:{*bytes,0x130:u32{=0}, 0x134:u32{=0}, 0x138:nptr[16]:bytes, 0x13c:u32{=0}, 0x140:u32{=0}, 0x144:i32{=-1}, 0x160:nptr[16]:bytes, 0x170:u32{=0,1,2}, 0x174:nptr[16]:bytes}, i32[0..3], i32[0..3], i32[0..3], i32) -> void; allocfail=3")
