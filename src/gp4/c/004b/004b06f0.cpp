#include <gp4/gp4.h>
#include <gp4/d3d8.h>
#include <gp4/types/CReflectedScene.h>
#include <gp4/types/Class_005f04b8.h>

// Reflection render pass: mode_064 is a small state machine. Modes 2/3 render the queued
// reflection geometry into the +0x30 render-target object (vt+0x14 = Begin(surface, viewport),
// vt+0x18 = End()); mode 4 re-uploads the surface through 0x004b1730; mode 5 runs the framebuffer
// readback 0x004b1b00; mode 1 forwards to the creation thunk 0x0055fec0; a Begin failure
// releases +0x30 and falls back to mode 1.
// Test note: the spec's Begin stub never returns a negative value, so the failure path is not
// exercised by the emulator, nor is a zero result from 0x004b1b00.
// FUNCTION: GP4 0x004b06f0
void __fastcall FUN_004b06f0(CReflectedScene* self, void* /*edx*/) {
    int mode = self->mode_064;
    if (mode == 0)
        return;
    if (mode == 5) {
        if ((gp4::thiscall_<0x004b1b00, int>(self) & 0xff) != 0)
            return;
        self->mode_064 = 0;
        return;
    }
    if (self->tex_00c == 0) {
        self->mode_064 = 0;
        return;
    }
    if (mode == 4) {
        gp4::thiscall_<0x004b1730, int>(self, (int)self->iface_014);
        return;
    }
    if (mode == 1) {
        gp4::stdcall_<0x0055fec0, int>((int)self->iface_010, 0, 0, (int)self->flags_068);
        return;
    }
    if ((mode != 2 && mode != 3) || self->tex_030 == 0)
        return;
    Class_005f04b8* eng = (Class_005f04b8*)self->owner_004;
    gp4::thiscall_<0x0044ad60, int>(eng, 0);
    if (eng->textureFlags_1f9c[0] < 0 ||
        (IUnknown_*)eng->stageTexture_1f7c[0] != self->iface_010) {
        eng->stageTexture_1f7c[0] = (IDirect3DBaseTexture8*)self->iface_010;
        eng->textureFlags_1f9c[0] = 1;
        eng->texturesDirty_1fa4 = 1;
    }
    gp4::thiscall_<0x0044d310, int>(eng, 0, 0xd, 3);
    gp4::thiscall_<0x0044d310, int>(eng, 0, 0xe, 3);
    void** rt_vt = *(void***)(void*)self->tex_030;
    int hr = reinterpret_cast<int(__stdcall*)(void*, IUnknown_*, D3DVIEWPORT8*)>(rt_vt[5])(
        (void*)self->tex_030, self->iface_038, &self->view_03c);
    if (hr < 0) {
        gp4::thiscall_<0x0044c4c0, int>(eng, 0);
        self->tex_030->Release();
        self->tex_030 = 0;
        self->mode_064 = 1;
        return;
    }
    gp4::thiscall_<0x0044cb20, int>(eng, 0, 0, 1, 0xff000000u, 1.0f, 0);
    gp4::thiscall_<0x0044d290, int>(eng, 7, 0);
    eng->device_008->SetVertexShader(0x144);
    if ((IDirect3DVertexBuffer8*)self->node_058 != (IDirect3DVertexBuffer8*)eng->field_1fb0[0] ||
        eng->field_1fc0[0] != 0x1c) {
        eng->field_1fb0[0] = (uint32_t)self->node_058;
        eng->field_1fc0[0] = 0x1c;
        eng->device_008->SetStreamSource(0, (IDirect3DVertexBuffer8*)self->node_058, 0x1c);
    }
    eng->device_008->SetPixelShader(0);
    gp4::thiscall_<0x0044d290, int>(eng, 0x8d, 0);
    if (eng->textureFlags_1f9c[1] < 0 || eng->stageTexture_1f7c[1] != 0) {
        eng->stageTexture_1f7c[1] = 0;
        eng->textureFlags_1f9c[1] = 1;
        eng->texturesDirty_1fa4 = 1;
    }
    gp4::thiscall_<0x0044d310, int>(eng, 1, 0xb, 1);
    gp4::thiscall_<0x0044d310, int>(eng, 1, 1, 1);
    gp4::thiscall_<0x0044d310, int>(eng, 1, 4, 1);
    gp4::thiscall_<0x0044d290, int>(eng, 0xf, 0);
    gp4::thiscall_<0x0044d290, int>(eng, 0x1b, 1);
    gp4::thiscall_<0x0044d290, int>(eng, 0x13, 2);
    gp4::thiscall_<0x0044d290, int>(eng, 0x14, 2);
    gp4::thiscall_<0x0044d290, int>(eng, 0x16, 1);
    gp4::thiscall_<0x0044d290, int>(eng, 0x2f, 0);
    gp4::thiscall_<0x0044d310, int>(eng, 0, 0xb, 0);
    gp4::thiscall_<0x0044d290, int>(eng, 0x89, 0);
    gp4::thiscall_<0x0044d290, int>(eng, 0x1d, 0);
    gp4::thiscall_<0x0044d290, int>(eng, 0x1c, 0);
    gp4::thiscall_<0x0044d310, int>(eng, 0, 2, 2);
    gp4::thiscall_<0x0044d310, int>(eng, 0, 1, 4);
    gp4::thiscall_<0x0044d310, int>(eng, 0, 3, 0);
    gp4::thiscall_<0x0044d310, int>(eng, 0, 5, 2);
    gp4::thiscall_<0x0044d310, int>(eng, 0, 4, 1);
    gp4::thiscall_<0x0044d310, int>(eng, 0, 6, 0);
    eng->field_24a0 = 0;
    gp4::thiscall_<0x0044d440, int>(eng);
    uint32_t prim = (uint32_t)self->flag_054 * 2;
    gp4::thiscall_<0x0044d440, int>(eng);
    eng->device_008->DrawPrimitive(4, 0, prim);
    gp4::thiscall_<0x0044c4c0, int>(eng, 0);
    reinterpret_cast<void(__stdcall*)(void*)>(rt_vt[6])((void*)self->tex_030);
    gp4::thiscall_<0x0044d290, int>(eng, 7, 1);
}
GP4_IMPL(0x004b06f0, FUN_004b06f0,
    "thiscall(ptr[0x140]:{*bytes, 4:ptr[0x2ba0]:layout=renderqueue_005f04b8, 0xc:nptr[0x10]:com=IDirect3DTexture8, 0x10:u32{=0}, 0x14:ptr[0x10]:com=IDirect3DSurface8{w=1|2|4|8,h=2|4|8}, 0x30:nptr[0x10]:{0:ptr[0x40]:{8:u32{=0x0046b3c0},0x14:u32{=0x005a8350},0x18:u32{=0x0046b3c0}}}, 0x38:nptr[0x10]:com=IDirect3DSurface8, 0x54:u8{0,1,2,4,8,32,64}, 0x58:nptr[0xb0]:com=IDirect3DVertexBuffer8, 0x64:u32{=0,1,2,3,4,4,4,5,6}, 0x68:u32, 0x100:ptr[0x10000]:bytes, 0x11c:u32{=0}, 0x120*6/4:u32{=0}}) -> void; gfields={0x00a66394:u32{=1,2,5}, 0x00a66274:u8{=0,1}}; wall=1800")
