#include <gp4/gp4.h>
#include <gp4/x87.h>

#pragma pack(push, 1)
// One entry of the option tables (0x0066a6b0, 0x0066b028, ...): the setting id, the game variable it mirrors and
// how that variable is stored (Kind: 0/6 none, 1/4 int, 2 float, 3 string, 5 byte, 0xb byte, 0xc word, 0xd 22 bytes).
struct Unknown_00503f70_Binding {
    uint32_t Id;
    uint8_t* Value;
    uint32_t Kind;
};
#pragma pack(pop)

// The callees are thin wrappers over the settings object 0x00b2dd0c; their leftover ecx/edx reach our callers.
static __declspec(noinline) void SetBool(gp4::Regs& c, uint32_t id, uint32_t value) {
    const uint32_t a[2] = {id, value};
    gp4::call_regs_cdecl(0x005b4af0, c, a);
}
static __declspec(noinline) void SetFloat(gp4::Regs& c, uint32_t id, uint32_t bits) {
    const uint32_t a[2] = {id, bits};
    gp4::call_regs_cdecl(0x005b4b10, c, a);
}
static __declspec(noinline) void SetInt(gp4::Regs& c, uint32_t id, uint32_t value) {
    const uint32_t a[2] = {id, value};
    gp4::call_regs_cdecl(0x005b4b30, c, a);
}
static __declspec(noinline) void SetString(gp4::Regs& c, uint32_t id, uint32_t text) {
    const uint32_t a[2] = {id, text};
    gp4::call_regs_cdecl(0x005b4b50, c, a);
}
static __declspec(noinline) uint32_t QueryType(gp4::Regs& c, uint32_t id) {
    const uint32_t a[1] = {id};
    gp4::call_regs_cdecl(0x005b4d60, c, a);
    return c.eax;
}
static uint32_t FloatBits(float f) { return *reinterpret_cast<uint32_t*>(&f); }
static uint32_t LowByte(uint32_t dword, uint32_t byte) { return (dword & 0xffffff00u) | (byte & 0xffu); }

