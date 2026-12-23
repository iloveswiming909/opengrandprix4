#include <gp4/gp4.h>
#include <gp4/x87.h>

struct Vtbl_4d7290_Obj {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0c();
};

#pragma pack(push, 1)
struct Unknown_4d7290 {
    uint8_t Unknown00[0x208];
    Vtbl_4d7290_Obj* Ptr208;
    Vtbl_4d7290_Obj* Ptr20c[6];
    uint8_t Unknown224[0x34];
    uint8_t* Records258;
    uint8_t Unknown25c[0xd];
    uint8_t Flag269;
    uint8_t Flag26a;
    uint8_t Flag26b;
};
struct Locals_4d7290 {
    int8_t Unmatched[6];
    uint8_t Pad[2];
    uint8_t Current[6];
};
#pragma pack(pop)

#define DAT_00a71878 GP4_GLOBAL(uint32_t, 0x00a71878)
#define DAT_00a71878_b GP4_GLOBAL(uint8_t, 0x00a71878)

// FUNCTION: GP4 0x004d7290
void __fastcall FUN_004d7290(Unknown_4d7290* self, void* /*edx*/) {
    gp4::cdecl_<0x005ae990, void>();
    uint8_t* p = self->Records258;
    if (p == 0) {
        return;
    }
    const uint32_t view = DAT_00a71878 & 0xff;
    const uint8_t next = p[0x86];
    const uint8_t car = p[view + 0x74];
    int8_t place = (int8_t)p[view + 0x76];
    DAT_00a71878_b = next;

    if (self->Flag26a != 0) {
        if (self->Ptr208 != 0) {
            gp4::thiscall_<0x004ccd10, void>(self->Ptr208, (int)car);
            self->Ptr208->Slot0c();
        }
    } else if (self->Ptr208 != 0) {
        gp4::thiscall_<0x004ccd30, void>(self->Ptr208);
    }

    if (self->Flag26b == 0) {
        for (int i = 0; i < 6; ++i) {
            if (self->Ptr20c[i] != 0) {
                gp4::thiscall_<0x004ccd30, void>(self->Ptr20c[i]);
            }
        }
        return;
    }

    uint8_t* rec = self->Records258;
    if (*(int32_t*)(rec + 0x54) == 0) {
        return;
    }
    uint8_t* list = rec + 0x5c;
    DAT_00a71878_b = 0;

    int8_t order[6];
    order[0] = -1;
    order[1] = -1;
    order[2] = -1;
    order[3] = -1;
    order[4] = -1;
    order[5] = -1;

    uint8_t* r = self->Records258;
    const int8_t ahead = (int8_t)r[0x78];
    const int8_t behind = (int8_t)r[0x7a];
    if (*(int32_t*)(r + 0x14) == 0x80) {
        float dist[22];
        uint32_t index = DAT_00a71878;
        for (int i = 0; i < 22; ++i) {
            uint8_t* q = self->Records258;
            const uint32_t v = index & 0xff;
            if (i == (int8_t)q[v + 0x74]) {
                dist[i] = 100000000.0f;
            } else {
                uint8_t* other = q + i * 0xc0;
                const gp4::x87::Ext dx = gp4::x87::ext_f32(*(float*)(other + 0xbc)) - gp4::x87::ext_f32(*(float*)(q + 0x1c + v * 4));
                const gp4::x87::Ext dy = gp4::x87::ext_f32(*(float*)(other + 0xc0)) - gp4::x87::ext_f32(*(float*)(q + 0x24 + v * 4));
                const gp4::x87::Ext dz = gp4::x87::ext_f32(*(float*)(other + 0xc4)) - gp4::x87::ext_f32(*(float*)(q + 0x2c + v * 4));
                dist[i] = -1.0f;
                dist[i] = (float)gp4::cdecl_<0x005a7a30, double>(gp4::x87::narrow_f32(dz * dz + dy * dy + dx * dx));
                index = DAT_00a71878;
            }
        }
        place = (int8_t)self->Records258[(index & 0xff) + 0x74];
        for (int n = 0; n < 6; ++n) {
            float nearest = dist[0];
            int8_t best = 0;
            for (int8_t k = 1; k < 22; ++k) {
                if (k != place && dist[k] < nearest) {
                    nearest = dist[k];
                    best = k;
                }
            }
            if (best != -1) {
                order[n] = best;
                dist[best] = 100000000.0f;
            }
        }
    } else {
        int front = 3;
        int back = 3;
        if (ahead < 3) {
            front = ahead;
            const int limit = 6 - front;
            if (behind >= limit) {
                back = limit;
            }
            if (back > behind) {
                back = behind;
            }
        } else if (behind < 3) {
            back = behind;
            const int limit = 6 - back;
            if (ahead >= limit) {
                front = limit;
            }
            if (front > ahead) {
                front = ahead;
            }
        }
        int count = 0;
        if (front >= 1) {
            const uint8_t* src = list + place - 1;
            for (int j = 0; j < front; ++j) {
                order[j] = (int8_t)*src--;
            }
            count = front;
        }
        if (back >= 1) {
            const uint8_t* src = list + place + 1;
            for (int j = 0; j < back; ++j) {
                order[count + j] = (int8_t)src[j];
            }
        }
    }

    Vtbl_4d7290_Obj** objects = self->Ptr20c;
    Locals_4d7290 local;
    for (int i = 0; i < 6; ++i) {
        if (objects[i] != 0) {
            local.Current[i] = gp4::thiscall_<0x004ccd20, uint8_t>(objects[i]);
        }
    }

    int8_t missing[6];
    local.Unmatched[0] = -1;
    local.Unmatched[1] = -1;
    local.Unmatched[2] = -1;
    local.Unmatched[3] = -1;
    local.Unmatched[4] = -1;
    local.Unmatched[5] = -1;
    int8_t unmatchedCount = 0;
    missing[0] = -1;
    missing[1] = -1;
    missing[2] = -1;
    missing[3] = -1;
    missing[4] = -1;
    missing[5] = -1;
    int8_t missingCount = 0;
    for (int8_t j = 0; j < 6; ++j) {
        const uint8_t current = local.Current[j];
        int k = 0;
        while (k < 6 && (uint8_t)order[k] != current) {
            ++k;
        }
        if (k == 6) {
            local.Unmatched[unmatchedCount++] = j;
        }
        const uint8_t wanted = (uint8_t)order[j];
        k = 0;
        while (k < 6 && local.Current[k] != wanted) {
            ++k;
        }
        if (k == 6) {
            missing[missingCount++] = j;
        }
    }
    for (int k = 0; k < missingCount; ++k) {
        const uint8_t value = (uint8_t)order[missing[k]];
        if (unmatchedCount == 0) {
            local.Current[k] = value;
        } else {
            local.Current[local.Unmatched[k]] = value;
        }
    }

    if (self->Flag269 != 0) {
        for (int i = 0; i < 6; ++i) {
            if (objects[i] != 0) {
                gp4::thiscall_<0x004ccd10, void>(objects[i], (int)local.Current[i]);
                gp4::thiscall_<0x004d4dc0, int>(objects[i], -1);
                objects[i]->Slot0c();
            }
        }
    } else {
        for (int i = 0; i < 6; ++i) {
            if (objects[i] != 0) {
                gp4::thiscall_<0x004ccd30, void>(objects[i]);
            }
        }
    }
}
GP4_IMPL(0x004d7290, FUN_004d7290, "thiscall(ptr[0x270]:{0x208:nptr[0xa0]:{0:ptr[0x20]:{0xc:u32{=0x005cb680}}, 0x54:ptr[0x20]:{0:u32{=0x005f9c4c}, 4:u16{=0}}, 0x64:u8{=0}, 0x65:u8{=0}, 0x66:u8{=0,1,255}, 0x94:u8{=0,1,2,3,4,5,255}}, 0x20c*6/4:ptr[0xa0]:{0:ptr[0x20]:{0xc:u32{=0x005cb680}}, 0x54:ptr[0x20]:{0:u32{=0x005f9c4c}, 4:u16{=0}}, 0x64:u8{=0}, 0x65:u8{=0}, 0x66:u8{=0,1,255}, 0x94:u8{=0,1,2,3,4,5,6,7,255}}, 0x258:nptr[0x1180]:{0x14:u32{=0x80,0}, 0x1c*6/4:f32{=0.0,1.0,2.5,-3.0}, 0x54:u32{=0,1,1,1}, 0x5c*24:u8{=0,1,2,3,4,5,6,7,255}, 0x74*2:u8{=0,1,5,21}, 0x76*2:u8{=3,4,7,18}, 0x78:u8{=0,1,2,3,4,6,255}, 0x7a:u8{=0,1,2,3,4,6,255}, 0x86:u8{=0,1}, 0xbc*22/192:f32{=0.0,1.0,2.0,5.5,-7.25,100.0}, 0xc0*22/192:f32{=0.0,1.0,2.0,5.5,-7.25,100.0}, 0xc4*22/192:f32{=0.0,1.0,2.0,5.5,-7.25,100.0}}, 0x269:u8{=0,1}, 0x26a:u8{=0,1}, 0x26b:u8{=0,1,1,1}}) -> void; gfields={0x00a71878:u32{=0,1,0x100,0x101}}")
