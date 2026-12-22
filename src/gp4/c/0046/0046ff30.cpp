#include <gp4/gp4.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct CockpitModel {
    void** Vtable00;
};

struct CockpitRenderContext {
    uint8_t Unknown00[8];
    IDirect3DDevice8* Device08;
    uint8_t Unknown0c[0x534 - 0x0c];
    uint32_t LightEnabled534;
    uint8_t Unknown538[0x24a0 - 0x538];
    uint32_t Unknown24a0;
};

struct CockpitShaderState {
    uint8_t Unknown00[0x60];
    int32_t PartPass60;
};

struct CockpitParts {
    uint8_t Unknown00[0x4c];
    CockpitRenderContext* Context4c;
    uint8_t Unknown50[4];
    int32_t Hidden54;
    uint8_t Unknown58[0x98 - 0x58];
    int32_t PartModel[0x126];
    int32_t PartObject[0x126];
    uint8_t PartVisible[0x126];
    uint8_t Unknownaee[0xd88 - 0xaee];
    CockpitModel* Models[2];
};
#pragma pack(pop)

#define g_abCockpitPartPassFlag GP4_ARRAY(uint8_t, 0x00641790)

// Virtual method at vtable slot +0x10 of a cockpit model (three stack arguments, callee pops).
static __forceinline void DrawCockpitObject(CockpitModel* model, int32_t object) {
    typedef void(__fastcall * Fn)(CockpitModel*, void*, int32_t, int32_t, int32_t);
    reinterpret_cast<Fn>(model->Vtable00[4])(model, nullptr, object, 0, 0);
}

// Applies the visibility of every cockpit part to the two models and draws them. With a part pass
// selected (pass != -1) the parts flagged in g_abCockpitPartPassFlag are held back and drawn in a
// second round. The parts 0x116, 0x115 and 0x11e are then drawn again individually when visible.
// FUNCTION: GP4 0x0046ff30
void __fastcall Cockpit_ApplyPartVisibility(CockpitParts* self, void* /*edx*/, int32_t pass) {
    if (self->Hidden54 != 0) {
        return;
    }
    CockpitShaderState* shader = reinterpret_cast<CockpitShaderState*>(gp4::cdecl_<0x0045ee70, uint32_t>(0x13));
    shader->PartPass60 = pass;
    CockpitRenderContext* context = self->Context4c;
    if (context->Device08->LightEnable(0, 1) >= 0) {
        context->LightEnabled534 = 1;
    }
    for (int i = 0; i < 0x126; i++) {
        const int32_t object = self->PartObject[i];
        if (object != -1) {
            if (self->PartVisible[i] == 1 && (pass == -1 || g_abCockpitPartPassFlag[i] == 0)) {
                gp4::thiscall_<0x00457660, void>(self->Models[self->PartModel[i]], 1, object);
            } else {
                gp4::thiscall_<0x00457660, void>(self->Models[self->PartModel[i]], 0, object);
            }
        }
    }
    for (int m = 0; m < 2; m++) {
        DrawCockpitObject(self->Models[m], -1);
    }
    if (pass != -1) {
        bool any = false;
        for (int i = 0; i < 0x126; i++) {
            const int32_t object = self->PartObject[i];
            if (object != -1) {
                if (self->PartVisible[i] == 1 && g_abCockpitPartPassFlag[i] != 0) {
                    any = true;
                    gp4::thiscall_<0x00457660, void>(self->Models[self->PartModel[i]], 1, object);
                } else {
                    gp4::thiscall_<0x00457660, void>(self->Models[self->PartModel[i]], 0, object);
                }
            }
        }
        if (any) {
            shader->PartPass60 = -1;
            self->Context4c->Unknown24a0 = 0;
            for (int m = 0; m < 2; m++) {
                DrawCockpitObject(self->Models[m], -1);
            }
        }
    }
    if (self->PartVisible[0x116] == 1) {
        DrawCockpitObject(self->Models[self->PartModel[0x116]], self->PartObject[0x116]);
    }
    if (self->PartVisible[0x115] == 1) {
        DrawCockpitObject(self->Models[self->PartModel[0x115]], self->PartObject[0x115]);
    }
    if (self->PartVisible[0x11e] == 1) {
        DrawCockpitObject(self->Models[self->PartModel[0x11e]], self->PartObject[0x11e]);
    }
}
GP4_IMPL(0x0046ff30, Cockpit_ApplyPartVisibility,
         "thiscall(ptr[0xd90]:{0x4c:ptr[0x24a8]:{8:ptr[0x10]:com=IDirect3DDevice8}, 0x54:u32{=0,0,0,0,0,1}, 0x98*294/4:u32{=0,1}, 0x530*294/4:i32{=-1,0,1,2,3,4}, 0x9c8*294/1:u8{=0,1}, 0xd88:ptr[0x210]:{0:ptr[0x20]:{0x10:u32{=0x004d4c70}}, 0x1b0:i32[0..4], 0x1b4:ptr[0xd8]:{8*4/0x34:ptr[0x20]:{0:ptr[0x100]:bytes}, 0xc*4/0x34:i32[0..5]}}, 0xd8c:ptr[0x210]:{0:ptr[0x20]:{0x10:u32{=0x004d4c90}}, 0x1b0:i32[0..4], 0x1b4:ptr[0xd8]:{8*4/0x34:ptr[0x20]:{0:ptr[0x100]:bytes}, 0xc*4/0x34:i32[0..5]}}}, i32{=0xffffffff,0,1}) -> void; gfields={0x009fb444:ptr[0x70]:bytes, 0x00641790*294/1:u8{=0,0,1}}")
