#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00465cf0 {
    uint8_t  Unknown00[0x4];
    uint8_t* Parent04;
    uint32_t Field08;
    uint32_t Field0c;
    uint32_t Field10;
    uint32_t Field14;
    uint32_t Field18;
    uint32_t Field1c;
    uint32_t Field20;
    uint32_t Field24;
    uint32_t Field28;
    uint32_t Array2c[0x40];
    uint8_t  Unknown12c[0x3c];
    uint32_t Shader168;
    uint8_t  Flag16c;
};
#pragma pack(pop)

typedef void (__cdecl *Cb_00465cf0)(uint32_t, uint32_t*, uint32_t*, uint32_t*, uint32_t*);

// FUNCTION: GP4 0x00465cf0
void __fastcall MeshPart_SetShader(Unknown_00465cf0* self, void* /*edx*/, uint32_t key, uint32_t kind) {
    uint32_t fmt = gp4::thiscall_<0x00465e00, uint32_t>(self, key);
    self->Field20 = kind;
    self->Field1c = (fmt >> 8) & 0xf;
    self->Field18 = fmt;
    uint32_t shader = 0;
    self->Field28 = 0;
    Cb_00465cf0 cb = *reinterpret_cast<Cb_00465cf0*>(self->Parent04 + 0x1a8);
    if (cb != nullptr) {
        cb(self->Field08, &key, &kind, &shader, &self->Field28);
        fmt = gp4::thiscall_<0x00465e00, uint32_t>(self, key);
    }
    for (int i = 0; i < 0x40; ++i) {
        self->Array2c[i] = 0;
    }
    self->Field0c = fmt;
    self->Field24 = gp4::stdcall_<0x00560b5a, uint32_t>(fmt);
    self->Field10 = (self->Field0c >> 8) & 0xf;
    self->Field14 = kind;
    self->Flag16c = 0;
    if (shader != 0) {
        self->Shader168 = shader;
        return;
    }
    self->Flag16c = 0;
    int32_t allocated = gp4::cdecl_<0x0045eda0, int32_t>(self->Field0c, kind, &self->Flag16c);
    self->Shader168 = allocated;
    if (self->Flag16c != 0) {
        uint32_t fmt2 = *reinterpret_cast<uint32_t*>(allocated + 0xc);
        for (int i = 0; i < 0x40; ++i) {
            self->Array2c[i] = 0;
        }
        self->Field0c = fmt2;
        self->Field24 = gp4::stdcall_<0x00560b5a, uint32_t>(fmt2);
        self->Field10 = *reinterpret_cast<uint8_t*>(self->Shader168 + 4);
        self->Field14 = *reinterpret_cast<uint8_t*>(self->Shader168 + 5);
    }
}
GP4_IMPL(0x00465cf0, MeshPart_SetShader, "thiscall(ptr[0x178]:{4:ptr[0x248]:{0x1a8:u32{=0,0x005cb680,0x0059db79},0x23c:u8{0,1}},8:ptr[0x28]:bytes}, i32, u32{=0,1,2,3,4}) -> void; gfields={0x009fb3f8*20/4:ptr[0x10]:{0xc:u32{0,2,0x10,0x40,0x80,0x102,0x110,0x140,0x180,0x202,0x300,0x400},5:u8{0,1,2,3,4}}}")
