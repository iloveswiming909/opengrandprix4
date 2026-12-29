#include <gp4/gp4.h>
#include <gp4/types/Class_005f0548.h>

const int32_t kCockpitObjects = 0x126;
const uint32_t kNotFound = 0xffffffffu;
const int32_t kSteeringWheelShader = 0x13;

typedef void(__stdcall* OutputDebugStringA_t)(const char* text);

#pragma pack(push, 1)
struct MeshObjectState { uint32_t Flags00; uint8_t Unknown04[0x10]; };
struct MeshObjectMatrix {
    uint8_t Unknown00[0x4c];
    float World4c[16];
    float* RootWorld8c;
    uint8_t Unknown90[4];
};
struct MeshObjectTables {
    MeshObjectState* States00;
    uint8_t Unknown04[4];
    MeshObjectMatrix* Matrices08;
};
struct MeshObject {
    uint8_t Unknown00[8];
    MeshObjectTables* Tables08;
    uint32_t Index0c;
    uint8_t Unknown10[0x24];
};
struct MeshManager {
    uint8_t Unknown000[0x2c];
    Class_005f0548** Meshes02c;
    uint8_t Unknown030[0x8bc];
    uint8_t Flag8ec;
};
struct MeshManagerOwner { uint8_t Unknown00[4]; MeshManager* Manager04; };
struct GP4Cockpit {
    uint8_t Unknown000[0x4c];
    MeshManagerOwner* Owner04c;
    uint8_t Unknown050[0x48];
    int32_t ObjectMesh098[kCockpitObjects];     // which of the two meshes holds the object
    uint32_t ObjectIndex530[kCockpitObjects];   // its index in that mesh, -1: in neither
    uint8_t Unknown9c8[0x126];
    uint8_t ObjectFlagsaee[kCockpitObjects];
    uint8_t Unknownc14[0x174];
    Class_005f0548* Meshesd88[2];               // dashboard, steering wheel
};
#pragma pack(pop)

static MeshObject* ObjectAt(const Class_005f0548* mesh, uint32_t index) {
    return static_cast<MeshObject*>(mesh->object_1b4) + index;
}

static int32_t AllocateCockpitMesh(MeshManagerOwner* owner) {
    return gp4::thiscall_<0x00450cb0, int32_t>(owner->Manager04, 0, 0);   // AllocateMesh
}

// Loads one of the two cockpit meshes and gives all its objects the matrix of its root object.
static void LoadPart(GP4Cockpit* self, MeshManagerOwner* owner, int32_t part, int32_t slot, const char* path) {
    self->Meshesd88[part] = slot == -1 ? nullptr : owner->Manager04->Meshes02c[slot];
    Class_005f0548* mesh = self->Meshesd88[part];
    mesh->values_22c[0] = 1;
    mesh->values_22c[1] = 1;
    mesh->values_22c[2] = 1;
    mesh->values_22c[3] = 0;
    mesh->scale_224 = 4.0f;
    mesh->field_220 = 0;
    mesh->field_228 = 0;
    gp4::thiscall_<0x004569d0, int32_t>(mesh, path, 0);                   // LoadGP4MeshFile
    gp4::thiscall_<0x00457810, uint32_t>(self->Meshesd88[part], 0, -1);   // PrepareMesh

    mesh = self->Meshesd88[part];
    mesh->field_1f8 = 1;
    if (mesh->object_1b4 != nullptr) {
        for (uint32_t i = 0; i < mesh->group_1b0; i++) {
            const MeshObject* root = ObjectAt(mesh, mesh->field_1fc);
            const MeshObject* object = ObjectAt(mesh, i);
            object->Tables08->Matrices08[object->Index0c].RootWorld8c = root->Tables08->Matrices08[root->Index0c].World4c;
        }
        const MeshObject* root = ObjectAt(mesh, mesh->field_1fc);
        root->Tables08->States00[root->Index0c].Flags00 |= 1;
    }
    const uint32_t shader = gp4::cdecl_<0x0045ee70, uint32_t>(kSteeringWheelShader);   // GetShader
    gp4::thiscall_<0x00457260, int32_t>(self->Meshesd88[part], shader, -1, 1);         // ApplyShaderToObject
}

