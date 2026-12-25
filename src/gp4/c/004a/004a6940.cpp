#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct HazeVertex {
    float x, y, z;
    uint32_t color;
    float u, v;
};
#pragma pack(pop)

// FUNCTION: GP4 0x004a6940
void __fastcall FUN_004a6940(uint8_t* self, void* /*edx*/, uint8_t* haze, int frame, float amount) {
    using namespace gp4::x87;

    void** vertexBuffer = (void**)(haze + 0x44);
    *(int*)(haze + 0x54) = frame;
    if (*vertexBuffer == 0) {
        *(int*)(haze + 0x4c) = 400;
        *(int*)(haze + 0x50) = 0x2d2;
        if (haze[0x68] != 0) {
            return;
        }
        int hr = gp4::thiscall_<0x0044f0a0, int>(*(void**)(*(uint8_t**)(self + 4) + 4), 0x2580, 0x208, 0x142, 0,
                                                 vertexBuffer, (const char*)0x0064ac04);
        if (hr >= 0) {
            hr = gp4::thiscall_<0x0044f220, int>(*(void**)(*(uint8_t**)(self + 4) + 4), *(int*)(haze + 0x50) * 6,
                                                 0x208, 0x65, 0, (void**)(haze + 0x48), (const char*)0x0064ac04);
            if (hr < 0) {
                gp4::thiscall_<0x0044f350, void>(*(void**)(*(uint8_t**)(self + 4) + 4), vertexBuffer);
                *vertexBuffer = 0;
            }
        }
        if (*vertexBuffer == 0) {
            haze[0x68] = 1;
            return;
        }
        void* indexBuffer = *(void**)(haze + 0x48);
        uint16_t* indices;
        typedef int(__stdcall * Lock_t)(void*, uint32_t, uint32_t, void*, uint32_t);
        typedef int(__stdcall * Unlock_t)(void*);
        hr = ((Lock_t)(*(void***)indexBuffer)[11])(indexBuffer, 0, *(int*)(haze + 0x50) * 6, &indices, 0x2000);
        if (hr >= 0) {
            int word = 0;
            for (uint32_t j = 0; j < 0x13; j++) {
                for (uint32_t i = 0; i < 0x13; i++) {
                    indices[word] = (uint16_t)(j * 20 + 20 + i);
                    indices[word + 1] = (uint16_t)(i + j * 20);
                    indices[word + 2] = (uint16_t)(i + j * 20 + 1);
                    indices[word + 3] = (uint16_t)(j * 20 + 20 + i);
                    indices[word + 4] = (uint16_t)(i + j * 20 + 1);
                    indices[word + 5] = (uint16_t)(i + j * 20 + 0x15);
                    word += 6;
                }
            }
            indexBuffer = *(void**)(haze + 0x48);
            ((Unlock_t)(*(void***)indexBuffer)[12])(indexBuffer);
        }
    }

    typedef int(__stdcall * Lock_t)(void*, uint32_t, uint32_t, void*, uint32_t);
    typedef int(__stdcall * Unlock_t)(void*);
    HazeVertex* locked;
    void* buffer = *vertexBuffer;
    if (((Lock_t)(*(void***)buffer)[11])(buffer, 0, 0, &locked, 0x2000) < 0) {
        return;
    }

    float width = *(float*)(haze + 0x28);
    float depth = *(float*)(haze + 0x2c);
    gp4::Regs c = {};
    c.st_in = 1;
    set_in_st(c, 0, ext_f32(amount) * ext_f32(GP4_GLOBAL(float, 0x005f0924)));
    gp4::call_regs(0x005daabc, c);
    uint32_t phase = c.eax & 0xff;

    Ext height = ext_f32(*(float*)(haze + 0x30));
    Ext halfDepth = ext_f32(depth) * ext_f32(GP4_GLOBAL(float, 0x005f0424));
    Ext halfWidth = ext_f32(width) * ext_f32(GP4_GLOBAL(float, 0x005f0424));

    HazeVertex* vertices = (HazeVertex*)GP4_ARRAY(uint8_t, 0x00a5b470);
    for (uint32_t row = 0; row < 0x14; row++) {
        Ext r = ext_i32((int)row);
        float y = narrow_f32((ext_f32(GP4_GLOBAL(float, 0x00a5da38)) * r * ext_f32(depth) - halfDepth) *
                             ext_f32(GP4_GLOBAL(float, 0x005f06b0)));
        Ext v = r * ext_f32(GP4_GLOBAL(float, 0x00a5b46c)) + ext_f32(GP4_GLOBAL(float, 0x00a5b464));
        for (uint32_t col = 0; col < 0x14; col++) {
            HazeVertex& p = vertices[row * 20 + col];
            Ext k = ext_i32((int)col);
            p.z = 0.0f;
            p.y = y;
            p.color = 0xffffffff;
            p.x = narrow_f32(ext_f32(GP4_GLOBAL(float, 0x00a5da34)) * k * ext_f32(width) - halfWidth);
            p.u = narrow_f32(k * ext_f32(GP4_GLOBAL(float, 0x00a5b468)) + ext_f32(GP4_GLOBAL(float, 0x00a5b460)));
            p.v = narrow_f32(v);
        }
    }

    Ext scale = ext_f32(GP4_GLOBAL(float, 0x005f0420));
    int n = 399;
    for (int ring = 0x14; ring != 0; ring--) {
        for (int i = 0x14; i != 0; i--) {
            HazeVertex& p = vertices[n];
            float* wave = GP4_ARRAY(float, 0x00a5da40) + phase * 4;
            p.color = 0xffffffff;
            phase = (phase + 1) & 0xff;
            n--;
            p.y = narrow_f32(ext_f32(GP4_GLOBAL(float, 0x005f0af0)) * ext_f32(wave[0]) * scale * height *
                                 ext_f32(GP4_GLOBAL(float, 0x005f0780)) +
                             ext_f32(p.y));
            p.x = narrow_f32(ext_f32(GP4_GLOBAL(float, 0x005f0af0)) * ext_f32(wave[1]) * scale * height +
                             ext_f32(p.x));
            p.z = narrow_f32(ext_f32(GP4_GLOBAL(float, 0x005f0af0)) * ext_f32(wave[2]) * scale * height +
                             ext_f32(p.z));
        }
        height = height * ext_f32(*(float*)(haze + 0x34));
        if ((fcom(scale, ext_f32(GP4_GLOBAL(float, 0x005f0420))) & 0x4400) == 0x4000) {
            scale = ext_f32(GP4_GLOBAL(float, 0x005f0428));
        } else {
            scale = scale * ext_f32(GP4_GLOBAL(float, 0x005f0ad0));
        }
    }

    for (int i = 0; i < 0x14; i++) {
        ((uint8_t*)&vertices[i].color)[3] = 0;
    }
    for (int j = 0; j < 0x14; j++) {
        ((uint8_t*)&vertices[j * 20].color)[3] = 0;
        ((uint8_t*)&vertices[j * 20 + 19].color)[3] = 0;
    }

    for (int m = 0; m < 400; m++) {
        *locked = vertices[m];
        locked++;
    }
    buffer = *vertexBuffer;
    ((Unlock_t)(*(void***)buffer)[12])(buffer);
}
GP4_IMPL(0x004a6940, FUN_004a6940,
         "thiscall(ptr[0x10]:{4:ptr[0x8]:{4:ptr[0xbb0]:{4:ptr[0xc]:{8:ptr[0x10]:com=IDirect3DDevice8}, 0xb80:u32{=2}, 0xb90:ptr[0x18]:{8:u32{=0,1}, 0x14:u32{=0,1}}@heap, 0xb98:i32{=-1,0,1}, 0xb84:u32{=2}, 0xb94:ptr[0x18]:{8:u32{=0,1}, 0x14:u32{=0,1}}@heap, 0xb9c:i32{=-1,0,1}}}}, ptr[0x100]:{0x28:f32{=1.0,100.5,-3.25}, 0x2c:f32{=2.0,0.3,77.0}, 0x30:f32{=0.5,1.7}, 0x34:f32{=0.9,1.1}, 0x44:nptr[0x10]:com=IDirect3DVertexBuffer8, 0x48:ptr[0x10]:com=IDirect3DIndexBuffer8, 0x68:u8{=0,0,1}}, i32, f32{=0.0,1.5,37.25,1000.7}) -> void; gfields={0x00a5da34:f32{=0.0526,0.3}, 0x00a5da38:f32{=0.0526,0.7}, 0x00a5b460:f32{=0.0,0.25}, 0x00a5b464:f32{=0.0,0.5}, 0x00a5b468:f32{=0.0526,1.3}, 0x00a5b46c:f32{=0.0526,0.9}, 0x00a5da40*256/16:f32{=0.5,-1.25,3.0,0.1}, 0x00a5da44*256/16:f32{=0.7,-0.3,2.0}, 0x00a5da48*256/16:f32{=-0.9,0.35,1.0}}")
