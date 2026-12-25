#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
struct Vec2_004deed0 { float x; float z; };
struct Unknown_004deed0 {
    uint8_t Unknown00[0x11];
    uint8_t Cars11[0x16];
    uint8_t CarCount27;
    float F28;
    float F2c;
    float F30;
    float F34;
    float F38;
    float F3c;
    float F40;
    float F44;
    float F48;
    float F4c;
    float F50;
    float F54;
    float F58;
    float F5c;
    float F60;
    float F64;
    float F68;
    float F6c;
    float F70;
    uint8_t Unknown74[0xc];
    uint8_t CarCount80;
    uint8_t VertexCount81;
    uint8_t Unknown82[2];
    int8_t* LinkCounts84;
    uint8_t** Links88;
    Vec2_004deed0* Outer8c;
    Vec2_004deed0* Inner90;
    Vec2_004deed0* Dirs94;
    Vec2_004deed0* Positions98;
    float Radius9c;
};
#pragma pack(pop)

// Collects the cars near car `car`, builds four inner and four outer outline points for
// each, then links every pair of points whose segment passes the triangle tests against
// all the inner outlines.
// FUNCTION: GP4 0x004deed0
void __fastcall FUN_004deed0(Unknown_004deed0* self, void* /*edx*/, int view, int car) {
    Vec2_004deed0 pos;
    Vec2_004deed0 dir;
    self->Cars11[0] = (uint8_t)car;
    self->CarCount27 = 1;
    gp4::thiscall_<0x004dea30, uint32_t>(self, view, car, &pos, &dir);
    self->F64 = 1.0f;
    self->F3c = 1.0f;
    self->F28 = dir.z;
    self->F50 = dir.z;
    self->F34 = 0.0f;
    self->F30 = -dir.x;
    self->F2c = 0.0f;
    self->F44 = 0.0f;
    self->F40 = 0.0f;
    self->F38 = 0.0f;
    self->F54 = 0.0f;
    self->F4c = 0.0f;
    self->F60 = 0.0f;
    self->F5c = 0.0f;
    self->F58 = 0.0f;
    self->F48 = dir.x;
    self->F68 = pos.x;
    self->F6c = 0.0f;
    self->F70 = pos.z;

    if (GP4_GLOBAL(uint8_t, 0x00aa1b54) != 0 || view >= GP4_GLOBAL(int, 0x00aa1b20)) {
        float minX = pos.x - self->Radius9c;
        float maxX = pos.x + self->Radius9c;
        float minZ = pos.z - self->Radius9c;
        float maxZ = pos.z + self->Radius9c;
        for (int other = 0; other < 0x16; other++) {
            if (other != car) {
                gp4::thiscall_<0x004dea30, uint32_t>(self, view, other, &pos, &dir);
                if (pos.x > minX && pos.x < maxX && pos.z > minZ && pos.z < maxZ) {
                    self->Cars11[self->CarCount27] = (uint8_t)other;
                    self->CarCount27++;
                }
            }
        }
    }

    char vertices = 0;
    for (int n = 0; n < (int)self->CarCount27; n++) {
        gp4::thiscall_<0x004dea30, uint32_t>(self, view, (int)self->Cars11[n], &self->Positions98[n], &self->Dirs94[n]);
        float dz1 = self->Dirs94[n].z;
        float dz2 = self->Dirs94[n].z;
        float ndx = -self->Dirs94[n].x;
        float dx = self->Dirs94[n].x;
        for (int k = 0; k < 4; k++) {
            int v = vertices;
            vertices++;
            self->Inner90[v].x = dx * GP4_ARRAY(float, 0x00662340)[k * 2 + 1]
                + dz1 * GP4_ARRAY(float, 0x00662340)[k * 2] + self->Positions98[n].x;
            self->Inner90[v].z = dz2 * GP4_ARRAY(float, 0x00662340)[k * 2 + 1]
                + ndx * GP4_ARRAY(float, 0x00662340)[k * 2] + self->Positions98[n].z;
            self->Outer8c[v].x = (GP4_ARRAY(float, 0x00662360)[k * 2 + 1] + GP4_ARRAY(float, 0x00662340)[k * 2 + 1]) * dx
                + (GP4_ARRAY(float, 0x00662360)[k * 2] + GP4_ARRAY(float, 0x00662340)[k * 2]) * dz1
                + self->Positions98[n].x;
            self->Outer8c[v].z = (GP4_ARRAY(float, 0x00662360)[k * 2 + 1] + GP4_ARRAY(float, 0x00662340)[k * 2 + 1]) * dz2
                + (GP4_ARRAY(float, 0x00662360)[k * 2] + GP4_ARRAY(float, 0x00662340)[k * 2]) * ndx
                + self->Positions98[n].z;
        }
    }

    self->CarCount80 = self->CarCount27;
    self->VertexCount81 = (uint8_t)vertices;
    int total = vertices;
    for (int c = 0; c < total; c++)
        self->LinkCounts84[c] = 0;

    for (int i = 0; i < total - 1; i++) {
        for (int j = i + 1; j < total; j++) {
            if (i == j)
                continue;
            char clear = 1;
            int cars = self->CarCount27;
            for (int m = 0; m < cars && clear; m++) {
                const Vec2_004deed0* q = &self->Inner90[m * 4];
                const Vec2_004deed0* p = self->Outer8c;
                if ((uint8_t)gp4::stdcall_<0x004dedf0, int>(p[i].x, p[i].z, p[j].x, p[j].z, q[0].x, q[0].z, q[1].x, q[1].z)
                    || (uint8_t)gp4::stdcall_<0x004dedf0, int>(p[i].x, p[i].z, p[j].x, p[j].z, q[1].x, q[1].z, q[2].x, q[2].z)
                    || (uint8_t)gp4::stdcall_<0x004dedf0, int>(p[i].x, p[i].z, p[j].x, p[j].z, q[2].x, q[2].z, q[3].x, q[3].z)
                    || (uint8_t)gp4::stdcall_<0x004dedf0, int>(p[i].x, p[i].z, p[j].x, p[j].z, q[3].x, q[3].z, q[0].x, q[0].z))
                    clear = 0;
            }
            if (clear) {
                self->Links88[i][self->LinkCounts84[i]] = (uint8_t)j;
                self->LinkCounts84[i]++;
                self->Links88[j][self->LinkCounts84[j]] = (uint8_t)i;
                self->LinkCounts84[j]++;
            }
        }
    }
}
GP4_IMPL(0x004deed0, FUN_004deed0, "thiscall(ptr[0x100]:{0x7c:i32[0..4], 0x84:ptr[0x80]:bytes, 0x88:ptr[0x160]:{0*88/4:ptr[0x60]:bytes}, 0x8c:ptr[0x2c0]:f32, 0x90:ptr[0x2c0]:f32, 0x94:ptr[0xb0]:f32, 0x98:ptr[0xb0]:f32, 0x9c:f32{=0.5,1.0,0.5,11.0}}, i32[0..3], i32[0..21]) -> void; gfields={0x00aa1b54:u8{=0,1}, 0x00aa1b20:i32[0..4], 0x00a539bc:ptr[0x10]:{0:u8{=0,1}}, 0x00a539c0:ptr[0x70]:{0x48:ptr[0xdc0]:f32{=0.0,10.0,20.0,30.0,40.0,50.0,60.0,70.0}}, 0x00aa0820:ptr[0x30]:f32{=0.0,10.0}, 0x00aa1ae8:ptr[0x100]:{0x0*4/0x40:f32{=1.0,2.0,-1.0}, 0x14*4/0x40:f32{=1.0,2.0,-1.0}, 0x20*4/0x40:f32{=0.0,0.5,-1.0}, 0x28*4/0x40:f32{=1.0,2.0,-1.0}, 0x3c*4/0x40:f32{=1.0}},0x00662380*48/4:f32{=0.0,10.0,20.0,30.0,40.0,50.0,60.0,70.0}, 0x00662440*44/4:f32{=0.0,1.0,-1.0,0.5}}; wall=1500; maxinsn=40000000")
