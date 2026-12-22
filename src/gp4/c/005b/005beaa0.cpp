#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <string.h>

#pragma pack(push, 1)
struct Span_005beaa0 {
    uint8_t Unknown00[0x20];
    Span_005beaa0* Next20;
    Span_005beaa0* Prev24;
};
struct Unknown_005beaa0 {
    uint8_t Unknown00[0x58];
    uint32_t Color58;
    uint8_t Unknown5c[0x18];
    uint32_t Color74;
    uint32_t Color78;
    uint8_t Unknown7c[8];
    int32_t Value84;
    float Value88;
    uint8_t Unknown8c[0x68];
    uint32_t TextBufferF4;
    uint8_t UnknownF8[0x40];
    void* Font138;
    uint8_t Unknown13c[0xc];
    Span_005beaa0* SpanTail148;
    uint8_t Unknown14c[0x18];
    float Value164;
    uint8_t Unknown168[8];
    Span_005beaa0* SpanHead170;
    uint8_t Unknown174[0x24];
    uint8_t Flag198;
    uint8_t Flag199;
    uint8_t Unknown19a[2];
    int32_t Start19c;
    int32_t Count1a0;
    float MaxWidth1a4;
    int32_t Value1a8;
    float LongestWord1ac;
    int32_t TagChars1b0;
    float TotalWidth1b4;
    int32_t Length1b8;
    float Scale1bc;
    float LineX1c0[0x101];
    int32_t LinkIndex5c4;
};
#pragma pack(pop)

#define DAT_005fa0d8 GP4_GLOBAL(double, 0x005fa0d8)
#define DAT_005fa1bc GP4_GLOBAL(float, 0x005fa1bc)
#define DAT_005fa1c0 GP4_GLOBAL(double, 0x005fa1c0)
#define DAT_009ed5b8 GP4_GLOBAL(int32_t, 0x009ed5b8)
#define DAT_009ed5c0 GP4_GLOBAL(int32_t, 0x009ed5c0)

static __forceinline gp4::x87::Ext CharAdvance(Unknown_005beaa0* self, uint16_t c) {
    const float width = gp4::thiscall_<0x005cc3c0, float>(self->Font138, (uint32_t)c);
    return (gp4::x87::ext_f32(width) + gp4::x87::ext_i32(DAT_009ed5c0) / gp4::x87::ext_i32(DAT_009ed5b8)) *
           gp4::x87::ext_f32(self->Scale1bc);
}

static __forceinline bool Above(gp4::x87::Ext a, float b) {
    return (gp4::x87::fcom(a, gp4::x87::ext_f32(b)) & 0x4100) == 0;
}

static __forceinline Span_005beaa0* NewSpan() {
    void* mem = (void*)gp4::cdecl_<0x00446a40, int>(0x28);
    if (mem == 0) return 0;
    return (Span_005beaa0*)gp4::thiscall_<0x005cf6a0, int>(mem);
}

