#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Vec3_4efd50 { float x, y, z; };
struct Record_a97c30 {
    uint8_t active;                 // +0x000
    uint8_t Unknown001[3];
    int32_t id;                     // +0x004
    Vec3_4efd50 pos[7][4];          // +0x008
    Vec3_4efd50 Unknown158[7][4];   // +0x158
    uint8_t cornerSet[4];           // +0x2a8
    Vec3_4efd50 pos2[7][4];         // +0x2ac
    uint32_t colour[7][4];          // +0x3fc
    float u[7][4];                  // +0x46c
    float v[7][4];                  // +0x4dc
};
#pragma pack(pop)

#define g_records GP4_ARRAY(Record_a97c30, 0x00a97c30)

static __forceinline int FindSlot(int id) {
    for (int i = 0; i < 21; i++) {
        if (g_records[i].active && g_records[i].id == id)
            return i;
    }
    return -1;
}

// FUNCTION: GP4 0x004efd50
void __fastcall FUN_004efd50(uint8_t* self, void* /*edx*/, int id, int typeIndex, int matrixIndex) {
    int slot = FindSlot(id);
    if (slot == -1) {
        slot = 0;
        while (g_records[slot].active)
            slot++;
    }
    Record_a97c30* rec = &g_records[slot];
    rec->id = id;
    rec->active = 1;

    Vec3_4efd50 zero;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    for (int k = 0; k < 28; k++) {
        (&rec->colour[0][0])[k] = 0;
        (&rec->pos2[0][0])[k] = zero;
    }

    int type = GP4_ARRAY(int8_t, 0x00a94f79)[typeIndex * 0x3c];
    for (int row = 0; row < 7; row++) {
        gp4::x87::Ext u = gp4::x87::ext_i32(row) * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0c08))
            * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f06b4))
            + gp4::x87::ext_f32(GP4_ARRAY(float, 0x00664c28)[type * 2]);
        for (int col = 0; col < 4; col++) {
            rec->u[row][col] = gp4::x87::narrow_f32(u);
            rec->v[row][col] = gp4::x87::narrow_f32(
                (gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0428))
                 - gp4::x87::ext_i32(col) * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0bd8)))
                * gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0424))
                + gp4::x87::ext_f32(GP4_ARRAY(float, 0x00664c2c)[type * 2]));
            if (row == 6)
                rec->u[row][col] = gp4::x87::narrow_f32(u - gp4::x87::ext_f32(GP4_GLOBAL(float, 0x005f0848)));
        }
    }

    for (int c = 0; c < 4; c++) {
        rec->cornerSet[c] = 1;
        int vertex = *(int*)(*(uint8_t**)(self + 0x8968) + 0x2c)
                   - *(int*)(*(uint8_t**)(self + 0x8970) + 0x2c) + c;
        gp4::stdcall_<0x0055bdef, int>(&rec->pos[0][c],
                                       vertex * 0x20 + *(int*)(*(uint8_t**)(self + 0x89c8) + 0x2c),
                                       self + 0x26b8 + matrixIndex * 0x48);
    }

    for (int r = 0; r < 6; r++) {
        for (int j = 0; j < 4; j++) {
            rec->colour[r + 1][j] = 0;
            rec->pos[r + 1][j] = rec->pos[r][j];
            rec->pos[r + 1][j].y -= GP4_GLOBAL(float, 0x005f09dc);
            rec->pos2[r + 1][j] = rec->pos2[r][j];
        }
    }
    GP4_GLOBAL(uint8_t, 0x00a96aa4) = 0;
}
GP4_IMPL(0x004efd50, FUN_004efd50,
         "thiscall(ptr[0x89d0]:{0x26b8*72/4:f32{=1.0,0.5,-2.0,0.25,3.0}, 0x8968:ptr[0x40]:{0x2c:u32[0..3]}, 0x8970:ptr[0x40]:{0x2c:u32[0..3]}, 0x89c8:ptr[0x40]:{0x2c:ptr[0x200]+0x80:f32{=1.0,2.5,-3.0,0.5,100.25}}}, i32{=0,1,2,3}, i32[0..7], i32[0..3]) -> void; gfields={0x00a97c30*21/0x54c:u8{=0,1}, 0x00a97c34*21/0x54c:u32{=0,1,2,3}, 0x00a94f79*8/0x3c:u8{=0,1,2,3}}")
