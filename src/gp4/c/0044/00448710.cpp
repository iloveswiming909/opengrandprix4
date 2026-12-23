#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/d3d8.h>

#pragma pack(push, 1)
struct Unknown_00448710_Engine {
    uint8_t Unknown00[8];
    IDirect3DDevice8* Device;          // +0x08
    uint8_t Unknown0c[0x528];
    int32_t Light0Enabled;             // +0x534
    uint8_t Unknown538[0x1a44];
    uint32_t QueuedTexture[2];         // +0x1f7c
    uint8_t Unknown1f84[0x18];
    int8_t TextureFlags[2];            // +0x1f9c
    uint8_t Unknown1f9e[6];
    uint8_t TexturesDirty;             // +0x1fa4
    uint8_t Unknown1fa5[3];
    void* QueuedMaterial;              // +0x1fa8
    int8_t MaterialFlags;              // +0x1fac
    uint8_t Unknown1fad[0x4f3];
    void* Owner24a0;                   // +0x24a0
};
struct Unknown_00448710_Command {      // 0x40 bytes
    int32_t Entry0;
    int32_t Entry4;
    int32_t Entry8;
    uint8_t Unknown0c[0x14];
    int32_t Material20;
    uint32_t Index24;
    uint8_t Unknown28[4];
    int32_t Start2c;
    uint32_t Count30;
    uint32_t MinVertex34;
    uint32_t NumVertices38;
    uint8_t Unknown3c[4];
};
struct Unknown_00448710_Texture {      // 0x4c bytes
    uint8_t Unknown00[0x38];
    uint32_t Texture38;
    uint8_t Unknown3c[0x10];
};
struct Unknown_00448710_Material {     // 0x54 bytes
    uint8_t Unknown00[0x30];
    float Value30;
    uint8_t Unknown34[0x20];
};
struct Unknown_00448710_Table {
    uint8_t Unknown00[0x24];
    Unknown_00448710_Texture* Textures24;
    uint8_t* Materials28;
};
struct Unknown_00448710_Light {        // 36 bytes
    uint8_t Unknown00[0x14];
    float Value14;
    uint8_t Unknown18[0xc];
};
struct Unknown_00448710_Lights {
    uint8_t Unknown00[0x14];
    uint8_t* Lights14;
};
struct Unknown_00448710_Entry {        // 0x34 bytes
    uint8_t Unknown00[8];
    Unknown_00448710_Lights* Lights8;
    int32_t IndexC;
    uint8_t Unknown10[0x24];
};
struct Unknown_00448710_Scene {
    uint8_t Unknown00[0x1b0];
    uint32_t Count1b0;
    Unknown_00448710_Entry* Entries1b4;
    uint8_t Unknown1b8[0x4c];
    int32_t* MaterialMap204;
    uint8_t Unknown208[4];
    int32_t* TextureMap20c;
};
struct Unknown_00448710_Self {
    uint8_t Unknown00[0x5c];
    uint32_t Passes5c;
};
#pragma pack(pop)

#define DAT_0063e1f4 GP4_GLOBAL(int32_t, 0x0063e1f4)
#define DAT_0063e1f8 GP4_GLOBAL(int32_t, 0x0063e1f8)
#define DAT_009f1858 GP4_GLOBAL(int32_t, 0x009f1858)
#define DAT_009fb348 GP4_GLOBAL(Unknown_00448710_Table*, 0x009fb348)
#define DAT_009fb3e4 GP4_GLOBAL(Unknown_00448710_Engine*, 0x009fb3e4)
#define DAT_009fb3ec GP4_GLOBAL(Unknown_00448710_Command*, 0x009fb3ec)
#define DAT_009fb448 GP4_GLOBAL(Unknown_00448710_Scene*, 0x009fb448)
#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)
#define DAT_005f0448 GP4_GLOBAL(float, 0x005f0448)

static __forceinline void SetRenderState(int32_t state, int32_t value) {
    gp4::thiscall_<0x0044d290, int>(DAT_009fb3e4, state, value);
}

static __forceinline void SetStageState(int32_t stage, int32_t type, int32_t value) {
    gp4::thiscall_<0x0044d310, int>(DAT_009fb3e4, stage, type, value);
}

static __forceinline void QueueTexture(int stage, uint32_t texture) {
    Unknown_00448710_Engine* engine = DAT_009fb3e4;
    if (engine->TextureFlags[stage] < 0 || engine->QueuedTexture[stage] != texture) {
        engine->QueuedTexture[stage] = texture;
        engine->TextureFlags[stage] = 1;
        engine->TexturesDirty = 1;
    }
}

static __forceinline void QueueMaterial(void* material) {
    Unknown_00448710_Engine* engine = DAT_009fb3e4;
    if (engine->MaterialFlags < 0 || engine->QueuedMaterial != material) {
        engine->QueuedMaterial = material;
        engine->MaterialFlags = 1;
    }
}