// Loads the dashboard and steering wheel meshes, hides all their objects and finds the cockpit's named objects in
// them; a name in neither mesh is reported to the debugger.
// The tests use one small mesh image for both files. Eight of the 294 names stay as they are; the others are those of
// the image's two objects (n_a, n_b) or a missing one (n_c).
// FUNCTION: GP4 0x0046f850
void __fastcall CGP4Cockpit_LoadMesh(GP4Cockpit* self, void* /*edx*/, MeshManagerOwner* owner) {
    self->Owner04c = owner;
    MeshManager* manager = owner->Manager04;
    const uint8_t savedFlag = manager->Flag8ec;
    manager->Flag8ec = 1;
    GP4_GLOBAL(int32_t, 0x00a4a208) = AllocateCockpitMesh(owner);
    LoadPart(self, owner, 0, GP4_GLOBAL(int32_t, 0x00a4a208), GP4_ARRAY(const char, 0x00642944));   // cars\cockpits\cockpit_dash.gp4
    GP4_GLOBAL(int32_t, 0x00a4a20c) = AllocateCockpitMesh(owner);
    LoadPart(self, owner, 1, GP4_GLOBAL(int32_t, 0x00a4a20c), GP4_ARRAY(const char, 0x00642924));   // cars\cockpits\cockpit_wheel.gp4
    manager->Flag8ec = savedFlag;

    bool found[kCockpitObjects] = {};
    for (int32_t i = 0; i < kCockpitObjects; i++) {
        self->ObjectMesh098[i] = 0;
        self->ObjectIndex530[i] = kNotFound;
    }
    const char* const* names = GP4_ARRAY(const char* const, 0x006412f8);   // cockpitObjectNames
    for (int32_t part = 0; part < 2; part++) {
        for (uint32_t i = self->Meshesd88[part]->group_1b0; i != 0; i--) {
            gp4::thiscall_<0x00457660, void>(self->Meshesd88[part], 0, i - 1);   // SetObjectVisible
        }
        for (int32_t i = 0; i < kCockpitObjects; i++) {
            const uint32_t index = gp4::thiscall_<0x00457200, uint32_t>(self->Meshesd88[part], names[i]);   // GetObjectIndexByName
            if (index != kNotFound) {
                self->ObjectIndex530[i] = index;
                self->ObjectMesh098[i] = part;
                found[i] = true;
            }
        }
    }

    const OutputDebugStringA_t outputDebugString = GP4_IAT(OutputDebugStringA_t, 0x005f0290);
    for (int32_t i = 0; i < kCockpitObjects; i++) {
        if (!found[i]) {
            char message[200];
            gp4::cdecl_<0x005db088, int>(message, GP4_ARRAY(const char, 0x006428e8), names[i]);   // sprintf
            outputDebugString(message);
        }
    }

    for (int32_t i = 0; i < kCockpitObjects; i++) self->ObjectFlagsaee[i] = 1;
    self->ObjectFlagsaee[0] = 0;
    self->ObjectFlagsaee[0x123] = 0;
    self->ObjectFlagsaee[0x124] = 0;
    gp4::thiscall_<0x0046fc40, int32_t>(self);   // Cockpit_ResetAllDisplayParts
}
// The version 4 keyword (0x32 of the loader's table 0x0063ef90) is set to "MSH4" in the table and in the image.
GP4_IMPL(0x0046f850, CGP4Cockpit_LoadMesh,
         "thiscall(ptr[0xd90]:bytes, "
         "ptr[8]:{4:ptr[0x900]:{4:ptr[0x10]:{4:ptr[0x900]:{4:ptr[0x10]:{8:ptr[16]:com=IDirect3DDevice8}, "
         "8:u32[0..2], 0xc:u32{=0,1}, 0x24:ptr[0x390]:{0*12/0x4c:u32{=1}}@heap, 0x28:ptr[0xa80]:bytes@heap, 0x30:u32{=0xffffffff}, 0x34:u32{=0xffffffff}, "
         "0x38:u32{=0xffffffff}, 0x3c:u32{=12}, 0x40:u32{=32}, 0x14b*4/1:u8{=0x41,0x42}, 0x8ec:u8{=0,1,2}, 0x8f0:u32{=0,0x15}, 0x8f4:u32{=0x4b,0x50}, 0x8f8:u32{=1,2,3}}, "
         "8:ptr[16]:com=IDirect3DDevice8}, "
         "0x2c:ptr[0x80]:{0*32/4:u32{=0}}@heap, 0x38:u32{=0xffffffff,0}, 0x44:u32{=32}, 0x8ec:u8{=0,1,2}}}) -> void; "
         "gfields={0x006412f8:ptr[8]:{0:u32{=0x00615f6e}}, 0x006412fc:ptr[8]:{0:u32{=0x00625f6e}}, "
         "0x00641320*284/4:ptr[4]:{0:u32{=0x00615f6e,0x00615f6e,0x00625f6e,0x00625f6e,0x00635f6e}}, "
         "0x009fb3f8*20/4:ptr[0x20]:{0:ptr[0x40]:{0x10:u32{=0x005a8350}}, 4:u8{=1,2}, 5:u8{=1,2}, 0xc:u32{=0x112,0x212}}, "
         "0x0063f058:ptr[8]:{0:u32{=0x3448534d}}, 0x00a05c28:u32{=0}, 0x00a05c2c:u32{=0}, 0x00a05c30:u32{=0}, 0x00a05c38:u32{=0}, 0x00a05c3c:u32{=0}}; "
         "files={*.gp4!:buf[0x268]:{"
         "0:u32{=0x4d345047}, 4:u32{=0x42485345}, 8:u16{=0x4e49}, 0xa:u32{=0x3448534d,0x3448534d,0x3448534d,0x41414141}, 0xe:u16{=0x4122}, 0x10:u8{=0x22}, 0x11:u32{=1}, 0x15:u32{=0x13}, 0x19:u32{=0x17}, 0x1d:u32{=0x11}, 0x21:u32{=2}, "
         // the objects n_a and n_b; the root is the first one without a parent
         "0x4a*32/4:f32[-4..4], 0xf7*32/4:f32[-4..4], 0x25*2/0xad:u32{=0x18}, 0x29:u32{=0x615f6e22}, 0xd6:u32{=0x625f6e22}, 0x2d*2/0xad:u8{=0x22}, "
         "0x2e*2/0xad:u32{=0x23}, 0x32:u32{=0xffffffff,1}, 0xdf:u32{=0xffffffff}, 0x36*2/0xad:u32{=0x24}, 0x3a*2/0xad:u32{=0xffffffff}, 0x3e*2/0xad:u32{=0x25}, 0x42*2/0xad:u32{=0xffffffff}, "
         "0x46*2/0xad:u32{=0x19}, 0x56*2/0xad:u32{=0x1a}, 0x66*2/0xad:u32{=0x1b}, 0x76*2/0xad:u32{=0x1c}, 0x86*2/0xad:u32{=0x1f}, 0x96*2/0xad:u32{=0x20}, 0x9e*2/0xad:u32{=0x31}, "
         "0xba*2/0xad:u32{=0x30}, 0xbe*2/0xad:u32{=0xffffffff}, 0xc2*2/0xad:u32{=0xffffffff}, 0xca*2/0xad:u32{=0x2c}, 0xce*2/0xad:u32[0..127], 0x17f:u32{=0x22}, "
         // the texture g.tga, no materials
         "0x183:u32{=1}, 0x187:u32{=0x11}, 0x18b:u32{=1}, 0x18f:u32{=0x742e6722}, 0x193:u16{=0x6167}, 0x195:u8{=0x22}, 0x196:u32{=0x22}, "
         "0x19a:u32{=2}, 0x19e:u32{=0x11}, 0x1a2:u32{=0}, 0x1a6:u32{=0x22}, "
         // one part without vertices; each object owns one of its five subsets
         "0x1aa:u32{=0x28}, 0x1ae:u32[0..400], 0x1b2:u32{=0}, 0x1b6:u32{=0,1,2,3}, 0x1ba:u32{=0}, 0x1be:u32{=1}, "
         "0x1c2:u32{=0x16}, 0x1c6:u32{=0x11}, 0x1ca:u32{=5}, 0x1ce*5/0x14:u32[0..50], 0x1d2*5/0x14:u32[0..80], 0x1d6*5/0x14:u32[0..14], 0x1da*5/0x14:u32{=0,0xffffffff}, 0x1de*5/0x14:u32{=0,1}, 0x232:u32{=0x22}, "
         "0x236:u32{=0x21}, 0x23a:u32{=0x11}, 0x23e:u32{=2}, 0x242:u32{=0}, 0x246:u32{=1}, 0x24a:u32{=0}, 0x24e:u32{=1}, 0x252:u32{=1}, 0x256:u32{=1}, 0x25a:u32{=0x22}, 0x25e*2/4:u32{=0xffffffff}}, "
         "*!:empty}; maxinsn=8000000; wall=1800")