// Lays out a wide string with <LINK>, <ITALIC> and <VARIABLE> tags: measures the words,
// wraps the lines to the given width and height, then emits the glyph runs and link spans.
// FUNCTION: GP4 0x005beaa0
uint64_t __fastcall FUN_005beaa0(Unknown_005beaa0* self, void* /*edx*/, const uint16_t* text, int32_t unused2,
                                 int32_t unused3, float maxWidth, float maxHeight, uint32_t flags) {
    Span_005beaa0* span = 0;
    int32_t linkStart = 0;
    float linkX = 0;
    float linkY = 0;
    bool linkPending = false;
    bool spanDone = false;
    int32_t index = 0;
    int32_t charCount = 0;
    bool stop = false;
    uint32_t color = self->Flag198 == 0 ? self->Color74 : self->Color78;
    uint16_t chars[128];

    const int32_t start = self->Start19c;
    int32_t lineIndex = 0;
    self->LongestWord1ac = 0;
    self->TotalWidth1b4 = 0;
    self->Length1b8 = 0;
    self->TagChars1b0 = 0;
    float x = 0;
    float y = 0;
    const uint16_t* source = (start != 0 && text[start - 1] == 0) ? &text[start - 1] : &text[start];
    for (const uint16_t* q = source; *q != 0; ++q) self->Length1b8++;

    uint16_t* buffer = (uint16_t*)gp4::cdecl_<0x00446a40, int>(self->Length1b8 * 2 + 4);
    for (int32_t i = 0; i < self->Length1b8 + 2; ++i) buffer[i] = 0;
    memcpy(buffer, source, self->Length1b8 * 2 + 1);

    if (buffer != 0) {
        // Pass 1: total width and longest word.
        const uint16_t* s = buffer;
        int32_t n = 0;
        while (*s != 0) {
            if (n > self->Length1b8) break;
            float wordWidth = 0;
            do {
                const uint16_t c = *s;
                if (c == 0x20 || c == 0xa || c == 0xd || c == 0) break;
                if (c == 0x3c) {
                    int tag = gp4::stdcall_<0x005bf6f0, int>(&s);
                    if (tag & 0x400) tag -= 0x400;
                    switch (tag) {
                    case 1: s += 5; n += 5; break;
                    case 2: s += 6; n += 6; break;
                    case 3: s += 7; n += 7; break;
                    case 4: s += 8; n += 8; break;
                    case 5: s += 9; n += 10; break;
                    }
                }
                wordWidth = gp4::x87::narrow_f32(CharAdvance(self, *s) + gp4::x87::ext_f32(wordWidth));
                ++s;
                ++n;
            } while (n <= self->Length1b8);
            if (*s == 0x20) {
                self->TotalWidth1b4 = gp4::x87::narrow_f32(CharAdvance(self, 0x20) +
                                                           gp4::x87::ext_f32(self->TotalWidth1b4));
            }
            self->TotalWidth1b4 = gp4::x87::narrow_f32(gp4::x87::ext_f32(wordWidth) +
                                                       gp4::x87::ext_f32(self->TotalWidth1b4));
            if (Above(gp4::x87::ext_f32(wordWidth), self->LongestWord1ac)) self->LongestWord1ac = wordWidth;
            if (s != 0) {
                ++s;
                ++n;
            }
        }

        // Pass 2: wrap into lines.
        uint16_t* p = buffer;
        float lineWidth = 0;
        const float lineHeight = gp4::x87::narrow_f32(
            gp4::x87::ext_f32(gp4::thiscall_<0x005cc430, float>(self->Font138)) * gp4::x87::ext_f32(self->Scale1bc));
        int32_t lines = 0;
        self->Count1a0 = 0;
        float height = lineHeight;
        gp4::Regs ftol = {};
        ftol.st_in = 1;
        gp4::x87::set_in_st(ftol, 0, gp4::x87::ext_f32(maxHeight) / gp4::x87::ext_f32(lineHeight) +
                                         gp4::x87::ext(DAT_005fa1c0));
        gp4::call_regs(0x005daabc, ftol);
        const int32_t maxLines = (int32_t)ftol.eax;

        while (*p != 0) {
            if (self->Count1a0 >= self->Length1b8) break;
            if (stop) break;
            if (*p == 0x3c) {
                int tag = gp4::stdcall_<0x005bf6f0, int>(&p);
                if (tag & 0x400) tag -= 0x400;
                switch (tag) {
                case 1:
                    p += 6;
                    self->Length1b8 -= 6;
                    self->TagChars1b0 += 6;
                    self->Flag198 = 1;
                    break;
                case 2:
                    p += 7;
                    self->Length1b8 -= 7;
                    self->TagChars1b0 += 7;
                    self->Flag198 = 0;
                    break;
                case 3:
                    p += 8;
                    self->Length1b8 -= 8;
                    self->TagChars1b0 += 8;
                    break;
                case 4:
                    p += 9;
                    self->Length1b8 -= 9;
                    self->TagChars1b0 += 9;
                    break;
                case 5:
                    p += 10;
                    self->Length1b8 -= 10;
                    self->TagChars1b0 += 10;
                    break;
                }
                if (*p == 0) self->Count1a0--;
            }
            if (*p != 0xd && *p != 0xa) {
                const gp4::x87::Ext sum = CharAdvance(self, *p) + gp4::x87::ext_f32(lineWidth);
                lineWidth = gp4::x87::narrow_f32(sum);
                if (Above(sum, maxWidth)) {
                    if (self->Flag198 != 0) {
                        while (self->Count1a0 > 0) {
                            if (*p == 0x3e) break;
                            const gp4::x87::Ext advance = CharAdvance(self, *p);
                            --p;
                            self->Count1a0--;
                            lineWidth = gp4::x87::narrow_f32(gp4::x87::ext_f32(lineWidth) - advance);
                        }
                    } else {
                        while (self->Count1a0 > 0) {
                            const uint16_t c = *p;
                            if (c == 0x20 || c == 0xd || c == 0xa || c == 0x3e) break;
                            const gp4::x87::Ext advance = CharAdvance(self, c);
                            --p;
                            self->Count1a0--;
                            lineWidth = gp4::x87::narrow_f32(gp4::x87::ext_f32(lineWidth) - advance);
                        }
                    }
                    if (self->Count1a0 != 0)
                        *p = 0xa;
                    else
                        stop = true;
                    const float space = gp4::thiscall_<0x005cc3c0, float>(self->Font138, 0x20u);
                    const gp4::x87::Ext used = gp4::x87::ext_f32(lineWidth) - gp4::x87::ext_f32(space);
                    if (flags & 2) {
                        self->LineX1c0[lineIndex] = gp4::x87::narrow_f32(
                            (gp4::x87::ext_f32(maxWidth) - used) * gp4::x87::ext(DAT_005fa0d8));
                    } else if (flags & 4) {
                        self->LineX1c0[lineIndex] = gp4::x87::narrow_f32(gp4::x87::ext_f32(maxWidth) - used);
                    }
                    ++lineIndex;
                    lineWidth = 0;
                    const float h = gp4::thiscall_<0x005cc430, float>(self->Font138);
                    ++lines;
                    height = gp4::x87::narrow_f32(gp4::x87::ext_f32(h) * gp4::x87::ext_f32(self->Scale1bc) +
                                                  gp4::x87::ext_f32(height));
                    if (stop) continue;
                }
            } else {
                if (flags & 2) {
                    self->LineX1c0[lineIndex] = gp4::x87::narrow_f32(
                        (gp4::x87::ext_f32(maxWidth) - gp4::x87::ext_f32(lineWidth)) * gp4::x87::ext(DAT_005fa0d8));
                } else if (flags & 4) {
                    self->LineX1c0[lineIndex] =
                        gp4::x87::narrow_f32(gp4::x87::ext_f32(maxWidth) - gp4::x87::ext_f32(lineWidth));
                }
                ++lineIndex;
                const bool hard = *p == 0xd;
                lineWidth = 0;
                const float h = hard ? gp4::thiscall_<0x005cc450, float>(self->Font138)
                                     : gp4::thiscall_<0x005cc430, float>(self->Font138);
                ++lines;
                height = gp4::x87::narrow_f32(gp4::x87::ext_f32(h) * gp4::x87::ext_f32(self->Scale1bc) +
                                              gp4::x87::ext_f32(height) - gp4::x87::ext_f32(DAT_005fa1bc));
            }
            if (lines < maxLines) {
                ++p;
                self->Count1a0++;
            } else {
                *p = 0;
            }
        }

        if (flags & 4) {
            self->LineX1c0[lineIndex] =
                gp4::x87::narrow_f32(gp4::x87::ext_f32(maxWidth) - gp4::x87::ext_f32(lineWidth));
        } else if (flags & 2) {
            self->LineX1c0[lineIndex] = gp4::x87::narrow_f32(
                (gp4::x87::ext_f32(maxWidth) - gp4::x87::ext_f32(lineWidth)) * gp4::x87::ext(DAT_005fa0d8));
        }
        if (flags & 0x10) {
            y = gp4::x87::narrow_f32(gp4::x87::ext_f32(maxHeight) - gp4::x87::ext_f32(height));
        } else if (flags & 0x20) {
            y = gp4::x87::narrow_f32((gp4::x87::ext_f32(maxHeight) - gp4::x87::ext_f32(height)) *
                                     gp4::x87::ext(DAT_005fa0d8));
        } else {
            y = 0;
        }

        // Pass 3: emit glyph runs and link spans.
        p = buffer;
        const uint32_t fixedX = flags & 1;
        if (!fixedX) x = self->LineX1c0[0];
        const float top = gp4::x87::narrow_f32(gp4::x87::ext_f32(self->Value88) - gp4::x87::ext_f32(DAT_005fa1bc));
        const int32_t count = self->Count1a0;
        self->MaxWidth1a4 = 0;
        self->Value1a8 = 0;
        self->Length1b8 = count;
        gp4::thiscall_<0x005cef00, int>(&self->TextBufferF4, count, self->Font138, self->Scale1bc, self->Value84,
                                        top);
        self->Flag198 = self->Flag199;

        if (self->Length1b8 > 0) {
            const float* lineX = self->LineX1c0;
            int32_t k = 0;
            do {
                int32_t extra;
                if (*p == 0x3c) {
                    int tag = gp4::stdcall_<0x005bf6f0, int>(&p);
                    if (tag & 0x400) {
                        --p;
                        tag -= 0x400;
                        --k;
                    }
                    if (tag == 1) {
                        p += 6;
                        linkStart = index;
                        if ((uint8_t)gp4::thiscall_<0x005c0200, uint32_t>(self, self->LinkIndex5c4))
                            color = (self->Color58 & 0xffffff) + 0x44000000;
                        else
                            color = self->Color78;
                        self->Flag198 = 1;
                        linkPending = true;
                        charCount = 0;
                    } else if (tag == 2) {
                        self->Flag198 = 0;
                        p += 7;
                        color = self->Color74;
                        span = NewSpan();
                        spanDone = true;
                        if (self->SpanHead170 != 0) {
                            span->Prev24 = self->SpanTail148;
                            self->SpanTail148->Next20 = span;
                            self->SpanTail148 = span;
                        } else {
                            self->SpanHead170 = span;
                            self->SpanTail148 = span;
                        }
                    } else if (tag == 5) {
                        p += 10;
                    }
                }
                if (self->Flag198 != 0) {
                    chars[charCount] = *p;
                    ++charCount;
                } else {
                    charCount = 0;
                }
                if (*p == 0xd || *p == 0xa) {
                    if (*p == 0xd) {
                        if (Above(gp4::x87::ext_f32(x), self->MaxWidth1a4)) self->MaxWidth1a4 = x;
                        const float h = gp4::thiscall_<0x005cc450, float>(self->Font138);
                        ++lineX;
                        y = gp4::x87::narrow_f32(gp4::x87::ext_f32(h) + gp4::x87::ext_f32(y));
                    } else {
                        if (Above(gp4::x87::ext_f32(x), self->MaxWidth1a4)) self->MaxWidth1a4 = x;
                        const float h = gp4::thiscall_<0x005cc430, float>(self->Font138);
                        const gp4::x87::Ext scaled = gp4::x87::ext_f32(h) * gp4::x87::ext_f32(self->Scale1bc);
                        ++lineX;
                        y = gp4::x87::narrow_f32(scaled + gp4::x87::ext_f32(y));
                    }
                    x = 0;
                    if (!fixedX) x = *lineX;
                    --index;
                    extra = 1;
                    if (self->Flag198 == 0) goto check;
                    span = NewSpan();
                    goto finish;
                } else {
                    gp4::Regs r = {};
                    r.ecx = (uint32_t)&self->TextBufferF4;
                    const uint32_t args[5] = {(uint32_t)*p, (uint32_t)index, *(const uint32_t*)&x,
                                              *(const uint32_t*)&y, color};
                    gp4::call_regs_stdcall(0x005cf100, r, args);
                    extra = 0;
                    if (linkPending) {
                        linkX = x;
                        linkY = y;
                        linkPending = false;
                    }
                    x = gp4::x87::narrow_f32(CharAdvance(self, *p) + gp4::x87::ext_f32(x));
                }
            check:
                if (!spanDone) goto next;
            finish: {
                    const int32_t last = extra + index;
                    spanDone = false;
                    const float h = gp4::thiscall_<0x005cc430, float>(self->Font138);
                    const float bottom = gp4::x87::narrow_f32(gp4::x87::ext_f32(h) + gp4::x87::ext_f32(linkY));
                    gp4::thiscall_<0x005cf6d0, void>(span, self->LinkIndex5c4, linkX, linkY, x, bottom, linkStart,
                                                     last);
                    gp4::thiscall_<0x005cf710, void>(span, chars, index - linkStart + 1);
                    self->LinkIndex5c4++;
                }
            next:
                ++p;
                ++index;
                ++k;
            } while (k < self->Length1b8);
        }
        if (Above(gp4::x87::ext_f32(x), self->MaxWidth1a4)) self->MaxWidth1a4 = x;
        if (p[0] == 0x3c) self->Flag198 = 0;
        if (p[1] == 0x3c) self->Flag198 = 1;
    }

    gp4::Regs release = {};
    release.ecx = (uint32_t)&self->TextBufferF4;
    gp4::call_regs(0x005cf320, release);
    uint32_t edxOut = release.edx;
    if (buffer != 0) edxOut = (uint32_t)(gp4::cdecl_<0x00446a60, uint64_t>(buffer) >> 32);
    const float h = gp4::thiscall_<0x005cc430, float>(self->Font138);
    self->Value164 = gp4::x87::narrow_f32(gp4::x87::ext_f32(h) * gp4::x87::ext_f32(self->Scale1bc) +
                                          gp4::x87::ext_f32(y) + gp4::x87::ext_f32(self->Value88));
    return ((uint64_t)edxOut << 32) | 1u;
}
GP4_IMPL(0x005beaa0, FUN_005beaa0, "thiscall(ptr[0x5d0]:{*bytes, 0x58:u32, 0x74:u32, 0x78:u32, 0x84:i32[0..3], 0x88:f32{=0,7.25}, 0xf4:nptr[16]:com=IDirect3DVertexBuffer8, 0xfc:u32{=0}, 0x138:ptr[0x21490]:{0*256/2:i16[0..3], 0x20000*32/4:f32[0..4], 0x21480:f32{=0.5,1,3}, 0x21488:f32{=0.25,2}}, 0x148:ptr[0x30]:bytes, 0x170:nptr[0x30]:bytes, 0x174:nptr[0x20]:{0:i32{=0,1,2}, 0xc:u8{=0,1}, 0x18:u32{=0}}, 0x198:u8{=0,1}, 0x199:u8{=0,1}, 0x19c:i32{=0,0,0,1}, 0x1bc:f32{=0.5,1,2}, 0x5c4:i32{=0,1,2}}, ptr[0x100]:{0:u32{=0x00420041,0x00200041,0x00410020,0x00420041,0x00200041,0x00410020,0}, 4:u32{=0x004c003c}, 8:u32{=0x004e0049}, 12:u32{=0x003e004b,0x003e004b,0x000a004b}, 16:u32{=0x00440043,0x00410020,0x0041000a,0x0041000d,0x00200041}, 20:u32{=0x00200041,0x0042000a,0x00200020,0x0042000d,0x00420041}, 24:u32{=0x003c0041,0x003c0020,0x003c000a,0x00420041}, 28:u32{=0x004c005c,0x004c005c,0x0049005c}, 32:u32{=0x004e0049,0x004e0049,0x00410054}, 36:u32{=0x003e004b,0x003e004b,0x000a004b,0x0049004c}, 40:u32{=0x00200041,0x0041000a,0x00410020,0x000d0041,0x003e0043}, 44:u32{=0x0049003c,0x00420041}, 48:u32{=0x00410054}, 52:u32{=0x0049004c}, 56:u32{=0x003e0043}, 60:u32{=0x00200041,0x000a0020,0x00420041,0}, 64:u32{=0x0056003c,0x00420041}, 68:u32{=0x00520041}, 72:u32{=0x00410049}, 76:u32{=0x004c0042}, 80:u32{=0x003e0045}, 84:u32{=0x00200041,0x000d0020,0x00420041,0}}, i32, i32, f32{=0,3,8,20,40,1000}, f32{=0,1,5,20}, u32{=0,1,2,4,6,0x10,0x11,0x20,0x22,0x14}) -> i64; globals=layout=d3ddev_00b2e808; comfail=off; gfields={0x009ed5b8:i32{=1,2,4}, 0x009ed5c0:i32[0..3]}")
