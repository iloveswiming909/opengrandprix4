#include <gp4/gp4.h>
#include <gp4/x87.h>

#define DAT_005f0420 GP4_GLOBAL(float, 0x005f0420)
#define DAT_005f0794 GP4_GLOBAL(float, 0x005f0794)

typedef void(__stdcall* OutputDebugStringA_t)(const char*);

#pragma pack(push, 1)
struct FontVert {
    float    X00;
    float    Y04;
    uint32_t Color08;
    float    F0c;
    float    F10;
    float    Rhw14;
    uint32_t Tag18;
    float    U1c;
    float    V20;
};

struct FontStateRec {
    int32_t  Count00;
    uint8_t  Pad04[4];
    uint8_t  Mode08;
    uint8_t  Flag09;
    uint8_t  Active0a;
    uint8_t  Pad0b[5];
};

// One render block: a stack of up to twenty 16-byte state records; the record
// count lives in the unused tail of the last slot (block+0x13c).
struct FontBlock {
    uint8_t  Records[0x13c];
    int32_t  Count13c;
    int32_t  VertCount140;
    uint8_t* WritePtr144;
    uint32_t Field148;
    uint8_t* Limit14c;
    uint8_t  Pad150[4];
};

struct DrawGlyph {
    uint8_t Charset00;
    uint8_t Pad01[3];
    float   L04;
    float   B08;
    float   R0c;
    float   T10;
};

struct Unknown_00472fc0 {
    uint8_t    Unknown00[0x24];
    float      ScaleY24;
    float      ScaleX28;
    uint8_t    Unknown2c[0x3c];
    DrawGlyph* Glyphs68[0x101];
    uint8_t    Unknown46c[0x10];
    uint8_t    CenterX47c;
    uint8_t    Flag47d;
    uint8_t    Unknown47e[2];
    uint32_t   Field480;
    uint32_t   Color484;
    uint8_t    Alpha488;
    uint8_t    DrawBox489;
    uint8_t    Unknown48a[6];
    FontBlock  Box490;
    FontBlock  CharBlocks5e4[256];
};
#pragma pack(pop)

static FontStateRec* BlockRec(FontBlock* b, int i) {
    return (FontStateRec*)((uint8_t*)b + i * 0x10);
}

static void EmitVert(uint8_t*& p, float x, float y, uint32_t c, uint32_t tag, float u, float v) {
    FontVert r = { x, y, c, 0.0f, 0.0f, -1.0f, tag, u, v };
    *(FontVert*)p = r;
    p += 0x24;
}

