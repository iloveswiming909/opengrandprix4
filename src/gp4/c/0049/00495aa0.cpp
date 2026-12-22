#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_00495aa0_Flag {
    uint8_t Unknown00[4];
    uint8_t Visible04;
    uint8_t Unknown05[0x1f];
};

struct Unknown_00495aa0_Group {
    uint8_t Unknown00[0x14];
    Unknown_00495aa0_Flag* Flags14;
};

struct Unknown_00495aa0_Mesh {
    uint8_t Unknown00[8];
    Unknown_00495aa0_Group* Group08;
    int32_t Index0c;
    uint8_t Unknown10[0x24];
};

struct Unknown_00495aa0_Part {
    uint32_t Light00;
    uint32_t Mesh04;
    uint8_t Unknown08[0x38];
};

struct Unknown_00495aa0_Object {
    uint8_t Unknown00[0x170];
    int32_t PartCount170;
    uint8_t* Parts174;
    uint8_t Unknown178[0x54];
};
#pragma pack(pop)

static inline Unknown_00495aa0_Mesh* FindMesh(uint8_t* model, uint32_t index) {
    if (index < GP4_FIELD(uint32_t, model, 0x1b0))
        return GP4_FIELD(Unknown_00495aa0_Mesh*, model, 0x1b4) + index;
    return 0;
}

// Clears the flag byte of every mesh of the track model, then sets it again for the meshes that the
// objects attach to a light whose colour is (0, 1, 0).
// FUNCTION: GP4 0x00495aa0
void __cdecl FUN_00495aa0() {
    uint8_t* lights = GP4_FIELD(uint8_t*, GP4_GLOBAL(uint8_t*, 0x00a4dc28), 4);
    uint8_t* model = GP4_GLOBAL(uint8_t*, 0x00a512b4);
    uint32_t meshIndex = GP4_FIELD(uint32_t, model, 0x1b0);
    int32_t* lightTable = GP4_FIELD(int32_t*, model, 0x204);
    uint32_t light = GP4_FIELD(uint32_t, model, 0x200);

    while (meshIndex != 0) {
        --meshIndex;
        Unknown_00495aa0_Mesh* mesh = FindMesh(model, meshIndex);
        mesh->Group08->Flags14[mesh->Index0c].Visible04 = 0;
    }

    while (light != 0) {
        --light;
        int32_t entry = lightTable[light];
        uint8_t* state = 0;
        if (entry != -1)
            state = GP4_FIELD(uint8_t*, lights, 0x28) + 4 + entry * 0x54;

        bool green = false;
        bool red = false;
        if (GP4_FIELD(float, state, 0x30) == GP4_GLOBAL(float, 0x005f0420) &&
            GP4_FIELD(float, state, 0x38) == GP4_GLOBAL(float, 0x005f0420) &&
            GP4_FIELD(uint32_t, state, 0x34) == 0x3f800000)
            green = true;
        if (GP4_FIELD(uint32_t, state, 0x30) == 0x3f800000)
            red = true;

        if (green || red) {
            for (uint32_t object = GP4_FIELD(uint32_t, model, 0x1ec); object != 0; --object) {
                Unknown_00495aa0_Object* entryObject =
                    GP4_FIELD(Unknown_00495aa0_Object*, model, 0x1f0) + (object - 1);
                int32_t count = entryObject->PartCount170;
                if (count != 0) {
                    Unknown_00495aa0_Part* part =
                        (Unknown_00495aa0_Part*)(entryObject->Parts174 + 0x20);
                    do {
                        if (part->Light00 == light && green) {
                            Unknown_00495aa0_Mesh* mesh = FindMesh(model, part->Mesh04);
                            mesh->Group08->Flags14[mesh->Index0c].Visible04 = 1;
                        }
                        ++part;
                    } while (--count != 0);
                }
            }
        }
    }
}
GP4_IMPL(0x00495aa0, FUN_00495aa0, "cdecl() -> void; gfields={0x00a4dc28:ptr[0xc]:{4:ptr[0x30]:{0x28:ptr[0x160]:{0x34*4/0x54:f32{=0.0,1.0},0x38*4/0x54:f32{=1.0,0.0},0x3c*4/0x54:f32{=0.0,1.0}}}},0x00a512b4:ptr[0x208]:{0x1b0:u32{=2,3},0x1b4:ptr[0xa0]:{8*3/0x34:ptr[0x18]:{0x14:ptr[0x100]:bytes},0xc*3/0x34:u32[0..5]},0x1ec:u32[0..3],0x1f0:ptr[0x568]:{0x170*3/0x1cc:u32[0..3],0x174*3/0x1cc:ptr[0xc8]:{0x20*3/0x40:u32[0..2],0x24*3/0x40:u32{=0,1}}},0x200:u32[0..3],0x204:ptr[0x10]:{0*4/4:u32{=0,1,2,3}}}}")
