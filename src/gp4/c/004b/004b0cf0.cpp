#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/CReflectedScene.h>
#include <gp4/types/Class_005f0548.h>
#include <gp4/types/Class_005f04b8.h>

#pragma pack(push, 1)
struct Matrix_004b0cf0 {
    float M[16];
};
// Scene node, 0x14 bytes.
struct Node_004b0cf0 {
    uint32_t Flags00;       // 8 = drawable, 0x10 = visible, 0x40 = translucent, 0x1000 = excluded here
    uint32_t Kind04;        // 8 = half distance, 0x2000000 = drawn in place (not mirrored)
    uint8_t Unknown08[8];
    float Alpha10;
};
// Links of a node, as record indices of the model (-1 for none), 0x10 bytes.
struct NodeLinks_004b0cf0 {
    uint32_t Link00;
    uint32_t Link04;
    uint8_t Unknown08[8];
};
// 0x88 bytes: a name string, then the placement matrix.
struct NodePlace_004b0cf0 {
    uint8_t Unknown00[0x40];
    Matrix_004b0cf0 Matrix40;
    uint8_t Unknown80[8];
};
struct NodeTables_004b0cf0 {
    Node_004b0cf0* Nodes00;
    uint8_t Unknown04[0xc];
    NodeLinks_004b0cf0* Links10;
    uint8_t Unknown14[4];
    NodePlace_004b0cf0* Places18;
};
// Object record of the model, 0x34 bytes.
struct Object_004b0cf0 {
    uint8_t Unknown00[8];
    NodeTables_004b0cf0* Tables08;
    int32_t Index0c;
    uint8_t Unknown10[0x24];
};
// Header of the model's vtable: slot 4 draws one object with a world matrix.
struct ModelVtbl_004b0cf0 {
    const void* Slots00[4];
    void(__fastcall* DrawObject10)(Class_005f0548* self, void* edx, uint32_t index, const Matrix_004b0cf0* world,
                                   int32_t mirrored);
};
#pragma pack(pop)

// Grid query over the model's objects: centre, radius, and the object index the cursor stands on.
#define g_queryX GP4_GLOBAL(float, 0x00a66240)
#define g_queryY GP4_GLOBAL(float, 0x00a66244)
#define g_queryZ GP4_GLOBAL(float, 0x00a66248)
#define g_queryRadius GP4_GLOBAL(float, 0x00a6624c)
#define g_queryObject GP4_GLOBAL(uint32_t, 0x00a66250)
#define g_pObjectGrid GP4_GLOBAL(void*, 0x00a53a9c)
#define g_bView_ModeForRenderer GP4_GLOBAL(int8_t, 0x00a6e21c)

#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)  // 0.0
#define DAT_005f0424 GP4_GLOBAL(float, 0x005f0424)  // 0.5
#define DAT_005f0428 GP4_GLOBAL(float, 0x005f0428)  // 1.0
#define DAT_005f04dc GP4_GLOBAL(float, 0x005f04dc)
#define DAT_005f08f0 GP4_GLOBAL(float, 0x005f08f0)
#define DAT_005f0958 GP4_GLOBAL(float, 0x005f0958)
#define DAT_005f0a8c GP4_GLOBAL(float, 0x005f0a8c)
#define DAT_005f0b58 GP4_GLOBAL(float, 0x005f0b58)
#define DAT_005f0b5c GP4_GLOBAL(float, 0x005f0b5c)
#define DAT_00a51fa8 GP4_GLOBAL(float, 0x00a51fa8)
#define DAT_00a51fac GP4_GLOBAL(float, 0x00a51fac)
#define DAT_00a51fb0 GP4_GLOBAL(float, 0x00a51fb0)
#define DAT_00a53288 GP4_GLOBAL(float, 0x00a53288)
#define DAT_00a53294 GP4_GLOBAL(float, 0x00a53294)
#define DAT_00a53298 GP4_GLOBAL(float, 0x00a53298)
#define DAT_00a5329c GP4_GLOBAL(float, 0x00a5329c)

const uint32_t kDrawnInPlace = 0x2000000;
const uint32_t kReflectionPass = 0x2000000;