// Pushes the game variable of one option-table entry into the settings object, converted by the entry's kind and
// the setting's type. Returns 0 for kinds 0 and 6, else 1.
// FUNCTION: GP4 0x00503f70
void __cdecl Options_DescribeEntry(gp4::Regs* r, Unknown_00503f70_Binding* binding) {
    const uint32_t edxIn = r->edx;
    if (reinterpret_cast<uint32_t>(binding) == 0xffffffffu) {
        r->eax = 1;
        return;
    }
    uint8_t* value = binding->Value;
    const uint32_t addr = reinterpret_cast<uint32_t>(value);
    gp4::Regs c = *r;
    c.ecx = addr;
    if (value == nullptr) {
        r->eax = 1;
        r->ecx = 0;
        return;
    }
    const uint32_t id = binding->Id;
    uint32_t slot = reinterpret_cast<uint32_t>(binding);   // the argument slot doubles as a bool temporary
    uint32_t result = 1;
    switch (binding->Kind) {
    case 0:
    case 6:
        result = 0;
        break;
    case 1:
    case 4: {
        c.edx = id;
        const uint32_t type = QueryType(c, id);
        if (type == 1 || type == 4) {
            int32_t v = *reinterpret_cast<int32_t*>(value);
            if (addr == 0x007ad898) {
                const int32_t remap[6] = {1, 0, 2, 3, 6, 4};
                v = remap[v];
            }
            SetInt(c, id, (uint32_t)v);
        } else if (type == 2) {
            c.edx = id;
            SetFloat(c, id, FloatBits((float)*reinterpret_cast<int32_t*>(value)));
        } else if (type == 5) {
            const uint32_t bits = *reinterpret_cast<uint32_t*>(value);
            slot = LowByte(slot, bits != 0);
            if (addr == 0x007ab540) {
                if (id != 0x5b) {
                    const uint32_t flag =
                        (GP4_GLOBAL(uint32_t, 0x007ab540) == 0xff && GP4_GLOBAL(uint8_t, 0x007ad8af) != 0) ? 1u : 0u;
                    c.edx = flag;
                    SetBool(c, 0x5b, flag);
                    slot = LowByte(slot, flag);
                }
                if (id - 0x53 <= 7) {
                    slot = LowByte(slot, (bits >> (id - 0x53)) & 1);
                }
                c.edx = slot;
                SetBool(c, id, slot);
                c.edx = slot;
                SetBool(c, id, slot);
            } else {
                if (addr == 0x007ad7f8 || addr == 0x007ad800) {
                    switch (id) {
                    case 0x5d: case 0xd5: slot = LowByte(slot, (bits >> 6) & 1); break;
                    case 0x5e: case 0x5f: case 0x60: case 0xd6: case 0xd8: case 0xd9: slot = LowByte(slot, 0); break;
                    case 0x61: case 0xd7: slot = LowByte(slot, (bits >> 4) & 1); break;
                    case 0x63: case 0xdc: slot = LowByte(slot, (bits >> 1) & 1); break;
                    case 0xda: case 0xdb: slot = LowByte(slot, (bits >> 2) & 1); break;
                    default: break;
                    }
                }
                c.edx = slot;
                SetBool(c, id, slot);
            }
        }
        break;
    }
    case 2: {
        const float copy = gp4::x87::narrow_f32(gp4::x87::ext_f32(*reinterpret_cast<float*>(value)));
        c.edx = edxIn;
        SetFloat(c, id, FloatBits(copy));
        break;
    }
    case 3:
        SetString(c, id, addr);
        break;
    case 5:
        c.edx = LowByte(edxIn, *value);
        SetBool(c, id, c.edx);
        if (addr == 0x007ad8af) {
            const uint32_t flag =
                (GP4_GLOBAL(uint32_t, 0x007ab540) == 0xff && GP4_GLOBAL(uint8_t, 0x007ad8af) != 0) ? 1u : 0u;
            slot = LowByte(slot, flag);
            SetBool(c, 0x5b, slot);
        }
        break;
    case 0xb: {
        const uint32_t type = QueryType(c, id);
        if (type == 1 || type == 4) {
            int32_t v = *value;
            if (id == 0x8c) {
                v = *reinterpret_cast<int8_t*>(value);
            }
            if (id == 0x4a || id == 0x73) {
                v = (v == 0) ? 1 : 0;
            }
            c.edx = addr;
            if (addr == 0x007ad8b4) {
                if (v == -1) {
                    v = 1;
                }
            } else if (addr == 0x007ab1a0) {
                v = (v == 0) ? 1 : 0;
                c.edx = (uint32_t)v;
            }
            SetInt(c, id, (uint32_t)v);
        } else if (type == 2) {
            c.edx = addr;
            SetFloat(c, id, FloatBits((float)(int32_t)*value));
        } else if (type == 5) {
            const uint8_t byte = *value;
            c.edx = LowByte(c.edx, byte != 0);
            slot = LowByte(slot, byte != 0);
            const uint8_t* lo = GP4_GLOBAL(uint8_t*, 0x0066a668);
            const uint8_t* hi = GP4_GLOBAL(uint8_t*, 0x00abc0f8);
            if (value >= lo && value < hi) {
                slot = LowByte(slot, byte >> 7);
            } else if (addr == 0x0081d22a) {
                if (id == 0xfb) {
                    slot = LowByte(slot, byte == 0);
                }
            } else if (addr == 0x0081d616) {
                if (id == 0x52) {
                    slot = LowByte(slot, byte & 1);
                } else if (id == 0x17d) {
                    slot = LowByte(slot, (byte >> 1) & 1);
                }
            } else if (addr == 0x007ab0f1) {
                if (GP4_GLOBAL(uint8_t, 0x00abc0fd) != 0) {
                    const uint8_t current = GP4_GLOBAL(uint8_t, 0x007ab0f1);
                    slot = LowByte(slot, current != 0);
                    GP4_GLOBAL(uint8_t, 0x0081d697) = current;
                } else {
                    const uint32_t saved = GP4_GLOBAL(uint8_t, 0x0081d697) != 0;
                    c.edx = LowByte(c.edx, saved);
                    slot = LowByte(slot, saved);
                }
            }
            SetBool(c, id, slot);
        }
        break;
    }
    case 0xc: {
        const uint32_t v = *reinterpret_cast<uint16_t*>(value);
        if (addr == 0x007ad89e) {
            c.edx = 4 - v;
            SetInt(c, id, 4 - v);
        } else if (addr == 0x007ad892) {
            const uint32_t bits = GP4_GLOBAL(uint32_t, 0x00827fd8);
            uint32_t bit = 0;
            switch (id) {
            case 0x34: bit = bits & 1; break;
            case 0x35: bit = (bits >> 1) & 1; break;
            case 0x36: bit = (bits >> 2) & 1; break;
            case 0x37: bit = (bits >> 3) & 1; break;
            case 0x38: bit = (bits >> 8) & 1; break;
            case 0x39: bit = (bits >> 9) & 1; break;
            case 0x3a: bit = (bits >> 4) & 1; break;
            case 0x3b: bit = (bits >> 5) & 1; break;
            case 0x26d: bit = (bits >> 6) & 1; break;
            default: bit = 0; break;
            }
            c.edx = edxIn;
            SetBool(c, id, LowByte(slot, bit));
        } else if (addr == 0x007ad8ac) {
            c.edx = LowByte(edxIn, v != 0);
            SetBool(c, id, c.edx);
        } else {
            c.edx = edxIn;
            SetInt(c, id, v);
        }
        break;
    }
    case 0xd: {
        uint32_t v = 0;
        c.edx = edxIn;
        if (id == 0x18d) {
            for (int i = 0; i < 0x16; i++) {
                if ((value[i] & 0xc0) == 0x80) {
                    v++;
                }
            }
            c.edx = LowByte(edxIn, value[0x15] & 0xc0);
        } else if (id == 1 || id == 0x19c) {
            uint32_t count = 0;
            for (int i = 0; i < 0x16; i++) {
                if (static_cast<int8_t>(value[i]) < 0) {
                    count++;
                    v = (uint32_t)i;
                }
            }
            if (count == 0 || count > 1) {
                v = 0x16;
            }
            c.edx = count;
        }
        SetInt(c, id, v);
        break;
    }
    default:
        break;
    }
    r->eax = result;
    r->ecx = c.ecx;
    r->edx = c.edx;
}
// Spec: a settings object (vtable 0x005fa5b8) in the slot of every id the table below uses; other slots stay null.
#define SETTING_OBJ \
    "ptr[0x60]:{0:u32{=0x005fa5b8}, 4:u32{=1,4,5,5,2}, 8:i32[0..7], 0x18:i32[0..8], 0x20:i32[-1..4], " \
    "0x24:ptr[0x40]:bytes, 0x28:ptr[0x20]:u32{=0,1,2,3,4,5,6,7}}"
