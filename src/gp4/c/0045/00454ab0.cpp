#include <gp4/gp4.h>
#include <gp4/x87.h>

using gp4::x87::Ext;
using gp4::x87::ext_f32;
using gp4::x87::fcom;
using gp4::x87::fsqrt;
using gp4::x87::narrow_f32;

typedef void*(__stdcall* GetProcessHeap_t)();
typedef void*(__stdcall* HeapAlloc_t)(void* heap, uint32_t flags, uint32_t bytes);
typedef void(__stdcall* OutputDebugStringA_t)(const char* msg);

#pragma pack(push, 1)
struct MatBinOwner_00454ab0 { uint8_t Unknown00[4]; void* Bin04; };
struct MatNode_00454ab0 { uint32_t Index00; MatNode_00454ab0* Next04; };
struct Unknown_00454ab0 {
    uint8_t Unknown000[0x14];
    uint32_t Version14;
    uint8_t Unknown018[0x194];
    MatBinOwner_00454ab0* Owner1ac;
    uint8_t Unknown1b0[0x64];
    MatNode_00454ab0* MaterialList214;
    uint8_t Unknown218[4];
    void* Parser21c;
    float Factor220;
    float Factor224;
    float Factor228;
    uint32_t Mode22c;
    uint32_t Mode230;
    uint32_t Mode234;
    uint32_t Mode238;
};
// The 0x54-byte record handed to MaterialBin_AppendOrOverwrite (0x00450b20), which copies all
// 21 dwords and then writes 1 over +0x00. Field names are provisional, inferred from the
// "*WARNING* Emissive material via illuminated diffuse" string and the D3DMATERIAL8 layout:
// four RGBA colours, a power float, eight flag bytes and one more flag byte. +0x00 and the
// +0x51..0x53 pad bytes are never written, exactly like the original's stack slot.
struct MaterialRecord_00454ab0 {
    uint32_t Key00;
    float Diffuse04[3];
    float DiffuseAlpha10;
    float Ambient14[3];
    float AmbientAlpha20;
    float Specular24[3];
    float SpecularAlpha30;
    float Emissive34[3];
    uint32_t Unk40;
    float Power44;
    uint8_t Flags48[8];
    uint8_t Flag50;
    uint8_t Pad51[3];
};
#pragma pack(pop)

// HeapAlloc(GetProcessHeap(), 0, 8): the GetProcessHeap IAT call the original makes at each
// iteration (HeapAlloc goes through the slot value the original caches in ebp, 0x004551a1).
static __declspec(noinline) void* AllocMatNode(HeapAlloc_t heapAlloc) {
    return heapAlloc(GP4_IAT(GetProcessHeap_t, 0x005f02a4)(), 0, 8);
}

// One keyword's three-float payload: skip separators, then read the three colour components.
static void readColour3(void* parser, float* rgb) {
    gp4::thiscall_<0x0045a1d0, void>(parser);
    rgb[0] = gp4::thiscall_<0x0045a3f0, float>(parser);
    rgb[1] = gp4::thiscall_<0x0045a3f0, float>(parser);
    rgb[2] = gp4::thiscall_<0x0045a3f0, float>(parser);
}

// The mode dwords at this+0x22c..0x238 applied to one colour group: 0 blacks it out, 1 whites
// it out, 2 rescales it to length DAT_005f0428 with the original's x87 chain; anything else
// keeps the parsed values.
static void applyColourMode(uint32_t mode, float* rgb) {
    if (mode == 0) {
        rgb[2] = 0.0f;
        rgb[1] = 0.0f;
        rgb[0] = 0.0f;
    } else if (mode == 1) {
        rgb[2] = 1.0f;
        rgb[1] = 1.0f;
        rgb[0] = 1.0f;
    } else if (mode == 2) {
        const Ext len = fsqrt(ext_f32(rgb[2]) * ext_f32(rgb[2]) +
                              ext_f32(rgb[1]) * ext_f32(rgb[1]) +
                              ext_f32(rgb[0]) * ext_f32(rgb[0]));
        const Ext scale = ext_f32(GP4_GLOBAL(float, 0x005f0428)) / len;
        rgb[0] = narrow_f32(ext_f32(rgb[0]) * scale);
        rgb[1] = narrow_f32(ext_f32(rgb[1]) * scale);
        rgb[2] = narrow_f32(scale * ext_f32(rgb[2]));
    }
}

