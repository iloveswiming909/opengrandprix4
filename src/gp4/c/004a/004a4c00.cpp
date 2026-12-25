#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Vec_004a4c00 { float x, y, z; };
struct Matrix_004a4c00 { uint32_t m[16]; };
struct Car_004a4c00 {
    uint8_t Unknown000[0x334];
    Matrix_004a4c00 Matrix334;
    uint8_t Unknown374[0x4b60 - 0x374];
    uint8_t State4b60;
    uint8_t Unknown4b61[7];
    Vec_004a4c00 Position4b68;
};
struct Target_004a4c00 {
    uint8_t Unknown00[4];
    int32_t Car04;
    uint8_t Unknown08[8];
    Vec_004a4c00 Position10;
    Vec_004a4c00 Direction1c;
    uint8_t Unknown28[8];
    uint8_t Flag30;
};
struct Slot_004a4c00 {
    uint8_t Active00;
    uint8_t Unknown01[3];
    Target_004a4c00* Target04;
};
struct Unknown_004a4c00 {
    uint8_t Unknown00[8];
    Car_004a4c00** Cars08;
    uint8_t Unknown0c[0x10];
    Slot_004a4c00 Slots1c[22];
    uint8_t CountCc;
};
#pragma pack(pop)

typedef int (__stdcall *HeapFree_004a4c00)(void*, unsigned long, void*);
typedef void* (__stdcall *GetProcessHeap_004a4c00)(void);

// FUNCTION: GP4 0x004a4c00
int32_t __fastcall FUN_004a4c00(Unknown_004a4c00* self, void* /*edx*/, int32_t a, int32_t b) {
    Vec_004a4c00 offset;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = -1.5f;
    uint32_t car = 0;
    if (GP4_GLOBAL(uint32_t, 0x00a53a94) != 0) {
        const HeapFree_004a4c00 heapFree = GP4_IAT(HeapFree_004a4c00, 0x005f02a0);
        do {
            if (self->Cars08[car]->State4b60 == 1) {
                gp4::thiscall_<0x004a4900, int>(self, car);
            } else {
                for (int i = 0; i < 22; ++i) {
                    Slot_004a4c00* slot = &self->Slots1c[i];
                    if (slot->Active00 != 0) {
                        Target_004a4c00* target = slot->Target04;
                        if (target->Car04 == static_cast<int32_t>(car) && target != 0) {
                            slot->Active00 = 0;
                            heapFree(GP4_IAT(GetProcessHeap_004a4c00, 0x005f02a4)(), 0, target);
                            slot->Target04 = 0;
                            --self->CountCc;
                        }
                    }
                }
            }
            ++car;
        } while (car < GP4_GLOBAL(uint32_t, 0x00a53a94));
    }
    int32_t k = 0;
    do {
        Slot_004a4c00* slot = &self->Slots1c[k];
        if (slot->Active00 != 0) {
            Target_004a4c00* target = slot->Target04;
            int32_t index = target->Car04;
            if (index >= 0 && target->Flag30 == 0) {
                target->Position10 = self->Cars08[index]->Position4b68;
                Matrix_004a4c00 matrix = self->Cars08[index]->Matrix334;
                gp4::stdcall_<0x0055bdef, int>(&slot->Target04->Position10, &offset, &matrix);
                slot->Target04->Direction1c.x = slot->Target04->Position10.x;
                slot->Target04->Direction1c.y = slot->Target04->Position10.y + GP4_GLOBAL(float, 0x005f0428);
                slot->Target04->Direction1c.z = slot->Target04->Position10.z;
                Target_004a4c00* t = slot->Target04;
                Vec_004a4c00 direction = t->Direction1c;
                direction.x -= t->Position10.x;
                direction.y -= t->Position10.y;
                direction.z -= t->Position10.z;
                gp4::stdcall_<0x0055bad9, int>(&direction, &direction);
                slot->Target04->Direction1c = direction;
                gp4::thiscall_<0x004a57d0, int>(self, a, b, k);
            }
        }
        ++k;
    } while (k < 22);
    return k;
}
GP4_IMPL(0x004a4c00, FUN_004a4c00, "thiscall(ptr[0xd0]:{8:ptr[0x10]:{0:ptr[0x4b80]:{0x334*16/4:f32{=0.0,1.0,-0.5,2.0}, 0x4b60:u8{=0,1}, 0x4b68*3/4:f32{=0.0,1.5,-3.0,100.0}}, 4:ptr[0x4b80]:{0x334*16/4:f32{=0.0,1.0,0.25,-1.0}, 0x4b60:u8{=0,1}, 0x4b68*3/4:f32{=0.0,2.5,-7.0,10.0}}}, 0x1c*22/8:u8{=0,1}, 0x20*22/8:ptr[0x80]:{4:i32{=-1,0,1}, 0x30:u8{=0,1}}, 0xcc:u8[0..22]}, i32, i32) -> i32; gfields={0x00a53a94:u32{=0,1,2}}")