using gp4::x87::Ext;
using gp4::x87::ext_f32;
using gp4::x87::fcom;
using gp4::x87::narrow_f32;

static __forceinline Object_004b0cf0* ObjectAt(const Class_005f0548* model, uint32_t index) {
    return index < model->group_1b0 ? static_cast<Object_004b0cf0*>(model->object_1b4) + index : nullptr;
}

static __forceinline Node_004b0cf0* NodeOf(const Object_004b0cf0* object) {
    return &object->Tables08->Nodes00[object->Index0c];
}

// field_554 selects the pass's cull mode: `mode` when the capability byte allows it, else 1.
static __forceinline void SelectMode(Class_005f04b8* device, uint32_t mode, int capability) {
    device->field_554 = mode;
    if (device->pad_56c[capability] == 0) {
        device->field_554 = 1;
    }
}

static __forceinline void UpdateTranslucent(Node_004b0cf0* node) {
    const bool translucent = (fcom(ext_f32(node->Alpha10), ext_f32(DAT_005f0428)) & 0x500) == 0x100;
    if (translucent) {
        node->Flags00 |= 0x40u;
    } else {
        node->Flags00 &= ~0x40u;
    }
}

// True when the object and everything reached through its first and second links is visible, i.e. when the
// object needs no separate draw here.
static bool ChainsVisible(const Class_005f0548* model, Object_004b0cf0* object) {
    Object_004b0cf0* it = object;
    do {
        const int32_t node = it->Index0c;
        if (((it->Tables08->Nodes00[node].Flags00 >> 4) & 1) == 0) {
            return false;
        }
        const uint32_t link = it->Tables08->Links10[node].Link00;
        if (link == 0xffffffffu) break;
        it = ObjectAt(model, link);
    } while (it != nullptr);
    it = object;
    do {
        if (gp4::thiscall_<0x004b1390, uint8_t>(it) == 0) {
            return false;
        }
        const uint32_t link = it->Tables08->Links10[it->Index0c].Link04;
        if (link == 0xffffffffu) break;
        it = ObjectAt(model, link);
    } while (it != nullptr);
    return true;
}

