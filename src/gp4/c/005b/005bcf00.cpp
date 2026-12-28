#include <gp4/gp4.h>
#include <gp4/types/Class_005fa374.h>

#pragma pack(push, 1)
struct List_005bcf00 {
    uint8_t Unknown00[8];
    Class_005fa374* First08;
};
#pragma pack(pop)

typedef void(__fastcall* GetValue_t)(Class_005fa374* item, void* /*edx*/, void* out);

// Allocates `size` bytes and has the item's typed getter (vtable byte offset `slot`) write its value there.
static void* FetchValue(Class_005fa374* item, uint32_t size, uint32_t slot) {
    void* value = gp4::cdecl_<0x00446a40, void*>(size);
    (*reinterpret_cast<GetValue_t* const*>(item))[slot / 4](item, nullptr, value);
    return value;
}

// Writes the value of every active item of the list to the stream object at 0x00b36ab0 (0x005bbbb0: index,
// type, value). The value is fetched into a temporary block, freed afterwards; a type 3 item (string) hands
// over its own buffer, which is not freed.
// The caller can read edx after the call: it is passed through the last callees as in the original.
// FUNCTION: GP4 0x005bcf00
void __cdecl FUN_005bcf00(gp4::Regs* r) {
    for (Class_005fa374* item = reinterpret_cast<List_005bcf00*>(r->ecx)->First08; item != nullptr;
         item = reinterpret_cast<Class_005fa374*>(item->field_10)) {
        void* value = nullptr;
        if (item->field_0d != 0) {
            switch (item->field_04) {
            case 1:
            case 4:
                value = FetchValue(item, 4, 0x44);
                break;
            case 5:
                value = FetchValue(item, 1, 0x3c);
                break;
            case 2:
                value = FetchValue(item, 4, 0x40);
                break;
            case 3:
                value = gp4::thiscall_<0x005cb4c0, void*>(item);
                break;
            }
            const uint32_t index = static_cast<uint32_t>(item->field_08);
            const uint32_t args[3] = {index, item->field_04, reinterpret_cast<uint32_t>(value)};
            r->ecx = 0x00b36ab0;
            r->edx = index;
            gp4::call_regs_stdcall(0x005bbbb0, *r, args);
        }
        if (item->field_04 != 3) {
            const uint32_t args[1] = {reinterpret_cast<uint32_t>(value)};
            gp4::call_regs_cdecl(0x00446a60, *r, args);
        }
    }
}
GP4_IMPL(0x005bcf00, FUN_005bcf00, "regs(ecx:ptr[0x10]:{8:nptr[0x34]:{0:u32{=0x005fa3e8}, 4:u32{=1}, 8:u32[0..56], 0xd:u8{=0,1,1}, 0x20:u32, 0x10:nptr[0x34]:{0:u32{=0x005fa4d0}, 4:u32{=2}, 8:u32[0..56], 0xd:u8{=0,1,1}, 0x20:f32, 0x10:nptr[0x34]:{0:u32{=0x005fa544}, 4:u32{=3}, 8:u32[0..56], 0xd:u8{=0,1,1}, 0x24:ptr[0x20]:{0:u16{=0,0x41},2:u16{=0,0x42},4:u16{=0}}, 0x10:nptr[0x34]:{0:u32{=0x005fa62c}, 4:u32{=5}, 8:u32[0..56], 0xd:u8{=0,1,1}, 0x18:u8{=0,1}, 0x10:nptr[0x34]:{0:u32{=0x005fa5b8}, 4:u32{=4}, 8:u32[0..56], 0xd:u8{=0,1,1}, 0x24:u32, 0x10:nptr[0x34]:{0:u32{=0x005fa45c}, 4:u32{=6}, 8:u32[0..56], 0xd:u8{=0,1}, 0x18:u32}}}}}}}, edx:u32) -> (edx); gfields={0x00b36ab4:u32[0..7], 0x00b476f8*8/4:ptr[0x40]:{0:ptr[0x400]:bytes, 4:u32{=0x200}, 8:ptr[0x400]:bytes, 0xc:u32{=0x10a}, 0x18:u32{=0x400}}}")
