#include <gp4/gp4.h>
#include <gp4/types/Class_005f0b44.h>

#pragma pack(push, 1)
// The owner object (owner_004): only its +0x1b0 element count is read here; 0x00457b80
// consumes the whole record table when it is called with it as `this`.
struct Owner_004aed60 {
    uint8_t Unknown00[0x1b0];
    uint32_t Count1b0;
};

// 12-byte record appended to items12_024: {dword element index, int32 owner-entry index, float key},
// qsorted descending on Key by comparator 0x004aa920.
struct Item_004aed60 {
    uint32_t Element;
    int32_t Item;
    float Key;
};
#pragma pack(pop)

// Gather pass over the owner's elements: for every element whose flags8_020 byte is set it asks
// 0x00457b80 for the entry's sphere (center into `sphere`), frustum-tests it (0x00446620, planes in
// `frustum`, `&view` read as the radius float) and transforms the center through the matrix `view`
// (thunk 0x0055bd51, D3DX dispatch), then appends {element, owner-entry index, projected.z + view's
// bits as float} to items12_024. Then qsorts the appended records by key descending (CRT qsort
// 0x005daeba, comparator 0x004aa920). When mode_00c is set it early-outs with emit_028 = 1 instead.
// FUNCTION: GP4 0x004aed60
void __fastcall FUN_004aed60(Class_005f0b44* self, void* /*edx*/, void* view, void* frustum) {
    if (self->count_010 != 0) {
        if (self->mode_00c != 0) {
            self->emit_028 = 1;
            return;
        }
        Owner_004aed60* owner = (Owner_004aed60*)self->owner_004;
        void* const view0 = view;   // ebp: the callee's &param_2 out-write can clobber the slot
        self->emit_028 = 0;
        uint32_t nextItem = 0;
        uint32_t element = 0;
        do {
            int32_t item;
            if (nextItem < owner->Count1b0) {
                item = (int32_t)nextItem;
                nextItem = nextItem + 1;
            } else {
                item = -1;
            }
            if (((const uint8_t*)self->flags8_020)[element] != 0) {
                float sphere[4];
                gp4::thiscall_<0x00457b80, int>(self->owner_004, sphere, &view, item);
                int hit = gp4::cdecl_<0x00446620, int>(*(void**)&frustum, &view, sphere, 0, 0, 0);
                if (hit != 0) {
                    float projected[4];   // the thunk's SSE path writes a full 16-byte movups
                    gp4::stdcall_<0x0055bd51, void>(projected, sphere, view0);
                    Item_004aed60* rec = (Item_004aed60*)self->items12_024 + self->emit_028;
                    rec->Key = projected[2] + *(const float*)&view;
                    rec->Item = item;
                    rec->Element = element;
                    self->emit_028 = self->emit_028 + 1;
                }
            }
            element = element + 1;
        } while (element < (uint32_t)self->count_010);
        gp4::cdecl_<0x005daeba, void>(self->items12_024, self->emit_028, 0xc, (void*)0x004aa920);
    }
}
GP4_IMPL(0x004aed60, FUN_004aed60, "thiscall(ptr[0x30]:{0x4:ptr[0x2a0]:{0x1b0:u32[4..8], 0x1b4:ptr[0xd8]:{4*4/0x34:nptr[0x208]:{0x1b4:ptr[0xd8]:{0x8*4/0x34:ptr[0x10]:{8:ptr[0x260]:f32}, 0xc*4/0x34:i32[0..3]}, 0x1f8:u8{=0,1}, 0x1fc:i32[0..3]}, 8*4/0x34:ptr[0x10]:{4:ptr[0x100]:{*bytes, 0x4*4/0x3c:f32{=0.0,1e-20,1e-6,0.5,-3.0}, 0x8*4/0x3c:f32, 0xc*4/0x3c:f32, 0x10*4/0x3c:f32, 0x38*4/0x3c:u8{=0,1}}, 8:ptr[0x260]:{*bytes, 0x8c*4/0x94:ptr[0x48]:f32, 0x90*4/0x94:u8{=0,1}}}, 0xc*4/0x34:i32[0..3]}, 0x294:u8{=0}}, 0xc:u8{=0,1}, 0x10:u32[0..4], 0x20:ptr[0x10]:u8{=0,1}, 0x24:ptr[0x40]:bytes}, ptr[0x40]:f32, ptr[0x60]:{0x40*4/4:f32}) -> void; gfields={0x009e8584:u32{=0x0058f940}, 0x009e8598:u32{=0x0058e330}, 0x009e85a8:u32{=0x0058fa00}, 0x009e8754:u32{=2}}")
