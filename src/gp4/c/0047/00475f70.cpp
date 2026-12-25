#include <gp4/gp4.h>

#pragma pack(push, 1)
// Reference-counted string record (ctor 0x004761f0, release 0x00471df0/0x00471da0, resize
// 0x00471f00): +0 cookie byte, +4 data pointer (one-byte reference count just before it),
// +8 length, +0xc capacity.
struct RefString {
    uint8_t Byte00;
    uint8_t Pad01[3];
    uint8_t* Data04;
    uint32_t Length08;
    uint32_t Capacity0c;
};

// The record this constructor fills: three base dwords cleared on exit, the two stored
// arguments at +0xc/+0x10, a RefString for the font name at +0x14, and one per language
// at +0x24..+0x74.
struct FontLangRecord {
    uint32_t Field00;
    uint32_t Field04;
    uint32_t Field08;
    uint32_t Field0c;
    uint32_t Field10;
    RefString Name14;
    RefString Lang24[6];
};
#pragma pack(pop)

static uint32_t U32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }

// strlen + CountedString_Resize(len, 1) + copy, in the original's order.
static void LoadFontString(gp4::Regs& r, RefString* s, const char* name) {
    uint32_t len = 0;
    while (name[len] != 0) len++;
    r.ecx = U32(s);
    const uint32_t a[2] = {len, 1};
    gp4::call_regs_stdcall(0x00471f00, r, a);
    if ((r.eax & 0xff) != 0) {
        uint8_t* d = s->Data04;
        for (uint32_t i = 0; i < len; i++) d[i] = static_cast<uint8_t>(name[i]);
        s->Length08 = len;
        s->Data04[len] = 0;
    }
}

// Initialises one per-language font record (six of them built by D3D_Init, language index
// 0,1,2,3,5 and the name "fonts"): clears the first RefString, constructs the six language
// strings, fills each with its language name, copies the font name into the first.
// FUNCTION: GP4 0x00475f70
int32_t __fastcall FontLangRecord_Ctor(FontLangRecord* self, void* /*edx*/, int32_t engine, int32_t lang, const char* font) {
    self->Field10 = static_cast<uint32_t>(lang);
    self->Field0c = static_cast<uint32_t>(engine);
    self->Name14.Byte00 = static_cast<uint8_t>(engine);
    gp4::Regs r = {};
    r.ecx = U32(&self->Name14);
    r.eax = static_cast<uint32_t>(engine);
    r.edx = static_cast<uint32_t>(engine);  // dl = engine low byte; upper bits are the caller's edx
    const uint32_t z[1] = {0};
    gp4::call_regs_stdcall(0x00471df0, r, z);
    gp4::stdcall_<0x005dbb2e, int>(U32(&self->Lang24), 0x10, 6, 0x004761f0, 0x00471da0);
    LoadFontString(r, &self->Lang24[0], GP4_ARRAY(const char, 0x00642bc0));  // "English"
    LoadFontString(r, &self->Lang24[1], GP4_ARRAY(const char, 0x00642bb8));  // "French"
    LoadFontString(r, &self->Lang24[2], GP4_ARRAY(const char, 0x00642bb0));  // "German"
    LoadFontString(r, &self->Lang24[3], GP4_ARRAY(const char, 0x00642ba8));  // "Spanish"
    LoadFontString(r, &self->Lang24[4], GP4_ARRAY(const char, 0x00642b9c));  // "Portuguese"
    LoadFontString(r, &self->Lang24[5], GP4_ARRAY(const char, 0x00642b94));  // "Italian"
    LoadFontString(r, &self->Name14, font);
    self->Field00 = 0;
    self->Field04 = 0;
    self->Field08 = 0;
    return static_cast<int32_t>(U32(self));
}
GP4_IMPL(0x00475f70, FontLangRecord_Ctor, "thiscall(ptr[0x100]:bytes, i32, i32{=0,1,2,3,5}, i32{=0x64a6b4,0x642bc7}) -> i32")
