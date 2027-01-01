#include <gp4/gp4.h>

struct Unknown_5a8810;

#pragma pack(push, 1)
struct Unknown_5a8810_Vtbl {
    uint8_t Unknown00[0x10];
    void (__thiscall* Slot04)(Unknown_5a8810* self);
    void (__thiscall* Slot05)(Unknown_5a8810* self);
    uint8_t Unknown18[0x74];
    void (__thiscall* Slot23)(Unknown_5a8810* self, int16_t id, int value);
    uint8_t Unknown90[0xc];
    void (__thiscall* Slot27)(Unknown_5a8810* self, int16_t id, int value);
};
struct Unknown_5a8810 {
    Unknown_5a8810_Vtbl* Vtbl00;
    uint8_t Unknown04[4];
    uint8_t* Obj08;
    uint8_t Unknown0C[0x0c];
    uint8_t** Table18;
    uint8_t Unknown1C[0x18];
    uint16_t Counter34;
    uint8_t Unknown36[6];
    uint8_t Flag3C;
    uint8_t Flag3D;
    uint8_t Unknown3E[0xac];
    uint16_t IdEA;
};
#pragma pack(pop)

// FUNCTION: GP4 0x005a8810
int __fastcall FUN_005a8810(Unknown_5a8810* self, void* /*edx*/) {
    if (self->Flag3D == 0) return 500;
    self->Counter34 = self->Counter34 + 1;
    if (self->Flag3C != 1) {
        self->Vtbl00->Slot04(self);
        void* list = *(void**)(self->Obj08 + 4);
        if (list == 0) return 1;
        uint32_t count = gp4::thiscall_<0x005b1ca0, uint32_t>(list);
        if ((uint16_t)count != 0) {
            uint32_t i = 0;
            do {
                int rec;
                int r = gp4::thiscall_<0x005b1c50, int>(list, (int)i, &rec);
                if (r != 1) {
                    uint8_t* e = (uint8_t*)gp4::thiscall_<0x005b1b70, int>(list, rec);
                    if (e) {
                        int16_t idx = *(int16_t*)(e + 0x54);
                        if (idx != -1) {
                            uint8_t* slot = (uint8_t*)self->Table18[idx];
                            if (slot) {
                                gp4::thiscall_<0x005b1e50, int>(slot, (int)self->IdEA);
                                slot = (uint8_t*)self->Table18[idx];
                                if (*(uint16_t*)(slot + 4) != 0) {
                                    gp4::thiscall_<0x005b1d70, int>(slot, (int)self->Counter34);
                                    self->Vtbl00->Slot23(self, idx, *(int*)((uint8_t*)self->Table18[idx] + 0x3c));
                                    self->Vtbl00->Slot27(self, idx, *(uint16_t*)((uint8_t*)self->Table18[idx] + 0x38));
                                }
                            }
                        }
                    }
                }
                i = (i + 1) & 0xffffffff;
            } while ((uint16_t)i < (uint16_t)count);
        }
        self->Vtbl00->Slot05(self);
    }
    return 0;
}
GP4_IMPL(0x005a8810, FUN_005a8810, "thiscall(ptr[0x100]:{*bytes, 0:u32{=0x005f9c80}, 8:ptr[0x10]:{4:nptr[0x10]:{0xc:nptr[0x10]:{4:u16[0..4]}}}, 0x18:ptr[0x10]:{0*4/4:nptr[0x40]:{*bytes, 4:u16[0..3]}}, 0x3c:u8{=0,0,0,1,2}, 0x3d:u8{=0,1,1,1}, 0xea:u16[0..2]}) -> i32; gfields={0x00a70054:u16{=0xffff,0,1,2,3}, 0x00a70154:u16{=0xffff,0,1,2,3}, 0x00a70254:u16{=0xffff,0,1,2,3}}; model=0x5b1c50+0x5b1b70+0x5b1d70+0x5a85e0+0x5a85d0+0x5ad8b0+0x5ad730")
