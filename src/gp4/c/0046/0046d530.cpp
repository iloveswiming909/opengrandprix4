#include <gp4/gp4.h>
#include <gp4/x87.h>

typedef uint32_t(__stdcall* TimeGetTime_t)();

#pragma pack(push, 1)
struct Vec3_0046d530 { uint32_t x, y, z; };
struct Record_0046d530 {
    Vec3_0046d530 Position00;
    uint8_t Unknown0c[0x24];
    uint32_t Radius30;
    uint8_t Unknown34[4];
};
struct Emitter_0046d530 {
    uint8_t* Slots00;
    uint8_t Unknown04[0x51];
    uint8_t Disabled55;
    uint8_t Active56;
    uint8_t Unknown57[0x4c1];
    float Value518;
    uint32_t LastTime51c;
    uint32_t Count520;
    Record_0046d530 Records524[512];
    uint32_t Cursor7524;
};
#pragma pack(pop)

// FUNCTION: GP4 0x0046d530
void __fastcall FUN_0046d530(Emitter_0046d530* self, void* /*edx*/, int frustum) {
    if (self->Disabled55 == 1 || self->Active56 == 0) return;
    int done = 0;
    if (self->Cursor7524 < self->Count520) {
        do {
            if (done++ >= 0x19) break;
            Record_0046d530* rec = &self->Records524[self->Cursor7524];
            Vec3_0046d530 position = rec->Position00;
            uint32_t radius = rec->Radius30;
            if (gp4::cdecl_<0x00446620, int>(frustum, &radius, &position, 0, 0, 0) != 0) {
                int roll = gp4::cdecl_<0x005db0e7, int>();
                gp4::x87::Ext scaled = gp4::x87::ext_i32(roll)
                    * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f04e0))
                    * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f065c));
                if (!(gp4::x87::fcom(gp4::x87::ext_f32(GP4_GLOBAL(float, 0x00a67864)), scaled) & 0x100)) {
                    gp4::thiscall_<0x0046c8e0, int>(self->Slots00, &self->Records524[self->Cursor7524]);
                }
            }
            self->Cursor7524++;
        } while (self->Cursor7524 < self->Count520);
    }
    if (self->Cursor7524 == self->Count520) self->Cursor7524 = 0;
    uint32_t now = GP4_IAT(TimeGetTime_t, 0x005f036c)();
    uint32_t last = self->LastTime51c;
    uint32_t elapsed = now - last;
    if (now <= last) elapsed--;
    self->LastTime51c = now;
    *reinterpret_cast<float*>(self->Slots00 + 0x4e0) = self->Value518;
    gp4::thiscall_<0x0046c810, int>(self->Slots00, elapsed);
}
GP4_IMPL(0x0046d530, FUN_0046d530, "thiscall(ptr[0x7528]:{0:ptr[0x4f0]:{4:ptr[0x400]:{0:ptr[0x40]:{0x10:u32{=0x005a8350}}, 0x1b0:u32[0..3], 0x1b4:ptr[0x120]:{0x8*3/0x34:ptr[0x10]:{0:ptr[0x100]:f32, 4:ptr[0x100]:bytes, 8:ptr[0x300]:bytes}, 0xc*3/0x34:i32[0..3]}, 0x1c4:ptr[0x40]:{0*3/0xc:i32{=-1,0}}}, 8:ptr[0x400]:{0:ptr[0x40]:{0x10:u32{=0x005a8350}}, 0x1b0:u32[0..3], 0x1b4:ptr[0x120]:{0x8*3/0x34:ptr[0x10]:{0:ptr[0x100]:f32, 4:ptr[0x100]:bytes, 8:ptr[0x300]:bytes}, 0xc*3/0x34:i32[0..3]}, 0x1c4:ptr[0x40]:{0*3/0xc:i32{=-1,0}}}, 0x28:u32[1..0x20], 0x2c:u32[1..0x20], 0x30*50/0x18:u32[0..3], 0x34*50/0x18:u32[0..3], 0x38*50/0x18:u32[0..3], 0x3c*50/0x18:i32{=-1,0,1}, 0x40*50/0x18:u32[0..0x20]}, 0x55:u8{=0,0,0,1}, 0x56:u8{=0,1,1,1}, 0x518:f32{=0.0,1.0,2.5}, 0x51c:u32, 0x520:u32[0..40], 0x524*560/4:f32{=0.0,1.0,-1.0,0.5,100.0,-100.0}, 0x558*40/0x38:u8{=0,1}, 0x7524:u32[0..40]}, ptr[0x100]:f32) -> void; gfields={0x00a67864:f32{=0.0,0.25,0.5,1.0}}")
