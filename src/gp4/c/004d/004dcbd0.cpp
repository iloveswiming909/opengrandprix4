#include <gp4/gp4.h>

#pragma pack(push, 1)
struct Unknown_004dcbd0 {
    uint8_t Unknown00[0xc];
    int32_t Unknown0c;
    uint8_t Unknown10[0x34];
    uint8_t* Unknown44;
    uint8_t Unknown48[0x14];
    uint8_t Unknown5c;
    uint8_t Unknown5d[3];
    int32_t* Buffer60;
    int32_t Count64;
    int32_t Unknown68;
    void* Pool6c;
};
#pragma pack(pop)

typedef void(__stdcall* OutputDebugString_t)(const char*);

#define DAT_00661e78 GP4_ARRAY(int32_t, 0x00661e78)
#define DAT_00a96a9c GP4_GLOBAL(int32_t, 0x00a96a9c)
#define DAT_00a96aa0 GP4_GLOBAL(int32_t, 0x00a96aa0)
#define DAT_00aa1b56 GP4_GLOBAL(int8_t, 0x00aa1b56)

static __forceinline void Copy4(int32_t* dst, const int32_t* src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

// Walks the replay event buffer up to the given time: finds the earliest event still live per slot,
// then rebuilds the records from there and inserts them into the list at 0x00a94ba4.
// FUNCTION: GP4 0x004dcbd0
void __fastcall FUN_004dcbd0(Unknown_004dcbd0* self, void* /*edx*/, int32_t time) {
    int32_t* obj = 0;
    int32_t stride = 0;
    if (self->Unknown68 == 0 || self->Unknown5c != 0) {
        return;
    }
    int32_t index[51] = {0};
    char live[51] = {0};
    int32_t types[51];
    int32_t pos = 0;
    int32_t* buf = self->Buffer60;
    if (time > buf[1]) {
        while (pos < self->Count64) {
            const int32_t type = buf[pos];
            const uint32_t slot = *(const uint16_t*)((const uint8_t*)&buf[pos] + 0xa);
            switch (type) {
            case 0: case 7: case 8: case 10: case 0xb: case 0xc: case 0xd: case 0xe: case 0xf: case 0x10:
            case 0x11: case 0x24: case 0x26: case 0x2a: case 0x2f: case 0x37: case 0x38: case 0x39:
            case 0x3a:
                live[slot] = 1;
                types[slot] = type;
                index[slot] = pos;
                break;
            case 5: case 6:
                GP4_IAT(OutputDebugString_t, 0x005f0290)("Unexpected event token in replay buffer.\n");
                break;
            case 0x14: case 0x34:
                live[slot] = 0;
                break;
            case 0x15:
                stride = (self->Unknown0c + 1) * 3;
                break;
            case 0x17:
                stride = buf[pos + 4] * 2 + 5;
                break;
            }
            if (type == 0x15 || type == 0x17) {
                pos += stride;
            } else {
                pos += DAT_00661e78[type];
                if (DAT_00aa1b56 > 0 && (type == 3 || type == 1)) {
                    pos++;
                }
            }
            if (pos >= self->Count64) {
                break;
            }
            buf = self->Buffer60;
            if (time <= buf[pos + 1]) {
                break;
            }
        }
    }

    int32_t liveCount = 0;
    int32_t first = -1;
    for (int32_t i = 0; i < 51; i++) {
        if (live[i] != 0) {
            liveCount++;
            if (first == -1) {
                first = i;
            }
        }
    }
    if (liveCount == 0) {
        return;
    }
    pos = index[first];
    if (liveCount > 1) {
        for (int32_t i = first + 1; i < 51; i++) {
            if (live[i] != 0 && index[i] < pos) {
                pos = index[i];
            }
        }
    }
    buf = self->Buffer60;
    int32_t eventTime = buf[pos + 1];
    if (time <= eventTime) {
        return;
    }
    while (pos < self->Count64) {
        const int32_t type = buf[pos];
        const uint32_t word = (uint32_t)buf[pos + 2];
        const uint32_t slot = word >> 16;
        uint8_t skip = 0;
        if (live[slot] != 0) {
            obj = (int32_t*)gp4::thiscall_<0x004e8b00, int>(self->Pool6c);
            if (obj == 0) {
                GP4_IAT(OutputDebugString_t, 0x005f0290)(
                    "Dynamic memory manager full; abandoning reconstruction of replay data.\n");
                gp4::thiscall_<0x004e8ae0, int>(self->Pool6c);
                gp4::cdecl_<0x004dc1d0, void>(0x00a94ba4);
                return;
            }
            obj[4] = eventTime;
            obj[1] = type;
            obj[2] = slot;
            obj[3] = word & 0xffff;
            obj[0] = 0;
        } else {
            skip = 1;
        }
        switch (type) {
        case 0: case 7: case 8: case 10: case 0xb: case 0xc: case 0xd: case 0xe: case 0xf: case 0x10:
        case 0x26: case 0x2a:
            if (!skip) {
                obj[5] = self->Buffer60[pos + 3];
                if (obj[4] < DAT_00a96a9c) {
                    DAT_00a96a9c = obj[4];
                }
            }
            break;
        case 0x2f:
            if (!skip) {
                obj[5] = self->Buffer60[pos + 3];
                if (obj[4] < DAT_00a96a9c) {
                    DAT_00a96a9c = obj[4];
                }
                const int32_t* src = &self->Buffer60[pos + 4];
                for (int32_t k = 0; k < 8; k++) {
                    obj[8 + k] = src[k];
                }
            }
            break;
        case 1:
            if (!skip) {
                obj[5] = self->Buffer60[pos + 3];
                if (DAT_00aa1b56 > 0) {
                    obj[8] = self->Buffer60[pos + 4];
                }
            }
            break;
        case 3: case 4: case 0x12: case 0x14: case 0x1b: case 0x1c: case 0x1d: case 0x1e: case 0x1f:
        case 0x20: case 0x21: case 0x25: case 0x27: case 0x28: case 0x29: case 0x2b: case 0x2c:
        case 0x2d: case 0x2e: case 0x30: case 0x33: case 0x34: case 0x35: case 0x36: case 0x50:
            if (!skip) {
                obj[5] = 0;
                if (DAT_00aa1b56 > 0 && type == 3) {
                    obj[8] = self->Buffer60[pos + 3];
                }
            }
            break;
        case 2:
            if (!skip) {
                const int32_t* src = &self->Buffer60[pos + 4];
                const uint32_t off = slot * 0x88;
                int32_t* dst = (int32_t*)(self->Unknown44 + off + 0x74);
                dst[0] = src[0];
                dst[1] = src[1];
                dst[2] = src[2];
                uint8_t* rec = self->Unknown44 + off;
                *(int32_t*)(rec + 0x80) = *(int32_t*)(rec + 0x78);
                *(int32_t*)(self->Unknown44 + off + 0x78) = 0;
                *(int32_t*)(self->Unknown44 + off + 0x84) = eventTime;
                obj[5] = self->Buffer60[pos + 3];
                obj[6] = self->Buffer60[7];
            }
            break;
        case 0x11: case 0x24: case 0x37: case 0x38: case 0x39: case 0x3a:
            if (!skip) {
                obj[5] = self->Buffer60[pos + 3];
                Copy4(obj + 8, &self->Buffer60[pos + 4]);
            }
            break;
        case 0x23:
            if (!skip) {
                obj[5] = 0;
                Copy4(obj + 8, &self->Buffer60[pos + 3]);
            }
            break;
        case 0x13: case 0x22: case 0x31:
            if (!skip) {
                obj[5] = 0;
                Copy4(obj + 12, &self->Buffer60[pos + 3]);
            }
            break;
        case 0x15:
            stride = (self->Unknown0c + 1) * 3;
            if (!skip) {
                obj[4] = eventTime;
                obj[5] = (int32_t)&self->Buffer60[pos + 3];
            }
            break;
        case 0x17:
            stride = self->Buffer60[pos + 4] * 2 + 5;
            if (!skip) {
                obj[4] = eventTime;
                obj[5] = self->Buffer60[pos + 3];
                obj[6] = (int32_t)&self->Buffer60[pos + 4];
            }
            break;
        case 0x18: case 0x19: case 0x1a: case 0x32: case 0x47: case 0x48:
            if (!skip) {
                obj[5] = self->Buffer60[pos + 3];
            }
            break;
        case 0x3b: case 0x3c: case 0x3d: case 0x3e: case 0x3f: case 0x40: case 0x41: case 0x42:
        case 0x43: case 0x44: case 0x45: case 0x46: case 0x49: case 0x4a: case 0x4b: case 0x4c:
        case 0x4d: case 0x4e: case 0x4f:
            if (!skip) {
                obj[5] = 0;
            }
            break;
        default:
            GP4_IAT(OutputDebugString_t, 0x005f0290)("Unexpected event token in replay buffer.\n");
            return;
        }
        if (obj[4] > DAT_00a96aa0) {
            DAT_00a96aa0 = obj[4];
        }
        if (type == 0x15 || type == 0x17) {
            if (!skip) {
                gp4::cdecl_<0x004dc290, int>(0x00a94ba4, obj);
            }
            pos += stride;
        } else {
            if (!skip) {
                gp4::cdecl_<0x004dc200, void>(0x00a94ba4, obj);
            }
            pos += DAT_00661e78[type];
            if (DAT_00aa1b56 > 0 && (type == 3 || type == 1)) {
                pos++;
            }
        }
        if (pos >= self->Count64) {
            return;
        }
        buf = self->Buffer60;
        eventTime = buf[pos + 1];
        if (time <= eventTime) {
            return;
        }
    }
}
GP4_IMPL(0x004dcbd0, FUN_004dcbd0,
         "thiscall(ptr[0x80]:{0xc:u32{=2,5}, 0x44:ptr[0x300]:bytes, 0x5c:u8{=0,0,0,0,0,0,1}, "
         "0x60:ptr[0x300]:{"
         "0*16/36:u32{=0,1,2,3,0x11,0x13,0x15,0x17,0x18,0x23,0x2f,0x3b,0x14,0x34,5,0x26,0x24,0x50,0,0,0x17,0x15,2,1,3,9}, "
         "4*16/36:i32[0..12], "
         "8*16/36:u32{=0,0x10000,0x20000,0x30001,0,0x10002}, "
         "12*16/36:i32[0..3], 16*16/36:u32{=2}, 20*16/36:i32[0..3], 24*16/36:i32[0..3], 28*16/36:i32[0..3], "
         "32*16/36:u32{=0,1,2}}, "
         "0x64:i32[-1..108], 0x68:u32{=0,1,1,1,1,1}, "
         "0x6c:ptr[0x20]:{0:u32[0..8],4:i32{=0x40}, 0xc:ptr[0x20]:u8{0,0,0,0,0,0,0,1}, 0x10:ptr[0x200]:bytes}}, "
         "i32[0..16]) -> void; "
         "gfields={0x00661e78*94/4:u32{=9}, 0x00661e7c:u32{=8}, 0x00661e84:u32{=8}, "
         "0x006a1e78:u32{=9}, 0x006a1e80:u32{=9}, 0x006e1e78:u32{=9}, 0x00721e7c:u32{=9}, "
         "0x00a94ba4:u32{=0}, 0x00a94ba8:u32{=0}, 0x00a94bac:u32{=0}, "
         "0x00a96a9c:i32[-2..12], 0x00a96aa0:i32[-2..12], 0x00aa1b56:u8{=1,1,1,2,0,0xff}}")