GP4_IMPL(0x00503f70, Options_DescribeEntry, "regs(ecx:u32, edx:u32, arg0:ptr[0x20]:{0:u32{=1,0x34,0x35,0x36,0x37,0x38,0x39,0x3a,0x3b,0x26d,0x26e,0x4a,0x73,0x52,0x52,0x17d,0x17d,0xfb,0xfb,0x8c,0x8c,0x53,0x54,0x55,0x56,0x57,0x58,0x59,0x5a,0x5b,0x5b,0x5d,0x5e,0x61,0x62,0x63,0xda,0x18d,0x19c,0x5d,0x5e,0x61,0x63,0xda,0x5a,0x57}, 4:u32{=0x007ad898,0x007ab540,0x007ab540,0x007ab540,0x007ad7f8,0x007ad800,0x007ad8af,0x007ad7f8,0x007ad800,0x007ad8af,0x007ad7f8,0x007ad800,0x0081d22a,0x0081d22a,0x0081d22a,0x0081d616,0x0081d616,0x0081d616,0x007ab0f1,0x007ab0f1,0x007ab0f1,0x007ad89e,0x007ad892,0x007ad892,0x007ad892,0x007ad8ac,0x007ad8b4,0x007ad8b4,0x007ab1a0,0x007ab1a0,0x007ab600,0x007ab600,0}, 8:u32{=0,6,7,2,3,5,5,5,0xd,0xd,0xc,0xc,0xc,1,4,1,4,1,0xb,0xb,0xb,0xb,0xb,0xb,0xe}}) -> (eax, ecx, edx); pop=4; cases=6000; wall=3600; gfields={0x007ab600*8/4:u32{=0,1,0xffffffff,0x80,0x41,0x3f800000,0x40000000,0x8080c0c0}, 0x007ad898:u32{=0,1,2,3,4,5}, 0x007ab540:u32{=0,0xff,0xff,0x41}, 0x007ad7f8:u32{=0,0x55,0xaa,0xff}, 0x007ad800:u32{=0,0x55,0xaa,0xff}, 0x007ad8ac:u16{=0,1}, 0x007ad8af:u8{=0,1}, 0x007ad8b4:u32{=0,0xff,1}, 0x007ab1a0:u8{=0,1}, 0x0081d22a:u8{=0,1,2,3,0x80}, 0x0081d616:u8{=0,1,2,3,0x80}, 0x007ab0f1:u8{=0,1,0x80}, 0x0081d697:u8{=0,1}, 0x00abc0fd:u8{=0,1}, 0x007ad89e:u16{=0,1,2,3,4}, 0x007ad892:u16{=0,1,2,3,4}, 0x00827fd8:u32{=0,0x155,0x2aa,0x3ff}, 0x0066a668:u32{=0x007ab000,0x00900000,0x00900000}, 0x00abc0f8:u32{=0x007ab700,0x007ab500}, 0x00b2dd0c:nptr[0x100]:bytes, 0x00b471c4:ptr[0x9d0]:{"
         "0x14:" SETTING_OBJ ", 0xe0*8/4:" SETTING_OBJ ", 0x138:" SETTING_OBJ ", 0x158*10/4:" SETTING_OBJ
         ", 0x184:" SETTING_OBJ ", 0x188:" SETTING_OBJ ", 0x194:" SETTING_OBJ ", 0x198:" SETTING_OBJ ", 0x19c:" SETTING_OBJ
         ", 0x1dc:" SETTING_OBJ ", 0x240:" SETTING_OBJ ", 0x378:" SETTING_OBJ ", 0x3fc:" SETTING_OBJ ", 0x604:" SETTING_OBJ
         ", 0x644:" SETTING_OBJ ", 0x680:" SETTING_OBJ ", 0x9c4:" SETTING_OBJ ", 0x9c8:" SETTING_OBJ "}}")
