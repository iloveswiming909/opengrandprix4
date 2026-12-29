#include <gp4/gp4.h>

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t size);
typedef void(__stdcall* OutputDebugStringA_t)(const char* text);
typedef uint32_t(__stdcall* GetCurrentDirectoryA_t)(uint32_t size, char* buffer);
typedef int(__stdcall* SetCurrentDirectoryA_t)(const char* path);

#pragma pack(push, 1)
struct TrackName {
    char Text[0x18];
};
struct FlagFrame {
    uint32_t Texture00;
    char Name04[0x20];
};
struct FlagTimer {           // 0x14 bytes
    float Rate00;
    uint8_t Unknown04[8];
    uint32_t Frame0c;
    uint32_t Timer10;
};
struct FlagScene;
struct FlagAnim {            // 0x394 bytes
    uint32_t Count00;
    uint32_t Limit04;
    FlagFrame Frames08[15];
    FlagScene* Scene224;
    FlagTimer Timers228[15];
    uint8_t Enabled354;
    uint8_t Unknown355[3];
    uint32_t Order358[15];
};
struct FlagObject {          // 0xc bytes
    int32_t Material00;
    uint32_t Anim04;
    uint32_t Frame08;
};
struct TextureSlot {         // 0x4c bytes
    uint32_t RefCount00;
    const char* Path04;
    uint8_t Unknown08[0x44];
};
struct TextureManager {
    uint8_t Unknown00[0x24];
    TextureSlot* Slots24;
};
struct TextureOwner {
    uint8_t Unknown00[4];
    TextureManager* Textures04;
};
struct ObjectName {
    char Text[0x88];
};
struct ObjectBlock {
    uint8_t Unknown00[0x18];
    ObjectName* Names18;
};
struct SceneObject {         // 0x34 bytes
    uint8_t Unknown00[8];
    ObjectBlock* Block08;
    uint32_t NameIndex0c;
    uint8_t Unknown10[0x24];
};
struct FlagScene {
    uint8_t Unknown00[0x14];
    uint32_t Detail14;
    uint8_t Unknown18[0x194];
    TextureOwner* Owner1ac;
    uint32_t ObjectCount1b0;
    SceneObject* Objects1b4;
    uint8_t Unknown1b8[0x54];
    uint32_t* MaterialTextures20c;
};
struct CFlagManager {
    FlagAnim* Anims00[20];
    uint8_t AnimMode50;
    uint8_t Loaded51;
    uint8_t Unknown52[2];
    uint32_t AnimCount54;
    uint32_t LastTime58;
    uint32_t ObjectCount5c;
    FlagObject Objects60[100];
    FlagScene* Scene510;
    uint8_t Unknown514[4];
    uint32_t Unknown518;
    uint32_t Unknown51c;
    uint8_t Unknown520[0x7000];
    uint32_t Unknown7520;
};
#pragma pack(pop)

static __declspec(noinline) void* AllocateAnim() {
    return GP4_IAT(HeapAlloc_t, 0x005f02a8)(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, sizeof(FlagAnim));
}

