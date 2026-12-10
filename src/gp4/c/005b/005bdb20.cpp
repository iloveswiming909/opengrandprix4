#include <gp4/gp4.h>
#include <gp4/types/Class_005fa138.h>

#pragma pack(push, 1)
struct Node_005bdb20 {
    int32_t Field0;
    uint8_t Unknown04[4];
    int32_t Field8;
    uint8_t Unknown0c[4];
    void* Obj10;
    void* Obj14;
    Node_005bdb20* Next18;
};
#pragma pack(pop)

typedef void(__fastcall* Slot30_005bdb20)(void* self, const uint32_t* vtable);

static inline void ReadField(void* dst, int32_t size, int32_t handle) {
    gp4::cdecl_<0x005c2890, uint32_t>(dst, size, 1, handle);
}

// Deserialises the object from stream `handle` (counterpart of the writer 0x005bd9c0): the base part through
// 0x005ce4e0, the fields at +0x17c/+0x180/+0x188/+0x178/+0x190/+0x194, then (by the file version at 0x00b2ec24) the
// node list at +0x174 (each node built with 0x005cf760 and filled by 0x005d2050 on its two objects) and the
// trailing flags and words; finishes with vtable slot +0x30.
// FUNCTION: GP4 0x005bdb20
void __fastcall FUN_005bdb20(Class_005fa138* self, void* /*edx*/, int32_t handle) {
    int32_t n = 0;
    gp4::thiscall_<0x005ce4e0, int>(self, handle);
    ReadField(&GP4_FIELD(int32_t, self, 0x17c), 4, handle);
    ReadField(&self->field_180, 4, handle);
    ReadField(&self->field_188, 4, handle);
    ReadField(&self->field_178, 4, handle);
    ReadField(&GP4_FIELD(int32_t, self, 0x190), 4, handle);
    ReadField(&GP4_FIELD(int32_t, self, 0x194), 4, handle);
    if (GP4_GLOBAL(int32_t, 0x00b2ec24) >= 0x3fd) {
        int32_t count;
        ReadField(&count, 4, handle);
        for (int32_t i = 0; i < count; i++) {
            int32_t key;
            ReadField(&key, 4, handle);
            void* mem = gp4::cdecl_<0x00446a40, void*>(0x1c);
            Node_005bdb20* node = nullptr;
            if (mem != nullptr) {
                node = gp4::thiscall_<0x005cf760, Node_005bdb20*>(mem, self->field_28, key);
            }
            if (GP4_GLOBAL(int32_t, 0x00b2ec24) >= 0x422) {
                ReadField(&node->Field8, 4, handle);
            }
            ReadField(&n, 4, handle);
            gp4::thiscall_<0x005d2050, int>(node->Obj10, handle, n);
            node->Next18 = static_cast<Node_005bdb20*>(self->field_174);
            self->field_174 = node;
            if (GP4_GLOBAL(int32_t, 0x00b2ec24) >= 0x44b) {
                ReadField(&n, 4, handle);
                gp4::thiscall_<0x005d2050, int>(node->Obj14, handle, n);
            }
        }
    }
    if (GP4_GLOBAL(int32_t, 0x00b2ec24) >= 0x40a) {
        ReadField(&GP4_FIELD(uint8_t, self, 0x5d1), 1, handle);
        ReadField(&GP4_FIELD(uint8_t, self, 0x5d0), 1, handle);
    }
    if (GP4_GLOBAL(int32_t, 0x00b2ec24) >= 0x41a) {
        ReadField(&GP4_FIELD(int32_t, self, 0x5d4), 4, handle);
    }
    if (GP4_GLOBAL(int32_t, 0x00b2ec24) >= 0x436) {
        ReadField(&GP4_FIELD(int32_t, self, 0x5d8), 4, handle);
    }
    if (GP4_GLOBAL(int32_t, 0x00b2ec24) >= 0x43e) {
        ReadField(&GP4_FIELD(int32_t, self, 0x160), 4, handle);
        gp4::thiscall_<0x005c0230, int>(self, GP4_FIELD(int32_t, self, 0x160));
    }
    if (GP4_GLOBAL(int32_t, 0x00b2ec24) >= 0x447) {
        ReadField(&GP4_FIELD(uint8_t, self, 0x5dc), 1, handle);
    }
    const uint32_t* vtable = static_cast<const uint32_t*>(self->vtable);
    reinterpret_cast<Slot30_005bdb20>(vtable[0x30 / 4])(self, vtable);
}
// Test stream: zero bytes (every count and sub-object read by 0x005ce4e0/0x005d2050 stays on its empty path)
// except the node count, at offset 0xad for versions 0x44a/0x500 and 0x94 for 0x410 (after the 0x95 bytes 0x005ce4e0 reads and the six
// dwords here), and the node keys and trailing fields after it. Pinned: non-empty 0x005d2050 tables are not
// exercised (strengthen).
GP4_IMPL(0x005bdb20, FUN_005bdb20, "thiscall(ptr[0x5e0]:layout=type_Class_005fa138, i32[0..7]) -> void; gfields={0x00b2ec24:u32{=0x3fc,0x410,0x44a,0x500}, 0x00b47670*32/4:ptr[0x200]:{0x94:i32{=0,1,2}, 0x98:i32[0..0xffff], 0xa0:i32[0..0xffff], 0xad:i32{=0,1,2}, 0xb1:i32[0..0xffff], 0xb5:i32, 0xc1:i32[0..0xffff], 0xd1:u8{=0,1}, 0xd2:u8{=0,1}, 0xd3:i32, 0xd7:i32, 0xdb:i32, 0xdf:u8}, 0x00b476b0*32/4:i32{=0x200}, 0x00b476d0*32/4:i32{=0}, 0x00b4771b*8/1:u8{=0}}")
