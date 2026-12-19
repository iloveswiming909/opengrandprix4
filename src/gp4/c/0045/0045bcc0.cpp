#include <gp4/gp4.h>

#pragma pack(push, 1)
struct ReleasableObject_0045bcc0 { const uint32_t* Vtable00; };
struct Owner_0045bcc0 {
    uint32_t Unknown00;
    void* Slots04;                      // slot table (this of 0x00451220 and 0x0044f350)
};
struct Holder_0045bcc0 {
    Owner_0045bcc0* Owner00;
    int32_t Index04;                    // slot index, -1 = none
    ReleasableObject_0045bcc0* Object08;
    uint32_t Handle0c;                  // handle released by 0x0044f350
};
#pragma pack(pop)

typedef void(__stdcall* ReleaseFn_0045bcc0)(ReleasableObject_0045bcc0*);

// Destroys the holder *pp: drops its slot reference (0x00451220), releases the object at +8
// through vtable slot 2, releases the handle at +0xc (0x0044f350), frees the holder (CRT free)
// and clears *pp. eax is left as the original leaves it: 0 (the null holder) or free's result.
// FUNCTION: GP4 0x0045bcc0
int __cdecl FUN_0045bcc0(Holder_0045bcc0** pp) {
    Holder_0045bcc0* h = *pp;
    int result = reinterpret_cast<int>(h);
    if (h != nullptr) {
        const int32_t index = h->Index04;
        if (index != -1) {
            gp4::thiscall_<0x00451220, int>(h->Owner00->Slots04, index);
        }
        ReleasableObject_0045bcc0* obj = (*pp)->Object08;
        if (obj != nullptr) {
            reinterpret_cast<ReleaseFn_0045bcc0>(obj->Vtable00[2])(obj);
            (*pp)->Object08 = nullptr;
        }
        gp4::thiscall_<0x0044f350, int>((*pp)->Owner00->Slots04, &(*pp)->Handle0c);
        result = gp4::cdecl_<0x005dc114, int>(*pp);
        *pp = nullptr;
    }
    return result;
}
GP4_IMPL(0x0045bcc0, FUN_0045bcc0, "cdecl(ptr[8]:{0:nptr[0x40]:{0:ptr[0x10]:{4:ptr[0xba0]:{0x24:ptr[0xa0]:{0*2/0x4c:u32{=0,1,2}, 4*2/0x4c:nptr[0x10]:bytes, 0x38*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x40*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}, 0x44*2/0x4c:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0,0x005a8270}}}}, 0xb80:u32{=0,1,2,3}, 0xb90:ptr[0x40]:{0x8*3/0xc:u32{=0x00a80100,0x00a80200,0}}}}, 4:i32{=-1,0,1}, 8:nptr[0x10]:{0:ptr[0x10]:{8:u32{=0x005a82b0}}}, 0xc:u32{=0x00a80100,0x00a80200,0x00a80400,0}}}) -> void; gfields={0x00a80000*0x500/1:u8, 0x00a80100:u32{=0x00a80300}, 0x00a80200:u32{=0x00a80300}, 0x00a80308:u32{=0x0046b3c0}}")
