#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Rec12_004c9060 {
    uint32_t V00;
    uint32_t V04;
    uint32_t V08;
};
struct VecObj_004c9060 {
    uint32_t Alloc00;                    // allocator byte (only +0 written by callers)
    Rec12_004c9060* First04;             // _First
    Rec12_004c9060* Last08;              // _Last
    Rec12_004c9060* End0c;               // _End
};
#pragma pack(pop)

typedef void* (__stdcall* GetProcessHeap_t)();
typedef void* (__stdcall* HeapAlloc_t)(void*, uint32_t, uint32_t);
typedef int (__stdcall* HeapFree_t)(void*, uint32_t, void*);

// std::vector<Rec12>::insert(pos, n, val): the MSVC6 _Insert_n body on the vector member the
// caller 0x004c7d70 keeps at object+0x144 (_First/+0x148, _Last/+0x14c, _End/+0x150). Called as
// insert(end(), 1, &rec) to append {opcode,a,b} triples. In-place: when n exceeds the tail the
// tail is move-constructed past _Last, the overflow filled, then the vacated range assigned;
// otherwise the last n elements are copy-constructed at _Last, the middle shifted back and the
// first n assigned. Otherwise a new buffer of size()+max(n,size()) elements is heap-allocated,
// filled around pos, the old buffer freed.
// FUNCTION: GP4 0x004c9060
void __fastcall FUN_004c9060(VecObj_004c9060* self, void* /*edx*/, Rec12_004c9060* pos,
                             uint32_t n, const Rec12_004c9060* val) {
    Rec12_004c9060* first = self->First04;
    Rec12_004c9060* last = self->Last08;
    if ((uint32_t)(self->End0c - last) >= n) {
        if ((uint32_t)(last - pos) < n) {
            for (Rec12_004c9060* s = pos, *d = pos + n; s != last; ++s, ++d)
                if (d != 0) *d = *s;
            uint32_t rem = n - (uint32_t)(last - pos);
            for (Rec12_004c9060* d = last; rem != 0; --rem, ++d)
                if (d != 0) *d = *val;
            for (Rec12_004c9060* s = pos; s != last; ++s)
                *s = *val;
            self->Last08 = last + n;
        } else if (n != 0) {
            Rec12_004c9060* oend = last;
            Rec12_004c9060* d = oend;
            for (Rec12_004c9060* s = oend - n; s != oend; ++s, ++d)
                if (d != 0) *d = *s;
            Rec12_004c9060* s = oend - n;
            Rec12_004c9060* b = oend;
            while (s != pos) {
                --s;
                --b;
                *b = *s;
            }
            for (Rec12_004c9060* f = pos; f != pos + n; ++f)
                *f = *val;
            self->Last08 = last + n;
        }
        return;
    }
    uint32_t size_ = first ? (uint32_t)(last - first) : 0;
    uint32_t grow = first ? (n < size_ ? size_ : n) : n;
    uint32_t newcap = size_ + grow;
    if ((int32_t)newcap < 0) newcap = 0;
    Rec12_004c9060* nb = (Rec12_004c9060*)GP4_IAT(HeapAlloc_t, 0x005f02a8)(
        GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, newcap * 12);
    Rec12_004c9060* d = nb;
    for (Rec12_004c9060* s = first; s != pos; ++s, ++d)
        if (d != 0) *d = *s;
    for (uint32_t i = n; i != 0; --i, ++d)
        if (d != 0) *d = *val;
    for (Rec12_004c9060* s = pos; s != last; ++s, ++d)
        if (d != 0) *d = *s;
    GP4_IAT(HeapFree_t, 0x005f02a0)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, first);
    self->End0c = nb + newcap;
    self->First04 = nb;
    self->Last08 = nb + size_ + n;
}
GP4_IMPL(0x004c9060, FUN_004c9060,
         "thiscall(ptr[0x10]:{4:u32{=0xa52060}, 8:u32{=0xa52078,0xa520c0}, 0xc:u32{=0xa520c0,0xa520f0}}, i32{=0xa52060,0xa5206c,0xa52078}, i32[0..12], ptr[0x10]:bytes) -> void; gfields={0xa52060*36/4:i32}")
