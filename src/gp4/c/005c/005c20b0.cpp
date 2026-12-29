#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Gadget_005c20b0;
typedef uint64_t(__fastcall* SlotFn_005c20b0)(Gadget_005c20b0* self, void* /*edx*/, int a, int b, int c, int d);
struct Gadget_005c20b0 {
    const uint8_t* Vtable00;
    uint8_t Unknown04[0x08];
    Gadget_005c20b0* Next0c;
    uint8_t Unknown10[0x20];
    int32_t Type30;
    uint8_t Unknown34[0x04];
    int32_t Field38;
    uint8_t Unknown3c[0x10];
    int32_t Field4c;
};
struct Holder_005c20b0 {
    uint8_t Unknown00[0x14];
    Gadget_005c20b0* Field14;
    Gadget_005c20b0* Field18;
    Gadget_005c20b0* Current1c;
    uint8_t Unknown20[0x28];
    int32_t Index48;
};
#pragma pack(pop)

// FUNCTION: GP4 0x005c20b0
void __fastcall FUN_005c20b0(Holder_005c20b0* self) {
    if (self->Field14 != 0) {
        self->Current1c = self->Field14;
    } else if (self->Index48 != 0) {
        Gadget_005c20b0** table = GP4_ARRAY(Gadget_005c20b0*, 0x00b3d52c);
        self->Current1c = table[self->Index48];
        while (self->Current1c != 0) {
            Gadget_005c20b0* cur = self->Current1c;
            if (cur->Field38 == 0) {
                /* continue */
            } else {
                int32_t t = cur->Field4c;
                if (t != 10 && t != 0 && t != 1 && t != 11) {
                    break;
                }
            }
            self->Current1c = cur->Next0c;
        }
    } else {
        self->Current1c = self->Field18;
        while (self->Current1c != 0) {
            Gadget_005c20b0* cur = self->Current1c;
            if (cur->Field38 == 0) {
                /* continue */
            } else {
                int32_t t = cur->Field4c;
                if (t != 10 && t != 0 && t != 1 && t != 11) {
                    break;
                }
            }
            self->Current1c = cur->Next0c;
        }
    }

    Gadget_005c20b0* g = self->Current1c;
    if (g != 0) {
        const SlotFn_005c20b0 fn = *reinterpret_cast<const SlotFn_005c20b0*>(g->Vtable00 + 0x60);
        fn(g, nullptr, 5, 0, 1, 0);
        g = self->Current1c;
        if (g->Type30 == 3) {
            gp4::thiscall_<0x005bf8f0, void>(g);
        }
    }
}
#define G "nptr[0x90]:{0:u32{=0x005fa138},0x0c:nptr[0x90]:{0:u32{=0x005fa138},0x0c:u32{=0},0x30:i32{=0,3},0x38:i32{=0,1},0x4c:i32{=0,1,2,10,11}},0x30:i32{=0,3},0x38:i32{=0,1},0x4c:i32{=0,1,2,10,11}}"
GP4_IMPL(0x005c20b0, FUN_005c20b0, "thiscall(ptr[0x50]:{0x14:" G ", 0x18:" G ", 0x1c:u32{=0}, 0x48:i32[0..3]}) -> void; globals=layout=gadgets_00b3d52c; gfields={0x00b3d52c*4/4:" G "}")