static __forceinline uint32_t LookupTexture(const int32_t* map, int32_t index) {
    int32_t entry = map[index];
    if (entry == -1) {
        return 0;
    }
    return DAT_009fb348->Textures24[entry].Texture38;
}

// FUNCTION: GP4 0x00448710
void __fastcall FUN_00448710(Unknown_00448710_Self* self, void* /*edx*/,
                             Unknown_00448710_Command* command, int32_t count, int32_t passArg) {
    uint8_t pass = static_cast<uint8_t>(passArg);
    if (pass >= self->Passes5c) {
        return;
    }
    self->Passes5c = (DAT_0063e1f4 != 0) + 1;
    const int32_t* textureMap = DAT_009fb448->TextureMap20c;
    if (command->Entry4 == -1 && pass != 0) {
        return;
    }
    const int32_t* materialMap = DAT_009fb448->MaterialMap204;
    DAT_009fb3ec = command;
    Unknown_00448710_Self* previous = static_cast<Unknown_00448710_Self*>(DAT_009fb3e4->Owner24a0);
    DAT_009fb3e4->Owner24a0 = self;
    if (previous != self) {
        gp4::cdecl_<0x00448130, int>();
        DAT_009f1858 = 0;
    }
    DAT_0063e1f8 = 0;

    if (pass == 1) {
        if (DAT_0063e1f4 == 0) {
            return;
        }
        DAT_0063e1f8 = 1;
        if (DAT_009f1858 != 3) {
            DAT_009f1858 = 3;
            SetStageState(0, 0x18, 0);
            SetStageState(0, 0xb, 0);
            SetRenderState(0x8f, 0);
            SetRenderState(0x89, 0);
            SetRenderState(0x1c, 0);
            SetRenderState(7, 1);
            SetRenderState(0xe, 0);
            QueueTexture(0, LookupTexture(textureMap, command->Entry8));
            SetStageState(0, 0xb, 1);
            SetStageState(0, 0x18, 0);
            SetStageState(0, 2, 2);
            SetStageState(0, 1, 2);
            SetStageState(0, 3, 0);
            SetStageState(0, 5, 2);
            SetStageState(0, 4, 2);
            SetStageState(0, 6, 0);
            QueueTexture(1, 0);
            SetStageState(1, 1, 1);
            SetStageState(1, 4, 1);
            SetRenderState(0x1b, 1);
            SetRenderState(0xf, 0);
            SetRenderState(0x13, 1);
            SetRenderState(0x14, 3);
        }
    } else {
        int32_t materialIndex = materialMap[DAT_009fb3ec->Material20];
        Unknown_00448710_Material* material = 0;
        if (materialIndex != -1) {
            material = reinterpret_cast<Unknown_00448710_Material*>(
                DAT_009fb348->Materials28 + 4 + materialIndex * 0x54);
        }
        if (material->Value30 > DAT_005f0420) {
            DAT_0063e1f8 = 1;
            if (DAT_009f1858 != 1) {
                SetStageState(0, 0x18, 0);
                DAT_009f1858 = 1;
                SetStageState(0, 0xb, 0);
                SetRenderState(0x8f, 0);
                SetRenderState(0xe, 1);
                SetRenderState(7, 1);
                SetRenderState(0x1c, 0);
                SetRenderState(0x89, 1);
                Unknown_00448710_Engine* engine = DAT_009fb3e4;
                if (engine->Device->LightEnable(0, 1) >= 0) {
                    engine->Light0Enabled = 1;
                }
                SetStageState(0, 0x18, 0);
                SetStageState(0, 0xb, 0);
                SetStageState(0, 2, 2);
                SetStageState(0, 1, 4);
                SetStageState(0, 3, 3);
                SetStageState(0, 5, 2);
                SetStageState(0, 4, 2);
                SetStageState(0, 6, 0);
                SetRenderState(0x1b, 1);
                SetRenderState(0xf, 1);
                SetRenderState(0x18, 0x80);
                SetRenderState(0x19, 7);
                SetRenderState(0x13, 5);
                SetRenderState(0x14, 6);
                SetStageState(1, 1, 1);
                SetStageState(1, 4, 1);
                QueueTexture(1, 0);
            }
            Unknown_00448710_Scene* scene = DAT_009fb448;
            Unknown_00448710_Entry* entry = 0;
            if (command->Index24 < scene->Count1b0) {
                entry = &scene->Entries1b4[command->Index24];
            }
            const Unknown_00448710_Light* lights =
                reinterpret_cast<const Unknown_00448710_Light*>(entry->Lights8->Lights14);
            namespace x87 = gp4::x87;
            x87::Ext value = (x87::ext_f32(DAT_005f0428) - x87::ext_f32(lights[entry->IndexC].Value14))
                             * x87::ext_f32(DAT_005f0448);
            gp4::Regs regs{};
            regs.st_in = 1;
            x87::set_in_st(regs, 0, value);
            gp4::call_regs(0x005daabc, regs);
            uint32_t alpha = regs.eax;
            uint32_t factor = (((((alpha | 0xffffff00) << 8) | alpha) << 8) | alpha);
            SetRenderState(0x3c, factor);
            QueueMaterial(material);
            QueueTexture(0, LookupTexture(textureMap, command->Entry0));
        } else {
            if (command->Entry4 == -1 || textureMap[command->Entry4] == -1) {
                return;
            }
            DAT_0063e1f8 = 1;
            gp4::thiscall_<0x00448240, int>(self, textureMap[command->Entry4], textureMap[command->Entry8],
                                            static_cast<int32_t>(pass));
            QueueMaterial(material);
            QueueTexture(0, LookupTexture(textureMap, command->Entry0));
            QueueMaterial(material);
        }
        if (DAT_0063e1f8 == 0) {
            return;
        }
    }

    if (count == 0) {
        return;
    }
    int32_t start = DAT_009fb3ec->Start2c;
    uint32_t primitives = 0;
    uint32_t minVertex = 0xffffffff;
    uint32_t endVertex = 0;
    int32_t remaining = count;
    do {
        Unknown_00448710_Command* current = DAT_009fb3ec;
        primitives += current->Count30;
        uint32_t first = current->MinVertex34;
        if (first < minVertex) {
            minVertex = first;
        }
        uint32_t end = first + current->NumVertices38;
        if (end > endVertex) {
            endVertex = end;
        }
        DAT_009fb3ec = current + 1;
    } while (--remaining);
    Unknown_00448710_Engine* engine = DAT_009fb3e4;
    gp4::thiscall_<0x0044d440, void>(engine);
    engine->Device->DrawIndexedPrimitive(4, minVertex, endVertex - minVertex, start * 3, primitives);
}
GP4_IMPL(0x00448710, FUN_00448710,
         "thiscall(ptr[0x100]:{*bytes, 0x5c:u32{=0,1,2,3}, 0x61:u8{0,1}}, "
         "ptr[0x140]:{*bytes, 0*5/0x40:u32{=0,1,2}, 4*5/0x40:i32{=-1,0,1,2}, 8*5/0x40:u32{=0,1,2}, "
         "0x20*5/0x40:u32{=0,1,2}, 0x24*5/0x40:u32{=0,1,2,3}}, i32[0..5], i32{=0,1,2}) -> void; "
         "gfields={0x009fb448:ptr[0x220]:{0x1b0:u32{=4}, 0x1b4:ptr[0x100]:{8*4/0x34:ptr[0x20]:{0x14:ptr[0x80]:{0x14*3/0x24:f32{=-1.0,0.0,0.3,0.5,1.0,2.0}}}, "
         "0xc*4/0x34:u32{=0,1,2}}, 0x204:ptr[0x20]:{0*3/4:u32{=0,1,2}}, 0x20c:ptr[0x20]:{0*3/4:i32{=-1,0,1,2}}}, "
         "0x009fb348:ptr[0x30]:{0x24:ptr[0x130]:bytes, 0x28:ptr[0x130]:{0x34*3/0x54:f32{=-1.0,0.0,0.5,1.0}}}, "
         "0x009fb3e4:ptr[0x2500]:{*bytes, 8:ptr[16]:com=IDirect3DDevice8, 0x34*256/4:u32{=0,1}, 0x674*256/8:u32{=0,1}, "
         "0x8c:i32{=0,1,2,3}, 0x434*256/1:i8[-1..1], 0x44a:u8{=0,0x80}, 0x554:u32{=0,1,2,3}, 0x56c:u8{=0,1}, 0x56d:u8{=0,1}, "
         "0x574*8/1:u8{0xff,0xff,0,1,2}, 0x58a:u8{=0xff,0xff,3}, 0xe74:u8[0..6], 0xe78*256/4:u32{=0,1,2}, "
         "0x1278*256/1:i8[-1..1], 0x1378*256/4:u32{=0xffffffff,0,1,2}, 0x1778*256/8:u32{=0,1}, "
         "0x177c*256/8:u8[0..7], 0x177d*256/8:u8[0..31], 0x1f78:u8[0..6], 0x1f7c:u32{=0,1}, 0x1f80:u32{=0,1}, "
         "0x1f9c*8/1:u8{=0,1,0x80}, 0x1fa4:u8[0..1], 0x1fa8:ptr[0x50]:bytes, 0x1fac:u8{=0,1,0x80}, 0x24a0:u32{=0,1}}, "
         "0x0063e1f4:u32{=0,1}, 0x009f1858:u32{=0,1,2,3}}")
