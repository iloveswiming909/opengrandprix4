#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Elem12 { uint32_t a, b, c; };
struct Vec12 { uint32_t alloc; Elem12* first; Elem12* last; Elem12* end; };
#pragma pack(pop)

typedef void* (__stdcall *GetProcessHeap_t)();
typedef void* (__stdcall *HeapAlloc_t)(void*, uint32_t, uint32_t);
typedef int (__stdcall *HeapFree_t)(void*, uint32_t, void*);

// MSVC6 std::vector<12-byte element>::insert of one value before pos; returns the inserted position.
// Name: provisional, from gp4-decomp by deoka31 (MIT, github.com/deoka31/gp4-decomp).
// FUNCTION: GP4 0x004c8e00
Elem12* __fastcall STLVector12B_InsertOne(Vec12* self, void* /*edx*/, Elem12* pos, const Elem12* val) {
    int off = pos - self->first;
    if ((uint32_t)(self->end - self->last) < 1) {
        uint32_t grow;
        if (self->first == 0 || (grow = (uint32_t)(self->last - self->first)) <= 1) {
            grow = 1;
        }
        int size = self->first == 0 ? 0 : self->last - self->first;
        int cap = size + grow;
        int n = cap;
        if (n < 0) {
            n = 0;
        }
        Elem12* mem = (Elem12*)GP4_IAT(HeapAlloc_t, 0x005f02a8)(
            GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, n * sizeof(Elem12));
        Elem12* d = mem;
        for (Elem12* p = self->first; p != pos; ++p, ++d) {
            gp4::cdecl_<0x004c9420, int>(d, p);
        }
        gp4::cdecl_<0x004c9420, int>(d, val);
        gp4::thiscall_<0x004c93a0, int>(self, pos, self->last, d + 1);
        gp4::thiscall_<0x004c9050, void>(self, self->first, self->last);
        GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, self->first);
        self->end = mem + cap;
        int count = gp4::thiscall_<0x004c9030, int>(self);
        self->first = mem;
        self->last = mem + (count + 1);
    } else if ((uint32_t)(self->last - pos) < 1) {
        gp4::thiscall_<0x004c93a0, int>(self, pos, self->last, pos + 1);
        gp4::thiscall_<0x004c93e0, void>(self, self->last, 1 - (self->last - pos), val);
        Elem12* stop = self->last;
        for (Elem12* p = pos; p != stop; ++p) {
            p->a = val->a;
            p->b = val->b;
            p->c = val->c;
        }
        self->last++;
    } else {
        gp4::thiscall_<0x004c93a0, int>(self, self->last - 1, self->last, self->last);
        Elem12* d = self->last;
        Elem12* s = d - 1;
        while (pos != s) {
            --s;
            --d;
            d->a = s->a;
            d->b = s->b;
            d->c = s->c;
        }
        for (Elem12* p = pos; p != pos + 1; ++p) {
            p->a = val->a;
            p->b = val->b;
            p->c = val->c;
        }
        self->last++;
    }
    return self->first + off;
}
GP4_IMPL(0x004c8e00, STLVector12B_InsertOne, "thiscall(ptr[0x10]:msvcvec[record=0xc,first=4,last=8,end=0xc,size=0..8,spare=0..4], vecpos[arg0], ptr[0x10]:bytes) -> u32")