// Draws the model's objects around the look-at point into the reflected scene: walks the grid cells within
// `range`, fades each object out over the outer part of the range (alpha at most `strength`), and draws it
// mirrored in y about its own origin, or in place when its node kind says so.
// FUNCTION: GP4 0x004b0cf0
void __fastcall FUN_004b0cf0(CReflectedScene* self, void* /*edx*/, Class_005f0548* model, float strength, float range,
                             int32_t /*unused*/) {
    if (*reinterpret_cast<const uint32_t*>(&model->pad_004[0x10]) < 5) {
        return;
    }
    const uint16_t strengthTest = fcom(ext_f32(strength), ext_f32(DAT_005f0420)) & 0x4100;
    if (strengthTest == 0x100 || strengthTest == 0x4000) {
        return;
    }

    const float ahead = g_bView_ModeForRenderer == -0x80 ? DAT_005f0a8c : DAT_005f0958;
    const float aheadZ = narrow_f32(ext_f32(DAT_00a5329c) * ext_f32(ahead));
    const float scale = narrow_f32(ext_f32(DAT_00a53288) * ext_f32(DAT_005f0b5c));
    const float offsetX = narrow_f32(ext_f32(DAT_00a53294) * ext_f32(ahead) * ext_f32(scale));
    const float centreX = narrow_f32(ext_f32(offsetX) + ext_f32(DAT_00a51fa8));
    const float centreY =
        narrow_f32(ext_f32(DAT_00a53298) * ext_f32(ahead) * ext_f32(scale) + ext_f32(DAT_00a51fac));
    const float centreZ = narrow_f32(ext_f32(aheadZ) * ext_f32(scale) + ext_f32(DAT_00a51fb0));
    g_queryX = centreX;
    g_queryY = centreY;
    g_queryZ = centreZ;
    g_queryRadius = narrow_f32(ext_f32(range) * ext_f32(DAT_005f08f0));

    gp4::thiscall_<0x0044d290, int>(self->owner_004, 7, 1);  // DeviceQueueRenderState
    gp4::thiscall_<0x0044d290, int>(self->owner_004, 0xe, 1);
    gp4::thiscall_<0x0044d290, int>(self->owner_004, 0x17, 2);
    if (gp4::cdecl_<0x004b38d0, uint8_t>(g_pObjectGrid, &g_queryX) == 0) {
        return;
    }

    Matrix_004b0cf0 mirror;
    gp4::stdcall_<0x0055ccbb, void*>(&mirror, 1.0f, -1.0f, 1.0f);  // D3DXMatrixScaling
    const float rangeSquared = narrow_f32(ext_f32(range) * ext_f32(range));
    Matrix_004b0cf0 identity = {{1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
                                 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f}};
    float fade = narrow_f32(ext_f32(range) * ext_f32(DAT_005f04dc));
    if ((fcom(ext_f32(DAT_005f0b58), ext_f32(fade)) & 0x4100) == 0) {
        fade = DAT_005f0b58;
    }
    const float fadeSquared = narrow_f32(ext_f32(fade) * ext_f32(fade));

    Class_005f04b8* device = static_cast<Class_005f04b8*>(self->owner_004);
    const uint32_t passFlags = static_cast<uint32_t>(device->field_570) | kReflectionPass;
    device->field_570 = static_cast<int32_t>(passFlags);
    const float fadeStart = narrow_f32(ext_f32(rangeSquared) - ext_f32(fadeSquared));
    SelectMode(device, 2, 0);

    do {
        const uint32_t index = g_queryObject;
        Object_004b0cf0* object = ObjectAt(model, index);
        const uint32_t kind = NodeOf(object)->Kind04;
        if (kind != kDrawnInPlace) {
            if ((NodeOf(object)->Flags00 & 0x1008u) != 8u) continue;
            if (ChainsVisible(model, object)) continue;
        }

        float position[3];
        float radius;
        gp4::thiscall_<0x0045b260, int>(object, position, &radius);
        const Ext dz = ext_f32(position[2]) - ext_f32(centreZ);
        const Ext dx = ext_f32(position[0]) - ext_f32(centreX);
        Ext distance = dx * dx + dz * dz - ext_f32(radius) * ext_f32(radius);
        if ((kind & 8u) != 0) {
            distance = distance * ext_f32(DAT_005f0424);
        }
        if ((fcom(distance, ext_f32(rangeSquared)) & 0x500) != 0x100) continue;

        Ext alpha = ext_f32(DAT_005f0428);
        if ((fcom(distance, ext_f32(fadeStart)) & 0x500) != 0x100) {
            alpha = alpha - (distance - ext_f32(fadeStart)) / ext_f32(fadeSquared);
        }
        alpha = alpha * ext_f32(strength);
        if ((fcom(ext_f32(DAT_005f0428), alpha) & 0x500) == 0x100) {
            alpha = ext_f32(DAT_005f0428);
        } else if ((fcom(alpha, ext_f32(DAT_005f0420)) & 0x4100) != 0) {
            continue;
        }

        const float savedAlpha = NodeOf(object)->Alpha10;
        NodeOf(object)->Alpha10 = narrow_f32(alpha);
        UpdateTranslucent(NodeOf(object));
        const ModelVtbl_004b0cf0* vtbl = static_cast<const ModelVtbl_004b0cf0*>(model->vtable);
        if ((kind & kDrawnInPlace) == 0) {
            const Object_004b0cf0* placed = ObjectAt(model, index);
            const Matrix_004b0cf0 place = placed->Tables08->Places18[placed->Index0c].Matrix40;
            const float x = place.M[12];
            const float y = place.M[13];
            const float z = place.M[14];
            Matrix_004b0cf0 toWorld;
            Matrix_004b0cf0 world;
            gp4::stdcall_<0x0055cd4b, void*>(&toWorld, x, y, z);  // D3DXMatrixTranslation
            gp4::stdcall_<0x0055cd4b, void*>(&world, -x, -y, -z);
            gp4::stdcall_<0x0055c3ee, void*>(&world, &world, &mirror);  // D3DXMatrixMultiply
            gp4::stdcall_<0x0055c3ee, void*>(&world, &world, &toWorld);
            vtbl->DrawObject10(model, nullptr, index, &world, 1);
        } else {
            SelectMode(static_cast<Class_005f04b8*>(self->owner_004), 3, 1);
            vtbl->DrawObject10(model, nullptr, index, &identity, 0);
            SelectMode(static_cast<Class_005f04b8*>(self->owner_004), 2, 0);
        }
        NodeOf(object)->Alpha10 = savedAlpha;
        UpdateTranslucent(NodeOf(object));
    } while (gp4::cdecl_<0x004b3a10, uint8_t>(g_pObjectGrid, &g_queryX) != 0);

    SelectMode(static_cast<Class_005f04b8*>(self->owner_004), 3, 1);
    static_cast<Class_005f04b8*>(self->owner_004)->field_570 = static_cast<int32_t>(passFlags & ~kReflectionPass);
}
// The linked objects sit at fixed addresses so that they can point at each other as in the game: device
// 0x00a80000, model 0x00a84000 (real vtable 0x005f0548), its records, one node-table set, two draw batches. The
// batches' shader slot is 0x004598c0, which copies the node bytes, so the alpha and flags set for the draw are seen.
GP4_IMPL(0x004b0cf0, FUN_004b0cf0,
    "thiscall(ptr[0x140]:{4:u32{=0x00a80000}}, i32{=0x00a84000}, f32{=-1.0,0.0,0.3,0.5,1.0,1.0,2.5}, f32{=1.5,4.0,10.0,30.0,100.0,1000.0}, i32) -> void; "
    "gfields={"
    // query inputs
    "0x00a6e21c:u8{=0x80,0,1}, 0x00a53288:f32{=0.0,1.0,10.0}, 0x00a53294:f32[-1.0..1.0], 0x00a53298:f32[-1.0..1.0], 0x00a5329c:f32[-1.0..1.0], "
    "0x00a51fa8:f32[-4.0..4.0], 0x00a51fac:f32[-4.0..4.0], 0x00a51fb0:f32[-4.0..4.0], "
    // object grid
    "0x00a53a9c:ptr[0x2018]:{4:ptr[0x40]:{0:u16{=0,1,3,4,5,5}, 2*5/2:u16{=0,1,2,3,0x4000,0x8001,0x4002,0x8003}, 0x10:u16{=0,2,3}, 0x12*3/2:u16{=0,1,2,3}}, "
    "8*4096/2:u16{=0,0,8}, 0x2008:f32{=-300.0}, 0x200c:f32{=200.0}, 0x2010:f32{=-300.0}, 0x2014:f32{=200.0}}, "
    // device
    "0x00a80004:ptr[0xbb0]:bytes, 0x00a80008:ptr[16]:com=IDirect3DDevice8, 0x00a80034*256/4:u32{=0,1,2}, 0x00a80434*256/1:u8{0,0x80}, "
    "0x00a80554:u32{=0,1,2,3}, 0x00a8056c:u8{=0,1}, 0x00a8056d:u8{=0,1}, 0x00a80570:u32{=1,2,3,0x02000001}, 0x00a80574*256/1:u8{=0xff,0xff,0,1,2}, "
    "0x00a80674*256/8:u32{=0,1,2}, 0x00a80e74:u8{=0,1,2,3}, 0x00a81fb0:u32{=0,1}, 0x00a81fc0:u32{=0,32}, 0x00a81fd0:u32{=0,1}, 0x00a81fd4:u32{=0,1}, "
    // model
    "0x00a84000:u32{=0x005f0548}, 0x00a84014:u32{=0,4,5,6,9,100}, 0x00a841ac:u32{=0x00a80000}, 0x00a841b0:u32{=4}, 0x00a841b4:u32{=0x00a84400}, "
    "0x00a841b8:ptr[0x58]:{0*4/0x14:u32{=0,8}, 4*4/0x14:u32{=0,1,3,3}}, 0x00a841c0:ptr[0x254]:bytes, 0x00a841f0:u32{=0x00a85200}, "
    "0x00a841f8:u8{=0,1}, 0x00a841fc:u32[0..3], "
    // records: object i uses node 3 - i
    "0x00a84404*4/0x34:u32{=0,0x00a84000}, 0x00a84408*4/0x34:u32{=0x00a84600}, 0x00a8440c:u32{=3}, 0x00a84440:u32{=2}, 0x00a84474:u32{=1}, 0x00a844a8:u32{=0}, "
    "0x00a84410*4/0x34:u32{=0,1,1,0xffffffff}, 0x00a84414*4/0x34:u32{=0,1,2}, 0x00a84418*4/0x34:ptr[0x10]:{0*4/4:u32{=0,1}}, "
    // node tables
    "0x00a84600:u32{=0x00a84700}, 0x00a84604:u32{=0x00a84800}, 0x00a84608:u32{=0x00a84a00}, 0x00a84610:u32{=0x00a84900}, 0x00a84614:u32{=0x00a85000}, 0x00a84618:u32{=0x00a84d00}, "
    "0x00a84700*4/0x14:u32{=0,8,8,0x18,0x18,0x58,0x1008,0x1018,0x48}, 0x00a84704*4/0x14:u32{=0,8,0x10,0x02000000,0x02000008}, "
    "0x00a84708*4/0x14:u32, 0x00a8470c*4/0x14:u32{=0,1}, 0x00a84750*12/4:u32{=0,1,2},0x00a84710*4/0x14:f32{=0.0,0.25,1.0,2.0}, "
    "0x00a84800*4/0x3c:f32{=0.0,0.5,1.0,3.0}, 0x00a84804*4/0x3c:f32{=0.0,0.5,3.0}, 0x00a84808*4/0x3c:f32[-6.0..6.0], 0x00a8480c*4/0x3c:f32[-6.0..6.0], "
    "0x00a84810*4/0x3c:f32[-6.0..6.0], 0x00a8482c*4/0x3c:f32[-12.0..12.0], 0x00a84830*4/0x3c:f32[-12.0..12.0], 0x00a84834*4/0x3c:f32[-12.0..12.0], 0x00a84838*4/0x3c:u8{=0,1,1,1}, "
    "0x00a84930:u32{=1,2,3,9,0xffffffff}, 0x00a84934:u32{=1,2,3,9,0xffffffff}, 0x00a84920:u32{=2,3,0xffffffff}, 0x00a84924:u32{=2,3,0xffffffff}, "
    "0x00a84910:u32{=3,9,0xffffffff}, 0x00a84914:u32{=3,9,0xffffffff}, 0x00a84900:u32{=9,0xffffffff}, 0x00a84904:u32{=9,0xffffffff}, "
    "0x00a84a00*148/4:f32[-2.0..2.0], 0x00a84a8c*4/0x94:ptr[0x48]:f32[-2.0..2.0], 0x00a84a90*4/0x94:u8{=0,1}, "
    "0x00a84d00*136/4:f32[-20.0..20.0], "
    // shader stand-ins of the draw items, and the two draw batches
    "0x00a85000*4/0x24:u32{=0,0x00a85100,0x00a85180}, 0x00a85100:ptr[0x18]:{0x14:u32{=0x004598c0}}, 0x00a8515c:u32{=1,2}, 0x00a85180:ptr[0x18]:{0x14:u32{=0x004598c0}}, 0x00a851dc:u32{=1,2}, "
    "0x00a85204*2/0x1cc:u32{=0x00a84000}, 0x00a85224*2/0x1cc:u32{=32}, 0x00a85228*2/0x1cc:ptr[0x90]:{0x80*3/4:f32{=1.0,2.0}}, "
    "0x00a8533c*2/0x1cc:ptr[16]:com=IDirect3DVertexBuffer8, 0x00a85340*2/0x1cc:ptr[16]:com=IDirect3DIndexBuffer8, "
    "0x00a85368*2/0x1cc:u32{=0x00a85100}, 0x00a85370*2/0x1cc:u32{=0,1,2,2}, 0x00a85374*2/0x1cc:u32{=0x00a84700}}")