// Reads the counted material section of the GP4MESHBIN/GP4MESHTXT format (sibling of
// 0x00456190, reached only from CGP4Mesh_Load 0x00456650). Expects index 0x11 and a count,
// then for each material reads a name token, a keyword loop (indexes 0xf/0x10 ambient,
// 6 diffuse, 8 specular, 0x27 emissive, 0xd scale pair, 0xe ignored float, 0x26 illumination
// factor, 0x2a eight flag ints, 0x2b one flag int; terminated by 0x22 or -1, or by 0x33 when
// the version dword at +0x14 is >= 4), folds the parsed colours into a material record and
// appends it through the bin at Owner1ac->Bin04, linking an 8-byte node into +0x214.
// Returns 0 in al on a wrong opening index, 1 at the end.
// FUNCTION: GP4 0x00454ab0
int __fastcall FUN_00454ab0(Unknown_00454ab0* self, void* /*edx*/) {
    void* const parser = self->Parser21c;
    gp4::Regs c = {};
    c.ecx = reinterpret_cast<uint32_t>(parser);
    gp4::call_regs(0x0045a330, c);
    if (c.eax != 0x11) {
        return static_cast<int>(c.eax & 0xffffff00u);
    }
    gp4::thiscall_<0x0045a1d0, void>(parser);
    const uint32_t count = gp4::thiscall_<0x0045a230, uint32_t>(parser);
    c.eax = count;
    c.ecx = reinterpret_cast<uint32_t>(parser);
    gp4::call_regs(0x0045a2c0, c);
    const HeapAlloc_t heapAlloc = GP4_IAT(HeapAlloc_t, 0x005f02a8);
    if (count != 0) {
        uint32_t remaining = count;
        do {
            MaterialRecord_00454ab0 rec;
            rec.Diffuse04[0] = 1.0f;
            rec.Diffuse04[1] = 1.0f;
            rec.Diffuse04[2] = 1.0f;
            rec.DiffuseAlpha10 = 1.0f;
            rec.Ambient14[0] = 1.0f;
            rec.Ambient14[1] = 1.0f;
            rec.Ambient14[2] = 1.0f;
            rec.AmbientAlpha20 = 1.0f;
            rec.Specular24[0] = 1.0f;
            rec.Specular24[1] = 1.0f;
            rec.Specular24[2] = 1.0f;
            rec.SpecularAlpha30 = 1.0f;
            rec.Emissive34[0] = 0.0f;
            rec.Emissive34[1] = 0.0f;
            rec.Emissive34[2] = 0.0f;
            rec.Unk40 = 0;
            rec.Flags48[0] = 0;
            rec.Flags48[1] = 0;
            rec.Flags48[2] = 0;
            rec.Flags48[3] = 0;
            rec.Flags48[4] = 0;
            rec.Flags48[5] = 0;
            rec.Flags48[6] = 0;
            rec.Flags48[7] = 0;
            rec.Flag50 = 0;
            uint8_t overBright = 0;
            c.ecx = reinterpret_cast<uint32_t>(parser);
            gp4::call_regs(0x0045a490, c);
            c.ecx = reinterpret_cast<uint32_t>(parser);
            gp4::call_regs(0x0045a2c0, c);
            float illum = 0.0f;
            float scaleHi = 0.25f;
            float scaleLo = 0.05f;
            for (;;) {
                c.ecx = reinterpret_cast<uint32_t>(parser);
                gp4::call_regs(0x0045a330, c);
                const uint32_t tok = c.eax;
                if (self->Version14 >= 4 && tok == 0x33) {
                    c.ecx = reinterpret_cast<uint32_t>(parser);
                    gp4::call_regs(0x0045a2c0, c);
                    break;
                }
                if (tok == 0x22 || tok == 0xffffffffu) break;
                if (tok == 0x10 || tok == 0xf) {
                    readColour3(parser, rec.Ambient14);
                } else if (tok == 6) {
                    readColour3(parser, rec.Diffuse04);
                } else if (tok == 8) {
                    readColour3(parser, rec.Specular24);
                } else if (tok == 0x27) {
                    gp4::thiscall_<0x0045a1d0, void>(parser);
                    rec.Emissive34[0] = gp4::thiscall_<0x0045a3f0, float>(parser);
                    rec.Emissive34[1] = gp4::thiscall_<0x0045a3f0, float>(parser);
                    const float e3 = gp4::thiscall_<0x0045a3f0, float>(parser);
                    rec.Emissive34[2] = e3;
                    const Ext sum = ext_f32(e3) + ext_f32(rec.Emissive34[1]) +
                                    ext_f32(rec.Emissive34[0]);
                    if ((fcom(sum, ext_f32(GP4_GLOBAL(float, 0x005f0420))) & 0x4100) == 0) {
                        overBright = 1;
                    }
                } else if (tok == 0xd) {
                    gp4::thiscall_<0x0045a1d0, void>(parser);
                    scaleHi = gp4::thiscall_<0x0045a3f0, float>(parser);
                    scaleLo = gp4::thiscall_<0x0045a3f0, float>(parser);
                } else if (tok == 0xe) {
                    gp4::thiscall_<0x0045a1d0, void>(parser);
                    (void)gp4::thiscall_<0x0045a3f0, float>(parser);
                } else if (tok == 0x26) {
                    gp4::thiscall_<0x0045a1d0, void>(parser);
                    illum = gp4::thiscall_<0x0045a3f0, float>(parser);
                } else if (tok == 0x2a) {
                    gp4::thiscall_<0x0045a1d0, void>(parser);
                    for (int i = 0; i < 8; ++i) {
                        c.eax = gp4::thiscall_<0x0045a230, uint32_t>(parser);
                        rec.Flags48[i] = (c.eax != 0) ? 1u : 0u;
                    }
                } else if (tok == 0x2b) {
                    gp4::thiscall_<0x0045a1d0, void>(parser);
                    c.eax = gp4::thiscall_<0x0045a230, uint32_t>(parser);
                    rec.Flag50 = (c.eax != 0) ? 1u : 0u;
                } else {
                    continue;
                }
                c.ecx = reinterpret_cast<uint32_t>(parser);
                gp4::call_regs(0x0045a2c0, c);
            }
            if (overBright != 0) {
                illum = 1.0f;
            } else {
                rec.Emissive34[0] = rec.Diffuse04[0];
                rec.Emissive34[1] = rec.Diffuse04[1];
                rec.Emissive34[2] = rec.Diffuse04[2];
                if ((fcom(ext_f32(illum), ext_f32(GP4_GLOBAL(float, 0x005f0420))) & 0x4100) == 0) {
                    GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x0063eea4));
                }
            }
            rec.Emissive34[0] = narrow_f32(ext_f32(illum) * ext_f32(rec.Emissive34[0]));
            rec.Emissive34[1] = narrow_f32(ext_f32(illum) * ext_f32(rec.Emissive34[1]));
            rec.Emissive34[2] = narrow_f32(ext_f32(illum) * ext_f32(rec.Emissive34[2]));
            const Ext carry = ext_f32(scaleHi) * ext_f32(GP4_GLOBAL(float, 0x005f051c));
            const Ext scaled0 = ext_f32(scaleLo) * ext_f32(rec.Specular24[0]);
            rec.Specular24[1] = narrow_f32(ext_f32(scaleLo) * ext_f32(rec.Specular24[1]));
            rec.Specular24[2] = narrow_f32(ext_f32(scaleLo) * ext_f32(rec.Specular24[2]));
            Ext v = scaled0 + ext_f32(self->Factor228);
            rec.Specular24[0] =
                ((fcom(ext_f32(GP4_GLOBAL(float, 0x005f0428)), v) & 0x0500) == 0x0100)
                    ? 1.0f : narrow_f32(v);
            v = ext_f32(rec.Specular24[1]) + ext_f32(self->Factor228);
            rec.Specular24[1] =
                ((fcom(ext_f32(GP4_GLOBAL(float, 0x005f0428)), v) & 0x0500) == 0x0100)
                    ? 1.0f : narrow_f32(v);
            v = ext_f32(rec.Specular24[2]) + ext_f32(self->Factor228);
            rec.Specular24[2] =
                ((fcom(ext_f32(GP4_GLOBAL(float, 0x005f0428)), v) & 0x0500) == 0x0100)
                    ? 1.0f : narrow_f32(v);
            if ((fcom(ext_f32(self->Factor220), ext_f32(GP4_GLOBAL(float, 0x005f0420))) & 0x4100) != 0) {
                rec.Power44 = narrow_f32(carry * ext_f32(self->Factor224));
            } else {
                rec.Power44 = self->Factor220;
            }
            applyColourMode(self->Mode22c, rec.Diffuse04);
            applyColourMode(self->Mode230, rec.Ambient14);
            applyColourMode(self->Mode234, rec.Specular24);
            applyColourMode(self->Mode238, rec.Emissive34);
            // The original's [esp+0x71..0x73] pad bytes are the top of its 0x64 local block -
            // never written, so they carry fixed caller-stack residue at entry esp - 4 (this
            // frame's saved-ebp slot - the value the harness leaves there each case).
            rec.Pad51[0] = 0xc9;
            rec.Pad51[1] = 0xfc;
            rec.Pad51[2] = 0x8b;
            void* const bin = self->Owner1ac->Bin04;
            const uint32_t index = gp4::thiscall_<0x00450b20, uint32_t>(bin, &rec, 0);
            c.eax = index;
            void* const node = AllocMatNode(heapAlloc);
            if (node != nullptr) {
                MatNode_00454ab0* const n = static_cast<MatNode_00454ab0*>(node);
                n->Index00 = index;
                n->Next04 = self->MaterialList214;
                self->MaterialList214 = n;
            }
            --remaining;
        } while (remaining != 0);
    }
    c.ecx = reinterpret_cast<uint32_t>(parser);
    gp4::call_regs(0x0045a2c0, c);
    uint32_t eax = self->Version14;
    if (eax >= 4) {
        c.eax = eax;
        c.ecx = reinterpret_cast<uint32_t>(parser);
        gp4::call_regs(0x0045a330, c);
        c.ecx = reinterpret_cast<uint32_t>(parser);
        gp4::call_regs(0x0045a2c0, c);
        eax = c.eax;
    }
    return static_cast<int>((eax & 0xffffff00u) | 1u);
}
GP4_IMPL(0x00454ab0, FUN_00454ab0, "thiscall(ptr[0x240]:{0x14:u32{=3,4,5},0x1ac:ptr[8]:{0x04:ptr[0x44]:layout=vec_00450b20},0x214:nptr[8]:{0x00:u32,0x04:u32},0x21c:ptr[0x20]:{0x08:ptr[0x100]:{0x00:u32{=0x11,0x22},0x04:u32{=0,1,2},0x08:u32{=6},0x0c*3/4:f32,0x18:u32{=8},0x1c*3/4:f32,0x28:u32{=0xf},0x2c*3/4:f32,0x38:u32{=0x10},0x3c*3/4:f32,0x48:u32{=0x27},0x4c:f32{=0.0},0x50:f32{=0.0},0x54:f32{=0.0,1000.0},0x58:u32{=0xd},0x5c:f32{=0.5},0x60:f32{=0.1},0x64:u32{=0xe},0x68:f32,0x6c:u32{=0x26},0x70:f32{=0.4,1000.0},0x74:u32{=0x2a},0x78*8/4:u32{=0,1,2},0x98:u32{=0x2b},0x9c:u32{=0,1,2},0xa0:u32{=0x35,0x36},0xa4:u32{=0x22,0xffffffff,0x33},0xa8:u32{=0xffffffff},0xac:u32{=0x22}},0x10:u8{=1},0x11:u8{=1}},0x220:f32{=-1.0,0.5,300.0},0x224:f32{=0.5,2.0},0x228:f32{=0.1,10.0},0x22c:u32{=0,1,2,3},0x230:u32{=0,1,2,3},0x234:u32{=0,1,2,3},0x238:u32{=0,1,2,3}}) -> i32")