// Loads up to ten flag animations from the track's "atx*.tex" files (frame names grouped by their
// digit-free prefix), then records every object texture that shows a flag and releases its slot.
// Name: provisional, from gp4-decomp by deoka31 (after gp4-decomp's note, deoka31).
// FUNCTION: GP4 0x0046d690
int __fastcall CFlagManager_Ctor(CFlagManager* self, void* /*edx*/, FlagScene* scene) {
    char savedDir[0x200];
    char mapDir[0x200];
    uint8_t findData[0x118];
    char prefix[0x20];
    const char* names[58];

    self->Scene510 = scene;
    self->Unknown518 = 0;
    self->Unknown7520 = 0;
    self->Loaded51 = 0;
    if (scene->Detail14 < 7) return reinterpret_cast<int>(self);

    for (int a = 0; a < 20; a++) self->Anims00[a] = nullptr;
    self->Unknown51c = 0;
    self->AnimCount54 = 0;
    GP4_IAT(GetCurrentDirectoryA_t, 0x005f0298)(0x200, savedDir);
    TextureManager* textures = scene->Owner1ac->Textures04;
    gp4::thiscall_<0x0044f5c0, void>(textures);
    gp4::cdecl_<0x005db088, int>(mapDir, GP4_ARRAY(const char, 0x00640ae4), GP4_ARRAY(const char, 0x00a539c4),
                                 GP4_ARRAY(TrackName, 0x00645720)[GP4_GLOBAL(int32_t, 0x007ad894)].Text);
    gp4::thiscall_<0x0044f4f0, int>(textures, mapDir);
    const SetCurrentDirectoryA_t setDir = GP4_IAT(SetCurrentDirectoryA_t, 0x005f0294);
    setDir(mapDir);
    if (gp4::stdcall_<0x0046b360, int>(GP4_ARRAY(const char, 0x00641044), findData) == -1) {
        setDir(savedDir);
        gp4::thiscall_<0x0044f5e0, void>(textures);
        return reinterpret_cast<int>(self);
    }
#define N(i, a) names[i] = GP4_ARRAY(const char, a)
    N(0, 0x00641030); N(1, 0x0064101c); N(2, 0x00641008); N(3, 0x00640ff4); N(4, 0x00640fe0);
    N(5, 0x00640fcc); N(6, 0x00640fb8); N(7, 0x00640fa4); N(8, 0x00640f90); N(9, 0x00640f7c);
    N(10, 0x00640f68); N(11, 0x00640f54); N(12, 0x00640f40); N(13, 0x00640f2c); N(14, 0x00640f18);
    N(15, 0x00640f04); N(16, 0x00640ef0); N(17, 0x00640edc); N(18, 0x00640ec8); N(19, 0x00640eb4);
    N(20, 0x00640ea0); N(21, 0x00640e8c); N(22, 0x00640e78); N(23, 0x00640e64); N(24, 0x00640e50);
    N(25, 0x00640e3c); N(26, 0x00640e28); N(27, 0x00640e14); N(28, 0x00640e00); N(29, 0x00640dec);
    N(30, 0x00640dd8); N(31, 0x00640dc4); N(32, 0x00640db0); N(33, 0x00640d9c); N(34, 0x00640d88);
    N(35, 0x00640d74); N(36, 0x00640d60); N(37, 0x00640d4c); N(38, 0x00640d38); N(39, 0x00640d24);
    N(40, 0x00640d10); N(41, 0x00640cfc); N(42, 0x00640ce8); N(43, 0x00640cd4); N(44, 0x00640cc0);
    N(45, 0x00640cac); N(46, 0x00640c98); N(47, 0x00640c84); N(48, 0x00640c6c); N(49, 0x00640c54);
    N(50, 0x00640c3c); N(51, 0x00640c24); N(52, 0x00640c0c); N(53, 0x00640bf4); N(54, 0x00640bdc);
    N(55, 0x00640bc4); N(56, 0x00640bac); N(57, 0x00640b94);
#undef N
    int next = 0;
    do {
        void* mem = AllocateAnim();
        FlagAnim* created = nullptr;
        if (mem != nullptr) created = gp4::thiscall_<0x0046c280, FlagAnim*>(mem, scene, self->AnimMode50);
        const char* first = names[next];
        self->Anims00[self->AnimCount54] = created;
        if (gp4::cdecl_<0x005db7d0, int>(first, '1') == 0) {
            GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x00640b60));
            GP4_IAT(SetCurrentDirectoryA_t, 0x005f0294)(savedDir);
            gp4::thiscall_<0x0044f5e0, void>(textures);
            return reinterpret_cast<int>(self);
        }
        gp4::cdecl_<0x005dba30, int>(prefix, first, 0x20);
        prefix[gp4::cdecl_<0x005dd130, int>(prefix, GP4_ARRAY(const char, 0x00640b88))] = 0;
        for (; next < 58; next++) {
            const char* name = names[next];
            if (gp4::cdecl_<0x005db400, int>(name, prefix) == 0) break;
            FlagAnim* anim = self->Anims00[self->AnimCount54];
            if (anim->Count00 >= 15) {
                GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x00640938));
                anim->Count00 = 15;
                continue;
            }
            uint32_t texture = gp4::thiscall_<0x00450710, uint32_t>(anim->Scene224->Owner1ac->Textures04, name, 2,
                                                                    0x7fffffff, 0x7fffffff, 0, 0, 0);
            anim->Frames08[anim->Count00].Texture00 = texture;
            char* to = anim->Frames08[anim->Count00].Name04;
            const char* from = name;
            char c;
            do {
                c = *from++;
                *to++ = c;
            } while (c != 0);
            anim->Count00++;
        }

        FlagAnim* anim = self->Anims00[self->AnimCount54];
        uint32_t frames = anim->Count00;
        anim->Limit04 = frames;
        if (frames >= 15) anim->Limit04 = 15;
        for (uint32_t k = 0; k < anim->Count00; k++) anim->Order358[k] = k;
        for (uint32_t k = 0; k < anim->Count00; k++) anim->Timers228[k].Frame0c = k;
        anim->Enabled354 = 1;
        for (uint32_t k = 0; k < anim->Count00; k++) {
            float* rate = &anim->Timers228[k].Rate00;
            *rate = 7.0f;
            int random = gp4::cdecl_<0x005db0e7, int>();
            if (random < 0x2aaa) *rate = *rate + GP4_GLOBAL(float, 0x005f0428);
            if (random > 0x5554) *rate = *rate + GP4_GLOBAL(float, 0x005f0428);
        }
        if (++self->AnimCount54 > 10) {
            GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x00640b24));
            break;
        }
    } while (next < 58);

    gp4::thiscall_<0x0044f5e0, void>(textures);
    GP4_IAT(SetCurrentDirectoryA_t, 0x005f0294)(savedDir);
    self->Loaded51 = 1;
    self->ObjectCount5c = 0;
    for (int k = 0; k < 100; k++) self->Objects60[k].Material00 = -1;

    uint32_t cursor = 0;
    while (cursor < scene->ObjectCount1b0) {
        uint32_t index = cursor++;
        if (index == 0xffffffff) break;
        const SceneObject* object = index < scene->ObjectCount1b0 ? &scene->Objects1b4[index] : nullptr;
        const char* objectName = object->Block08->Names18[object->NameIndex0c].Text;
        gp4::cdecl_<0x005dba30, int>(prefix, objectName, 0x20);
        const char* end = objectName;
        while (*end) end++;
        prefix[end - objectName] = 0;
        gp4::cdecl_<0x0046f430, void>(prefix);
        if (gp4::cdecl_<0x005db400, int>(prefix, GP4_ARRAY(const char, 0x00640a68)) == 0) continue;
        uint8_t session = GP4_GLOBAL(uint8_t, 0x007c2ea9);
        int visible = 1;
        if ((session == 0 || session == 1 || session == 3) &&
            gp4::cdecl_<0x005db400, int>(prefix, GP4_ARRAY(const char, 0x00640b18)) == 0) {
            visible = 0;
        }
        gp4::thiscall_<0x00457660, void>(scene, visible, index);
        int material = gp4::thiscall_<0x00459400, int>(scene, index, 0);
        do {
            uint32_t slot = scene->MaterialTextures20c[material];
            uint32_t known = self->ObjectCount5c;
            uint32_t k = 0;
            while (k < known && self->Objects60[k].Material00 != material) k++;
            if (k >= known) {
                const TextureSlot* texture = slot != 0xffffffff ? &textures->Slots24[slot] : nullptr;
                const char* file = nullptr;
                if (texture->Path04 != nullptr) {
                    file = gp4::cdecl_<0x005db3d0, const char*>(texture->Path04, '\\');
                    file = file == nullptr ? texture->Path04 : file + 1;
                }
                self->Objects60[self->ObjectCount5c].Anim04 = 0;
                if (file != nullptr) {
                    for (uint32_t a = 0; a < self->AnimCount54; a++) {
                        uint32_t frames = self->Anims00[a]->Count00;
                        for (uint32_t f = 0; f < frames; f++) {
                            if (gp4::cdecl_<0x005dc930, int>(file, self->Anims00[a]->Frames08[f].Name04) == 0) {
                                self->Objects60[self->ObjectCount5c].Anim04 = a;
                                self->Objects60[self->ObjectCount5c].Frame08 = f;
                                gp4::thiscall_<0x00451220, void>(textures, slot);
                                self->Objects60[self->ObjectCount5c].Material00 = material;
                                self->ObjectCount5c++;
                                goto matched;
                            }
                        }
                    }
                }
            matched:
                if (self->ObjectCount5c > 100) {
                    GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x00640a78));
                    self->ObjectCount5c = 100;
                }
            }
            material = gp4::thiscall_<0x00459430, int>(scene);
        } while (material != -1);
    }
    gp4::thiscall_<0x0046ded0, void>(self);
    return reinterpret_cast<int>(self);
}
// The spec: a scene whose material table points at texture slots that may show a flag. The .tex files exist
// but are empty, so every texture load takes its failure path; a few flag names are varied so that the
// "no atx_flag_1", frame limit and animation limit messages are reached.
GP4_IMPL(0x0046d690, CFlagManager_Ctor,
         "thiscall(ptr[0x7528]:bytes, ptr[0x210]:{0x14:u32{=6,7,7,7,8,8,0x20}, "
         "0x1ac:ptr[0x10]:{4:ptr[0x900]:{4:ptr[0x10]:{8:ptr[16]:com=IDirect3DDevice8}, 8:u32{=3}, "
         "0x18:u32{=0,0,8}, 0x1c:u8{=0,1}, 0x1d:u8{=0,1}, 0x1e:u8{=0,1,8}, 0x1f:u8{=0,1}, "
         "0x24:ptr[0x1400]:{0:u32{=3,4}, 0x4c:u32{=0,3,4}, 0x98:u32{=3,4}, 4:u32{=0,0x00641030,0x00640ec8}, "
         "0x50:u32{=0,0x00640dd8,0x00640e00}, 0x9c:u32{=0x00640a68,0x00640cd4,0x00640fa4}}, "
         "0x30:u32{=0xffffffff}, 0x3c:u32{=0x100}, 0x14b*8/1:u8{=0,0x41,0x42,0x5c}, 0x14b:u8{=0x41,0x42},0x8ec:u8{=0,1,2}, "
         "0x8f0:i32{=0,0x15}, 0x8f4:i32{=0,0x15}, 0x8f8:u32}}, "
         "0x1b0:u32{=0,1,2,3,4,5}, "
         "0x1b4:ptr[0x138]:{8*6/0x34:ptr[0x20]:{0:ptr[0x100]:bytes, "
         "0x18:ptr[0x300]:{0*4/0x88:u32{=0x5f676962,0x67616c66,0x47414c46,0x6e617473}, "
         "4*4/0x88:u32{=0x70696761,0x67616c66,0x30315f64}, 8*4/0x88:u32{=0,0x616c665f,0x3230}, "
         "0xc*4/0x88:u32{=0,0x67}, 0:u32{=0x5f676962}, 4:u32{=0x70696761}, 8:u32{=0x616c665f}, 0xc:u32{=0x67}, "
         "0x88:u32{=0x67616c66,0x47414c46}}}, 0xc*6/0x34:u32[0..3]}, "
         "0x1ec:u32{=1,2}, 0x1f0:ptr[0x3a0]:{0x170:u32[6..16], 0x174:ptr[0x400]:{0*16/0x40:u32[0..63], "
         "0x24*16/0x40:u32[0..5], 0x24:u32{=0}, 0x64:u32{=1}, 0xa4:u32{=2}, 0xe4:u32{=3}, 0x124:u32{=4}, "
         "0x164:u32{=5}}, 0x33c:u32[1..8], 0x340:ptr[0x200]:{0*8/0x40:i32[-1..63], 0x24*8/0x40:u32[0..5]}}, "
         "0x20c:ptr[0x100]:{0*64/4:u32[0..60]}}) -> i32; globals=layout=d3ddev_00b2e808; "
         "gfields={0x007ad894:u32[0..3], 0x007c2ea9:u8{=0,1,2,2,3,4}, 0x00a539c4:u32{=0x2e5c2e2e}, "
         "0x00a539c8:u32{=0x2e2e5c2e}, 0x00a539cc:u32{=0x5c,0x475c}, "
         "0x00640fc5:u8{=0x31,0x31,0x31,0x31,0x31,0x37}, 0x00640fb8:u8{=0x61,0x61,0x61,0x61,0x31}, "
         "0x00640fd8:u32{=0x2e365f62,0x2e315f7a,0x2e315f7a}, 0x00640f5f:u32{=0x2e365f67,0x2e315f7a,0x2e315f7a}, "
         "0x00a05c28:u32{=0}, 0x00a05c2c:u32{=0}}; files={*.tex!:empty}; maxinsn=16000000; wall=3600")