// FUNCTION: GP4 0x00472fc0
int32_t __fastcall CGP4Font_DrawText(Unknown_00472fc0* self, void* /*edx*/, float x, float y,
                              uint32_t color, const uint16_t* text, char mode) {
    using namespace gp4::x87;
    float ybase = 0.0f;
    Ext xadj = ext_f32(DAT_005f0420);
    if (self->CenterX47c != 0) {
        float tw, th;
        gp4::thiscall_<0x00472ee0, int32_t>(self, text, &tw, &th);
        xadj = ext_f32(tw) * ext_f32(DAT_005f0794);
        ybase = narrow_f32(ext_f32(th) * ext_f32(DAT_005f0794));
    }
    float xpos = narrow_f32(xadj + ext_f32(x));
    float ypos = narrow_f32(ext_f32(ybase) + ext_f32(y));
    if (self->DrawBox489 != 0) {
        float bw, bh;
        gp4::thiscall_<0x00472ee0, int32_t>(self, text, &bw, &bh);
        float boxW = narrow_f32(ext_f32(bw) / ext_f32(self->ScaleX28));
        float boxH = narrow_f32(ext_f32(bh) / ext_f32(self->ScaleY24));
        uint32_t argb = ((uint32_t)self->Alpha488 << 24) | self->Color484;
        int32_t cnt = self->Box490.Count13c;
        FontStateRec* s0 = (FontStateRec*)self->Box490.Records;
        if (s0->Mode08 != (uint8_t)mode || s0->Active0a != 0) {
            if (s0->Active0a == 0) {
                if (cnt >= 0x14) {
                    GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x00642a98));
                    return -1;
                }
                cnt++;
                self->Box490.Count13c = cnt;
            }
            FontStateRec* rec = BlockRec(&self->Box490, cnt);
            rec->Count00 = 0;
            rec->Flag09 = 0;
            rec->Mode08 = (uint8_t)mode;
            rec->Active0a = 0;
        }
        uint8_t* wp = self->Box490.WritePtr144;
        if (wp + 0x1e60 < self->Box490.Limit14c) {
            FontStateRec* rec = BlockRec(&self->Box490, cnt);
            rec->Count00 += 2;
            self->Box490.VertCount140 += 6;
            float bottom = narrow_f32(ext_f32(boxH) + ext_f32(ypos));
            float right = narrow_f32(ext_f32(boxW) + ext_f32(xpos));
            EmitVert(wp, xpos,  ypos,   color, argb, 0.0f, 0.0f);
            EmitVert(wp, xpos,  bottom, color, argb, 0.0f, 0.0f);
            EmitVert(wp, right, ypos,   color, argb, 0.0f, 0.0f);
            EmitVert(wp, right, bottom, color, argb, 0.0f, 0.0f);
            EmitVert(wp, right, ypos,   color, argb, 0.0f, 0.0f);
            EmitVert(wp, xpos,  bottom, color, argb, 0.0f, 0.0f);
            self->Box490.WritePtr144 = wp;
        } else {
            GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x00642b2c));
        }
    }
    uint32_t prevSet = 0xffffffff;
    const uint16_t* t = text;
    uint16_t c = *t;
    if (c >= 0x100) {
        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x00642b00));
        c = 0x20;
    }
    DrawGlyph* glyph = self->Glyphs68[c];
    int32_t charset = glyph->Charset00;
    int32_t csCount = self->CharBlocks5e4[charset].Count13c;
    c = *t;
    if (c == 0) return 0;
    for (;;) {
        t++;
        if (c >= 0x100) {
            GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x00642b00));
            c = 0x20;
        }
        if (prevSet != (uint32_t)charset) {
            prevSet = (uint32_t)charset;
            FontBlock* blk = &self->CharBlocks5e4[charset];
            FontStateRec* rec = BlockRec(blk, csCount);
            if (rec->Mode08 != (uint8_t)mode || rec->Flag09 != self->Flag47d || rec->Active0a != 0) {
                if (rec->Active0a == 0) {
                    if (csCount >= 0x14) {
                        GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x00642a98));
                        return -1;
                    }
                    csCount = ++blk->Count13c;
                }
                rec = BlockRec(blk, csCount);
                rec->Count00 = 0;
                rec->Flag09 = self->Flag47d;
                rec->Mode08 = (uint8_t)mode;
                rec->Active0a = 0;
            }
        }
        glyph = self->Glyphs68[c];
        Ext wE = (ext_f32(glyph->R0c) - ext_f32(glyph->L04)) / ext_f32(self->ScaleX28);
        float w = narrow_f32(wE);
        FontBlock* blk = &self->CharBlocks5e4[charset];
        uint8_t* wp = blk->WritePtr144;
        Ext hE = (ext_f32(glyph->T10) - ext_f32(glyph->B08)) / ext_f32(self->ScaleY24);
        if (wp + 0x1e60 < blk->Limit14c) {
            BlockRec(blk, csCount)->Count00 += 2;
            blk->VertCount140 += 6;
            float bottom = narrow_f32(hE + ext_f32(ypos));
            float right = narrow_f32(ext_f32(w) + ext_f32(xpos));
            EmitVert(wp, xpos,  ypos,   color, self->Field480, glyph->L04, glyph->T10);
            EmitVert(wp, xpos,  bottom, color, self->Field480, glyph->L04, glyph->B08);
            EmitVert(wp, right, ypos,   color, self->Field480, glyph->R0c, glyph->T10);
            EmitVert(wp, right, bottom, color, self->Field480, glyph->R0c, glyph->B08);
            EmitVert(wp, right, ypos,   color, self->Field480, glyph->R0c, glyph->T10);
            EmitVert(wp, xpos,  bottom, color, self->Field480, glyph->L04, glyph->B08);
            blk->WritePtr144 = wp;
        } else {
            GP4_IAT(OutputDebugStringA_t, 0x005f0290)(GP4_ARRAY(const char, 0x00642acc));
        }
        c = *t;
        if (c != 0) {
            charset = self->Glyphs68[c]->Charset00;
        }
        xpos = narrow_f32(ext_f32(w) + ext_f32(xpos));
        if (c == 0) break;
    }
    return 0;
}
GP4_IMPL(0x00472fc0, CGP4Font_DrawText, "thiscall(ptr[0x1000]:{*bytes, 0x24:f32{=0.25,0.5,1.0,2.0}, 0x28:f32{=0.25,0.5,1.0,2.0}, 0x68*0x101/4:ptr[0x14]:{0:u8[0..3],4:f32[-100..100],8:f32[-100..100],0xc:f32[-100..100],0x10:f32[-100..100]}, 0x47c:u8{=0,1}, 0x47d:u8{=0,1}, 0x489:u8{=0,1}, 0x498:u8{=0}, 0x49a:u8{=0,1}, 0x5cc:i32[0..0x14], 0x5d4:ptr[0x8000]:bytes, 0x5dc:u32{=0,0xffffffff}, 0x5ec*20/0x10:u8{=0}, 0x5ed*20/0x10:u8{=0}, 0x5ee*20/0x10:u8{=0,1}, 0x740*20/0x10:u8{=0}, 0x741*20/0x10:u8{=0}, 0x742*20/0x10:u8{=0,1}, 0x894*20/0x10:u8{=0}, 0x895*20/0x10:u8{=0}, 0x896*20/0x10:u8{=0,1}, 0x9e8*20/0x10:u8{=0}, 0x9e9*20/0x10:u8{=0}, 0x9ea*20/0x10:u8{=0,1}, 0x720*4/0x154:i32[0..0x14], 0x728*4/0x154:ptr[0x8000]:bytes, 0x730*4/0x154:u32{=0,0xffffffff}}, f32[-500..500], f32[-500..500], i32, ptr[0x40]:{0x0*0x1f/0x2:u16{=0,0x20,0x41,0x61,0x62,0x63,0x64,0x100}, 0x3e:u16{=0}}, i32{=0,1}) -> i32")
