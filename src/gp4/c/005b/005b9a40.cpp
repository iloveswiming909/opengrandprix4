#include <gp4/gp4.h>
#include <string.h>

#pragma pack(push, 1)
struct Unknown_005b9a40_Font {
    uint8_t Unknown00[0x80];
    char* Name80;
    uint32_t Unknown84;
    Unknown_005b9a40_Font* Next88;
};
struct Unknown_005b9a40 {
    uint8_t Unknown00[8];
    Unknown_005b9a40_Font* Head08;
    Unknown_005b9a40_Font* Cursor0c;
};
struct Unknown_005b9a40_FindData {
    uint8_t Unknown00[0x2c];
    char FileName2c[0x114];
};
#pragma pack(pop)

typedef void* (__stdcall* FindFirstFileA_005b9a40_t)(const char*, void*);
typedef int (__stdcall* FindNextFileA_005b9a40_t)(void*, void*);
typedef int (__stdcall* FindClose_005b9a40_t)(void*);

// Kept out of line so the call goes straight through the IAT slot, as in the original.
static __declspec(noinline) int FindNextFont_005b9a40(void* find, void* data) {
    return GP4_IAT(FindNextFileA_005b9a40_t, 0x005f00c8)(find, data);
}

// Scans the Fonts folder for *.gpf files. Each file name is split into a face name (up to the first
// digit or dot) and a size (the text up to the next dot); the size is added to the font of that name
// in the list at +0x08, creating the font first when there is none. Callers read ecx, which the SEH
// epilogue leaves holding the saved chain head.
// FUNCTION: GP4 0x005b9a40
void __cdecl FUN_005b9a40(gp4::Regs* r) {
    const uint32_t seh = gp4::seh_head();
    Unknown_005b9a40* self = reinterpret_cast<Unknown_005b9a40*>(r->ecx);
    char path[0x200];
    Unknown_005b9a40_FindData findData;
    char name[0x80];
    char number[0xc];

    strcpy(path, GP4_GLOBAL(const char*, 0x009ed5d4));
    strcat(path, "Fonts\\");
    strcat(path, "*.gpf");
    const char* fullPath = reinterpret_cast<const char*>(gp4::stdcall_<0x0046b070, int>(reinterpret_cast<int>(path)));
    void* find = GP4_IAT(FindFirstFileA_005b9a40_t, 0x005f0234)(fullPath, &findData);
    if (find != reinterpret_cast<void*>(-1)) {
        do {
            int i = 0;
            for (;;) {
                const char c = findData.FileName2c[i];
                if ((c >= '0' && c <= '9') || c == '.') {
                    break;
                }
                name[i] = c;
                i++;
            }
            const char* p = &findData.FileName2c[i];
            char c = *p;
            if (c != '.') {
                name[i] = 0;
                int j = 0;
                do {
                    number[j++] = c;
                    c = *++p;
                } while (c != '.');
                number[j] = 0;
                const int size = gp4::cdecl_<0x005dc0b2, int>(number);
                bool found = false;
                self->Cursor0c = self->Head08;
                while (self->Cursor0c != nullptr) {
                    Unknown_005b9a40_Font* font = self->Cursor0c;
                    if (strcmp(font->Name80, name) == 0) {
                        found = true;
                        gp4::thiscall_<0x005b9d10, int>(font, size);
                        self->Cursor0c = nullptr;
                    } else {
                        self->Cursor0c = font->Next88;
                    }
                }
                if (!found) {
                    void* block = reinterpret_cast<void*>(gp4::cdecl_<0x00446a40, int>(0x8c));
                    Unknown_005b9a40_Font* font = nullptr;
                    if (block != nullptr) {
                        font = reinterpret_cast<Unknown_005b9a40_Font*>(gp4::thiscall_<0x005b9ca0, int>(block));
                    }
                    strcpy(font->Name80, name);
                    gp4::thiscall_<0x005b9d10, int>(font, size);
                    font->Next88 = self->Head08;
                    self->Head08 = font;
                }
            }
        } while (FindNextFont_005b9a40(find, &findData) != 0);
        GP4_IAT(FindClose_005b9a40_t, 0x005f00f0)(find);
    }
    gp4::cdecl_<0x005dec0d, int>("Got available fonts list!\n");
    r->ecx = seh;
}
GP4_IMPL(0x005b9a40, FUN_005b9a40, "regs(ecx:ptr[0x10]:{8:nptr[0x90]:{0x80:ptr[8]:{0:u32{=0x47,0x41}},0x88:nptr[0x90]:{0x80:ptr[8]:{0:u32{=0x47,0x41}}}}}) -> (ecx); pop=0")
