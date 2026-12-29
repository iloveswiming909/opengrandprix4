#include <gp4/gp4.h>
#include <gp4/x87.h>
#include <gp4/types/FontManager.h>
#include <string.h>

using gp4::x87::Ext;
using gp4::x87::ext;
using gp4::x87::ext_f32;
using gp4::x87::ext_i32;
using gp4::x87::narrow_f32;

#define DAT_005fa0c8 GP4_GLOBAL(float, 0x005fa0c8)     // 1 / 640
#define DAT_005fa0e0 GP4_GLOBAL(float, 0x005fa0e0)     // 1000
#define DAT_005fa0e8 GP4_GLOBAL(double, 0x005fa0e8)    // 1000
#define g_nScreenWidth GP4_GLOBAL(int32_t, 0x009ed5b8)
#define DAT_009ed5d0 GP4_GLOBAL(const char*, 0x009ed5d0)  // the base path

// Returns the font of a family for a text size. The size is scaled to the screen width, the family's nearest
// size on the disk is taken and the factor between the two is left in `scale`. A font that is already loaded
// gets one more reference; otherwise "Fonts\<family><size>.gpf" is loaded and put at the head of the list.
// Returns 0 for an unknown family.
// FUNCTION: GP4 0x005b9740
FontNode* __fastcall FontManager_GetFont(FontManager* self, void* /*edx*/, const char* family, float size) {
    const Ext screenSize = ext_i32(g_nScreenWidth) * ext_f32(DAT_005fa0c8) * ext_f32(size);
    const float wantedSize = narrow_f32(screenSize);
    gp4::Regs toInt = {};
    toInt.st_in = 1;
    gp4::x87::set_in_st(toInt, 0, screenSize * ext(DAT_005fa0e8));
    gp4::call_regs(0x005daabc, toInt);  // __ftol
    const int32_t pixels = static_cast<int32_t>(toInt.eax);

    self->entryCursor = self->entries;
    if (family != nullptr) {
        while (self->entryCursor != nullptr && strcmp(self->entryCursor->family, family) != 0) {
            self->entryCursor = self->entryCursor->next;
        }
    } else {
        self->entryCursor = nullptr;
    }
    if (self->entryCursor == nullptr) {
        return nullptr;
    }

    const int32_t fontSize = gp4::thiscall_<0x005b9d80, int32_t>(self->entryCursor, pixels);
    self->scale = narrow_f32(ext_f32(wantedSize) * ext_f32(DAT_005fa0e0) / ext_i32(fontSize));

    char sizeText[8];
    char fileName[0x80];
    char path[0x200];
    gp4::cdecl_<0x005db088, int32_t>(static_cast<char*>(sizeText), GP4_ARRAY(const char, 0x00642998), fontSize);  // "%d"
    strcpy(fileName, family);
    strcat(fileName, sizeText);
    strcat(fileName, ".gpf");
    self->fontCursor = self->fonts;
    strcpy(path, DAT_009ed5d0);
    strcat(path, "Fonts\\");
    strcat(path, fileName);

    FontNode* loaded = nullptr;
    bool isLoaded = false;
    if (self->fonts != nullptr) {
        do {
            FontNode* font = self->fontCursor;
            if (strcmp(font->key, path) == 0) {
                isLoaded = true;
                font->refcount++;
                loaded = self->fontCursor;
                self->fontCursor = nullptr;
            } else {
                self->fontCursor = font->next;
            }
        } while (self->fontCursor != nullptr);
        if (isLoaded) {
            return loaded;
        }
    }

    FontNode* font = gp4::cdecl_<0x00446a40, FontNode*>(sizeof(FontNode));  // Mem_HeapAlloc
    if (font != nullptr) {
        font = gp4::thiscall_<0x005cc280, FontNode*>(font);
    }
    gp4::thiscall_<0x005cc460, void>(font, static_cast<const char*>(path));  // Font_Create
    font->next = self->fonts;
    if (self->fonts != nullptr) {
        self->fonts->prev = font;
    }
    self->fonts = font;
    return font;
}
// The families are "", "A" and "AA", all of size 16; two fonts at most are loaded, with the keys "Fonts\16.gpf"
// or "Fonts\A16.gpf". AA16.gpf is an empty file. A failed allocation is not drawn: Font_Create faults on it.
#define FONT_KEY "0x21490:u32{=0x746e6f46}, 0x21494:u32{=0x31415c73,0x36315c73}, 0x21498:u32{=0x70672e36,0x6670672e}, " \
    "0x2149c:u32{=0,0x66}, 0x21510:i32[1..9]"
GP4_IMPL(0x005b9740, FontManager_GetFont,
    "thiscall(u32{=0x00b2ec28}, nptr[4]:layout=fontname_00b2ec28, f32{=0.5,1.0,2.0}) -> i32; "
    "globals=layout=fontmgr_00b2ec28+fontmgr_miss_00b2ec28+d3ddev_00b2e808; comfail=off:IDirect3DTexture8::LockRect; wall=1800; "
    "gfields={0x00b2ec28:nptr[0x2151c]:{" FONT_KEY ", 0x21514:nptr[0x2151c]:{" FONT_KEY "}}, "
    "0x009ed5d0:ptr[8]:{0:u8{=0,0,0,0x43}, 1:u8{=0x5c}}, "
    "0x00b2e590:u32{=0x1a,0x15}, 0x009ed5b8:i32{=512,640,800}, 0x009ed5bc:i32{=384,480,600}}; "
    "files={AA*!:empty, *!:buf[0x80]:{0:u32[0..4], 4:u16[1..9], 6:u32{=1,2,4,8}, 0xa:u32{=1,2,4,8}, "
    "0xe*4/4:u16, 0x10*4/4:u16{=1,2,3,4,0xfffe}, 0x1e*98/1:u8}}")
